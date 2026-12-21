/* locate_test.cpp — the engine on simulated squares. Known positions become
 * signal strengths through the same log-distance model, plus seeded noise, and
 * the checks ask what a person would notice: is the near one near, does the
 * picture hold still, does a walker walk. */
#include "voidbuzz/locate.hpp"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

using namespace voidbuzz::locate;

static int failures = 0;
static void ok(bool c, const char* what) {
    std::printf("  %s %s\n", c ? "ok  " : "FAIL", what);
    if (!c) ++failures;
}

/* splitmix64, then Box-Muller: the same noise on every run */
struct Rng {
    std::uint64_t s;
    double uni() {
        std::uint64_t z = (s += 0x9e3779b97f4a7c15ull);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
        z ^= z >> 31;
        return ((z >> 11) + 0.5) / 9007199254740992.0;
    }
    double normal() { return std::sqrt(-2.0 * std::log(uni())) * std::cos(6.283185307179586 * uni()); }
};

struct P { double x, y; };
static double dist(P a, P b) { return std::hypot(a.x - b.x, a.y - b.y); }

/* every device hears every other at the model's strength plus noise */
static void hear_all(Square& sq, const std::map<std::string, P>& world, double t, Rng& r, double noise_db,
                     const Options& o = {}) {
    for (const auto& [a, pa] : world)
        for (const auto& [b, pb] : world) {
            if (a == b) continue;
            const double rssi = rssi_from_meters(dist(pa, pb), o.ref_dbm_at_1m, o.path_loss_n) + noise_db * r.normal();
            sq.hear({a, b, rssi, t, std::nullopt});
        }
}

static const Place* find(const std::vector<Place>& v, const std::string& id) {
    for (const Place& p : v)
        if (p.id == id) return &p;
    return nullptr;
}

static void test_model() {
    std::printf("the model\n");
    ok(std::fabs(meters_from_rssi(-59, -59, 2.2) - 1.0) < 1e-9, "the reference strength is one metre");
    ok(meters_from_rssi(-80, -59, 2.2) > meters_from_rssi(-70, -59, 2.2), "weaker is further");
    ok(std::fabs(meters_from_rssi(rssi_from_meters(7.5, -59, 2.2), -59, 2.2) - 7.5) < 1e-9, "the inverse round-trips");
}

static void test_smoothing() {
    std::printf("smoothing\n");
    Square sq("me");
    const double truth = rssi_from_meters(3.0, -59, 2.2);
    for (int i = 0; i < 20; ++i) sq.hear({"me", "ana", truth, i * 0.5, std::nullopt});
    sq.hear({"me", "ana", truth - 30, 10.0, std::nullopt});  // a phone into a pocket, once
    auto l = sq.link("me", "ana", 10.0);
    ok(l && std::fabs(l->meters - 3.0) < 0.3, "one spike does not move a steady link");
    Rng r{7};
    Square noisy("me");
    double worst = 0;
    for (int i = 0; i < 120; ++i) {
        noisy.hear({"me", "bo", truth + 6.0 * r.normal(), i * 0.5, std::nullopt});
        if (i > 30) worst = std::max(worst, std::fabs(noisy.link("me", "bo", i * 0.5)->meters - 3.0));
    }
    std::printf("    worst smoothed error under 6 dB noise: %.2f m of 3 m\n", worst);
    ok(worst < 1.8, "6 dB of noise wobbles a 3 m link by less than 1.8 m once settled");
    ok(l && l->sigma_m > 0, "every link says how unsure it is");
}

static void test_square() {
    std::printf("a still square of six\n");
    const std::map<std::string, P> world = {{"me", {0, 0}},   {"ana", {1.5, 0.5}}, {"bo", {-3, 2}},
                                            {"cy", {4, -4}},  {"di", {-6, -5}},   {"ed", {8, 6}}};
    Square sq("me");
    Rng r{42};
    std::vector<Place> v;
    for (int k = 0; k < 40; ++k) {
        hear_all(sq, world, k * 0.5, r, 4.0);
        v = sq.solve(k * 0.5);
    }
    ok(v.size() == 6 && v[0].id == "me" && v[0].x == 0 && v[0].y == 0, "all six placed, me first at the origin");
    ok(v.size() > 1 && v[1].id == "ana", "the nearest person is drawn nearest");
    const Place* ed = find(v, "ed");
    ok(ed && std::hypot(ed->x, ed->y) > std::hypot(find(v, "ana")->x, find(v, "ana")->y) * 3,
       "the far one is drawn far");
    /* every pair's drawn distance against the truth, as a ratio */
    double worst = 0;
    int pairs = 0, within = 0;
    for (const auto& [a, pa] : world)
        for (const auto& [b, pb] : world) {
            if (a >= b) continue;
            const Place* qa = find(v, a);
            const Place* qb = find(v, b);
            const double drawn = std::hypot(qa->x - qb->x, qa->y - qb->y);
            const double ratio = drawn / dist(pa, pb);
            worst = std::max(worst, std::max(ratio, 1 / ratio));
            ++pairs;
            if (ratio > 0.6 && ratio < 1.6) ++within;
        }
    std::printf("    %d of %d pairs within 0.6-1.6x of the truth, worst %.2fx\n", within, pairs, worst);
    ok(within >= pairs * 8 / 10, "most pairs are drawn within 0.6-1.6x of their true distance");
    auto d = sq.distance("bo", "cy", 20.0);
    ok(d && d->measured && d->meters > 3 && d->meters < 20, "two others' distance is the shared measurement");
}

static void test_still() {
    std::printf("the picture holds still\n");
    const std::map<std::string, P> world = {{"me", {0, 0}}, {"ana", {2, 1}}, {"bo", {-2, 3}}, {"cy", {1, -4}}};
    Square sq("me");
    Rng r{3};
    std::map<std::string, P> prev;
    double worst_step = 0;
    for (int k = 0; k < 120; ++k) {
        hear_all(sq, world, k * 0.5, r, 5.0);
        auto v = sq.solve(k * 0.5);
        if (k > 20)
            for (const Place& p : v)
                if (prev.count(p.id)) worst_step = std::max(worst_step, std::hypot(p.x - prev[p.id].x, p.y - prev[p.id].y));
        for (const Place& p : v) prev[p.id] = {p.x, p.y};
    }
    std::printf("    the largest move of anyone between two frames: %.2f m\n", worst_step);
    ok(worst_step < 0.6, "nobody standing still jumps more than 0.6 m between frames, under 5 dB of noise");
}

static void test_walker() {
    std::printf("someone walks away\n");
    Square sq("me");
    Rng r{11};
    double first = 0, last = 0;
    int backwards = 0;
    double prev = 0;
    for (int k = 0; k < 80; ++k) {
        const double t = k * 0.5;
        const std::map<std::string, P> world = {{"me", {0, 0}}, {"ana", {1 + 0.25 * k, 0}}, {"bo", {0, 3}}};
        hear_all(sq, world, t, r, 3.0);
        auto v = sq.solve(t);
        const Place* a = find(v, "ana");
        const double d = std::hypot(a->x, a->y);
        if (k == 10) first = d;
        if (k > 10 && d < prev - 0.5) ++backwards;
        prev = d;
        last = d;
    }
    std::printf("    drawn at %.1f m early, %.1f m at the end (truly 3.5 and 20.75)\n", first, last);
    ok(last > first * 3, "the walker is drawn further and further away");
    ok(backwards == 0, "and never jumps back toward me by more than half a metre");
}

static void test_partial() {
    std::printf("partial links\n");
    Square sq("me");
    for (int k = 0; k < 10; ++k) {
        sq.hear({"me", "ana", rssi_from_meters(2, -59, 2.2), k * 0.5, std::nullopt});
        sq.hear({"ana", "bo", rssi_from_meters(3, -59, 2.2), k * 0.5, std::nullopt});  // only Ana hears Bo
    }
    auto v = sq.solve(5);
    const Place* bo = find(v, "bo");
    ok(bo && !bo->measured_from_me, "someone only a neighbour hears is still placed, and marked so");
    ok(bo && std::hypot(bo->x, bo->y) > 0.5 && std::hypot(bo->x, bo->y) < 5.5, "within reach of the neighbour's link");
    ok(sq.distance("me", "bo", 5) && !sq.distance("me", "bo", 5)->measured, "my distance to them is read off the layout");
}

static void test_bounds() {
    std::printf("bounded\n");
    Options o;
    o.max_nodes = 12;
    Square sq("me", o);
    for (int i = 0; i < 200; ++i)
        for (int k = 0; k < 3; ++k)
            sq.hear({"me", "p" + std::to_string(i), rssi_from_meters(1 + i * 0.1, -59, 2.2), k * 1.0, std::nullopt});
    auto v = sq.solve(3);
    ok(v.size() == 12, "a crowd of 200 places at most max_nodes");
    ok(find(v, "p0") && find(v, "p10") && !find(v, "p150"), "and they are the nearest");
    sq.forget_old(100);
    ok(sq.links(100).empty() && sq.solve(100).size() == 1, "after max_age_s of silence only I remain");
    sq.hear({"me", "x", -60, 100, std::nullopt});
    sq.forget("x");
    ok(sq.links(100).empty(), "forget removes a node at once");
    sq.hear({"me", "me", -40, 100, std::nullopt});
    sq.hear({"me", "y", NAN, 100, std::nullopt});
    sq.hear({"me", "z", 99, 100, std::nullopt});
    ok(sq.links(100).empty(), "a reading of myself, a NaN and an impossible strength are ignored");
}

static void test_calibration() {
    std::printf("calibration\n");
    Square sq("me");
    for (int k = 0; k < 10; ++k) sq.hear({"me", "loud", -59, k * 0.5, -45.0});  // a louder transmitter
    auto l = sq.link("me", "loud", 5);
    ok(l && l->meters > 3, "an advertisement's own power at one metre is used");
}

int main() {
    std::printf("locate\n");
    test_model();
    test_smoothing();
    test_square();
    test_still();
    test_walker();
    test_partial();
    test_bounds();
    test_calibration();
    if (failures) {
        std::printf("%d FAILED\n", failures);
        return 1;
    }
    std::printf("locate: all ok\n");
    return 0;
}
