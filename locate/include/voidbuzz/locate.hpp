/*
 * voidbuzz/locate.hpp — where things are, relative to me, from noisy signals.
 *
 * Void Buzz's first code (2026-12-20), asked for by Void Hormiga's author for
 * its Plaza: "a user should be able to scroll around too, their avatar is in
 * the middle of the screen. the distance of the bluetooth signal can more or
 * less be reflected on the plaza itself ... we can use a lot of smoothing and
 * such so there's less jittering. We also need to consider the signals these
 * devices share with each other, to establish relative positionings from each
 * other. This positioning system should likely be an engine to be reused by
 * other void applications later." A plaza, a game and a drone all need the
 * same thing, so it lives here, and knows nothing of any of them.
 *
 * WHAT GOES IN: sightings. "A heard B at -67 dBm at time t." Any device's
 * sightings, not only mine: devices share what they hear, so every device can
 * hold the same small graph.
 *
 * WHAT COMES OUT: a 2D position for each node, in metres, with ME at the
 * origin, and how unsure each one is. Distances between any two nodes, as
 * measured (smoothed) or as the layout puts them.
 *
 * HOW, and why each step:
 *  1. Per directed link, a short window of readings. Its MEDIAN throws away a
 *     spike (a phone turned in a hand), and an exponential average of the
 *     medians, by a half-life, takes out the wobble that is left.
 *  2. Both directions of a link are averaged (A hears B, B hears A), then the
 *     log-distance model turns dBm into metres:
 *         d = 10 ^ ((P_1m - rssi) / (10 n))
 *     P_1m is what a receiver reads one metre away (from the advertisement's
 *     transmit power when it has one), n the path-loss exponent (2 in open
 *     air, 2-3 indoors).
 *  3. Stress majorization places the nodes so their distances fit the
 *     measured ones, weighted by how sure each link is, warm-started from the
 *     last layout so the picture moves rather than jumps. Links nobody
 *     measured are simply absent.
 *  4. Distances say nothing about rotation or mirroring. Each new layout is
 *     turned (and, if that fits better, mirrored) onto the previous one, so the
 *     square never spins.
 *  5. Then a glide: each node moves only part of the way to where the solve put
 *     it.
 *
 * HONEST LIMITS: a phone in a pocket and one in a hand differ by 10-20 dB;
 * walls and bodies absorb. Indoors, a distance from signal strength is often
 * wrong by half. This says who is closer to whom, roughly, and steadily; it does
 * not measure a room. Never present its metres as exact.
 *
 * BOUNDED, by construction: at most `max_nodes` nodes (the nearest to me by
 * measured distance) are placed, each directed link keeps at most `window`
 * readings, and anything not heard for `max_age_s` is forgotten. One solve is
 * O(max_nodes^2 * iterations), whatever the size of the crowd around it.
 *
 * Pure: no radio, no clock (every call takes `now`), no threads, no I/O. Ids
 * are opaque strings the caller chooses.
 */
#pragma once

#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace voidbuzz::locate {

struct Options {
    double ref_dbm_at_1m = -59.0;  // what a receiver reads at one metre when a sighting does not say
    double path_loss_n = 2.2;      // indoors, a little above open air
    double min_m = 0.3, max_m = 40.0;  // a distance is clamped into this
    std::size_t window = 9;        // readings kept per directed link (the median's window)
    double half_life_s = 4.0;      // the average's memory
    double max_age_s = 30.0;       // a link not heard for this long is forgotten
    std::size_t max_nodes = 32;    // placed at most, me included
    int iterations = 40;           // majorization sweeps per solve
    double glide = 0.35;           // how far toward the new solve a node moves each time (1 = all the way)
    double shadowing_db = 6.0;     // the floor of a link's spread, dB (indoor shadowing)
};

struct Sighting {
    std::string from, to;      // `from` heard `to`
    double rssi_dbm = 0;
    double t = 0;              // seconds, any epoch, the same for every call
    std::optional<double> ref_dbm_at_1m;  // the advertisement's own calibration, when it carries one
};

struct Link {
    std::string a, b;          // a < b
    double meters = 0;         // the smoothed estimate
    double sigma_m = 0;        // how unsure, metres (one standard deviation)
    double rssi_dbm = 0;       // the smoothed reading it came from
    double age_s = 0;          // since the newest reading either way
    int samples = 0;           // readings behind it, both directions
};

struct Place {
    std::string id;
    double x = 0, y = 0;       // metres; me at (0, 0)
    double sigma_m = 0;        // how unsure the place is
    bool measured_from_me = false;  // I hear it (or it hears me) directly
};

struct Distance {
    double meters = 0, sigma_m = 0;
    bool measured = false;     // from a link; false = read off the layout
};

/* The log-distance model, and its inverse. */
double meters_from_rssi(double rssi_dbm, double ref_dbm_at_1m, double n);
double rssi_from_meters(double meters, double ref_dbm_at_1m, double n);

class Square {
  public:
    explicit Square(std::string self, Options options = {});

    const std::string& self() const { return self_; }
    const Options& options() const { return opt_; }

    /* A reading. A reading of a node by itself, or with no ids, is ignored. */
    void hear(const Sighting& s);
    /* Everything older than max_age_s before `now` goes, links and nodes. */
    void forget_old(double now);
    /* A node leaves at once (it said goodbye, or the caller blocked it). */
    void forget(const std::string& id);

    /* Smoothed links, both directions combined, newest knowledge at `now`. */
    std::vector<Link> links(double now) const;
    std::optional<Link> link(const std::string& a, const std::string& b, double now) const;

    /* Place everyone (at most max_nodes, nearest first), me at the origin,
     * aligned to the last solve. Call it as often as the picture needs (once a
     * second is plenty); each call glides from the last. */
    std::vector<Place> solve(double now);
    /* The last solve's places, without solving again. */
    const std::vector<Place>& places() const { return last_; }

    /* Between any two nodes: the measured link when there is one, else the
     * last layout's distance (measured = false). Nothing when either is not
     * placed and they share no link. */
    std::optional<Distance> distance(const std::string& a, const std::string& b, double now) const;

  private:
    struct Reading { double rssi, t; };
    struct Directed {
        std::vector<Reading> window;  // newest last
        double avg = 0;               // the average of medians, dBm
        double avg_t = -1e300;        // when avg was last moved
        double spread = 0;            // a running mean absolute deviation, dB
        double ref = 0;
        bool has_ref = false;
        int count = 0;
    };
    std::string self_;
    Options opt_;
    std::map<std::pair<std::string, std::string>, Directed> heard_;  // (from, to)
    std::map<std::string, std::pair<double, double>> pos_;           // the glided layout
    std::vector<Place> last_;
};

}  // namespace voidbuzz::locate
