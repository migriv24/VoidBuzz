/* locate.cpp — see voidbuzz/locate.hpp for what this is and why each step. */
#include "voidbuzz/locate.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <queue>
#include <set>

namespace voidbuzz::locate {

namespace {

constexpr double kPi = 3.14159265358979323846;

double clampd(double v, double lo, double hi) { return std::max(lo, std::min(hi, v)); }

/* A stable angle for a node nobody has placed yet: the same id starts in the
 * same direction on every device and every run, so a first picture does not
 * depend on the order things were heard in. */
double angle_of(const std::string& id) {
    std::uint64_t h = 1469598103934665603ull;
    for (unsigned char c : id) h = (h ^ c) * 1099511628211ull;
    return (double)(h % 100000) / 100000.0 * 2.0 * kPi;
}

double median_of(std::vector<double> v) {
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end());
    const std::size_t n = v.size();
    return n % 2 ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

std::pair<std::string, std::string> ordered(const std::string& a, const std::string& b) {
    return a < b ? std::make_pair(a, b) : std::make_pair(b, a);
}

}  // namespace

double meters_from_rssi(double rssi_dbm, double ref_dbm_at_1m, double n) {
    if (!(n > 0)) n = 2.0;
    return std::pow(10.0, (ref_dbm_at_1m - rssi_dbm) / (10.0 * n));
}

double rssi_from_meters(double meters, double ref_dbm_at_1m, double n) {
    if (!(n > 0)) n = 2.0;
    if (!(meters > 0)) meters = 1e-3;
    return ref_dbm_at_1m - 10.0 * n * std::log10(meters);
}

Square::Square(std::string self, Options options) : self_(std::move(self)), opt_(options) {
    if (opt_.window == 0) opt_.window = 1;
    if (opt_.max_nodes < 1) opt_.max_nodes = 1;
    if (!(opt_.half_life_s > 0)) opt_.half_life_s = 1.0;
    opt_.glide = clampd(opt_.glide, 0.01, 1.0);
}

void Square::hear(const Sighting& s) {
    if (s.from.empty() || s.to.empty() || s.from == s.to) return;
    if (!std::isfinite(s.rssi_dbm) || !std::isfinite(s.t)) return;
    if (s.rssi_dbm > 20 || s.rssi_dbm < -130) return;  // not a radio reading
    Directed& d = heard_[{s.from, s.to}];
    d.window.push_back({s.rssi_dbm, s.t});
    if (d.window.size() > opt_.window) d.window.erase(d.window.begin(), d.window.end() - (std::ptrdiff_t)opt_.window);
    std::vector<double> v;
    v.reserve(d.window.size());
    for (const Reading& r : d.window) v.push_back(r.rssi);
    const double med = median_of(v);
    if (d.count == 0) {
        d.avg = med;
        d.avg_t = s.t;
        d.spread = 0;
    } else {
        const double dt = s.t - d.avg_t;
        /* a reading out of order moves the average a little, never backwards in time */
        const double alpha = dt > 0 ? 1.0 - std::pow(0.5, dt / opt_.half_life_s) : 0.05;
        d.avg += alpha * (med - d.avg);
        d.spread += 0.2 * (std::fabs(s.rssi_dbm - d.avg) - d.spread);
        d.avg_t = std::max(d.avg_t, s.t);
    }
    if (s.ref_dbm_at_1m && std::isfinite(*s.ref_dbm_at_1m) && *s.ref_dbm_at_1m < 0 && *s.ref_dbm_at_1m > -100) {
        d.ref = *s.ref_dbm_at_1m;
        d.has_ref = true;
    }
    ++d.count;
}

void Square::forget_old(double now) {
    for (auto it = heard_.begin(); it != heard_.end();) {
        const double newest = it->second.window.empty() ? -1e300 : it->second.window.back().t;
        if (newest < now - opt_.max_age_s) it = heard_.erase(it);
        else ++it;
    }
    std::set<std::string> alive{self_};
    for (const auto& [k, d] : heard_) alive.insert(k.first), alive.insert(k.second);
    for (auto it = pos_.begin(); it != pos_.end();) it = alive.count(it->first) ? std::next(it) : pos_.erase(it);
    last_.erase(std::remove_if(last_.begin(), last_.end(), [&](const Place& p) { return !alive.count(p.id); }),
                last_.end());
}

void Square::forget(const std::string& id) {
    if (id == self_) return;
    for (auto it = heard_.begin(); it != heard_.end();)
        it = (it->first.first == id || it->first.second == id) ? heard_.erase(it) : std::next(it);
    pos_.erase(id);
    last_.erase(std::remove_if(last_.begin(), last_.end(), [&](const Place& p) { return p.id == id; }), last_.end());
}

std::vector<Link> Square::links(double now) const {
    struct Acc {
        double rssi = 0, ref = 0, spread = 0, newest = -1e300;
        int dirs = 0, refs = 0, samples = 0;
    };
    std::map<std::pair<std::string, std::string>, Acc> acc;
    for (const auto& [k, d] : heard_) {
        if (d.window.empty() || d.count == 0) continue;
        const double newest = d.window.back().t;
        if (newest < now - opt_.max_age_s) continue;
        Acc& a = acc[ordered(k.first, k.second)];
        a.rssi += d.avg;
        a.spread += d.spread;
        a.newest = std::max(a.newest, newest);
        ++a.dirs;
        a.samples += d.count;
        if (d.has_ref) a.ref += d.ref, ++a.refs;
    }
    std::vector<Link> out;
    out.reserve(acc.size());
    const double per_db = std::log(10.0) / (10.0 * opt_.path_loss_n);
    for (const auto& [k, a] : acc) {
        Link l;
        l.a = k.first;
        l.b = k.second;
        l.rssi_dbm = a.rssi / a.dirs;
        const double ref = a.refs ? a.ref / a.refs : opt_.ref_dbm_at_1m;
        l.meters = clampd(meters_from_rssi(l.rssi_dbm, ref, opt_.path_loss_n), opt_.min_m, opt_.max_m);
        /* a single reading is as unsure as indoor shadowing; many settle toward
         * what the link itself has shown, never below a third of the floor */
        const double floor_db = opt_.shadowing_db / std::sqrt((double)std::min(a.samples, 9));
        const double sigma_db = std::max({floor_db, a.spread / a.dirs, opt_.shadowing_db / 3.0}) / std::sqrt((double)a.dirs);
        l.sigma_m = l.meters * per_db * sigma_db;
        l.age_s = std::max(0.0, now - a.newest);
        l.samples = a.samples;
        out.push_back(std::move(l));
    }
    return out;
}

std::optional<Link> Square::link(const std::string& a, const std::string& b, double now) const {
    const auto key = ordered(a, b);
    for (Link& l : links(now))
        if (l.a == key.first && l.b == key.second) return l;
    return std::nullopt;
}

std::vector<Place> Square::solve(double now) {
    const std::vector<Link> ls = links(now);
    std::map<std::string, std::vector<const Link*>> adj;
    for (const Link& l : ls) adj[l.a].push_back(&l), adj[l.b].push_back(&l);

    /* Who is placed: me, and the nearest others I can reach through links
     * (Dijkstra over metres), at most max_nodes in all. */
    std::map<std::string, double> dist{{self_, 0.0}};
    std::vector<std::string> order;
    {
        using Q = std::pair<double, std::string>;
        std::priority_queue<Q, std::vector<Q>, std::greater<Q>> q;
        q.push({0.0, self_});
        std::set<std::string> done;
        while (!q.empty() && order.size() < opt_.max_nodes) {
            auto [d, id] = q.top();
            q.pop();
            if (done.count(id)) continue;
            done.insert(id);
            order.push_back(id);
            for (const Link* l : adj[id]) {
                const std::string& o = l->a == id ? l->b : l->a;
                const double nd = d + l->meters;
                auto it = dist.find(o);
                if (it == dist.end() || nd < it->second) {
                    dist[o] = nd;
                    q.push({nd, o});
                }
            }
        }
    }
    std::set<std::string> chosen(order.begin(), order.end());
    const std::size_t n = order.size();
    std::map<std::string, std::size_t> index;
    for (std::size_t i = 0; i < n; ++i) index[order[i]] = i;

    /* Starting places: the last layout where there is one; otherwise beside an
     * already placed neighbour, at the measured distance, in the id's own
     * direction. `order` is nearest first, so a neighbour is placed before. */
    std::vector<double> x(n, 0.0), y(n, 0.0);
    std::vector<bool> placed(n, false);
    placed[0] = true;  // me, at the origin
    for (std::size_t i = 1; i < n; ++i) {
        auto p = pos_.find(order[i]);
        if (p != pos_.end()) {
            x[i] = p->second.first, y[i] = p->second.second, placed[i] = true;
            continue;
        }
        const Link* best = nullptr;
        std::size_t from = 0;
        for (const Link* l : adj[order[i]]) {
            const std::string& o = l->a == order[i] ? l->b : l->a;
            auto j = index.find(o);
            if (j == index.end() || !placed[j->second]) continue;
            if (!best || l->meters < best->meters) best = l, from = j->second;
        }
        const double a = angle_of(order[i]);
        const double d = best ? best->meters : 1.0;
        x[i] = x[from] + d * std::cos(a);
        y[i] = y[from] + d * std::sin(a);
        placed[i] = true;
    }

    /* Stress majorization, node by node (Gansner, Koren and North's local
     * update): each node moves to the weighted mean of where each of its links
     * would put it. Weights 1/sigma^2: a near link, which is surer, counts more.
     * I stay at the origin; translation is free, so that costs nothing. */
    struct Edge { std::size_t j; double d, w; };
    std::vector<std::vector<Edge>> E(n);
    for (const Link& l : ls) {
        auto a = index.find(l.a), b = index.find(l.b);
        if (a == index.end() || b == index.end()) continue;
        const double w = 1.0 / std::max(1e-6, l.sigma_m * l.sigma_m);
        E[a->second].push_back({b->second, l.meters, w});
        E[b->second].push_back({a->second, l.meters, w});
    }
    for (int it = 0; it < opt_.iterations; ++it) {
        for (std::size_t i = 1; i < n; ++i) {
            double sx = 0, sy = 0, sw = 0;
            for (const Edge& e : E[i]) {
                double dx = x[i] - x[e.j], dy = y[i] - y[e.j];
                double len = std::hypot(dx, dy);
                if (len < 1e-9) {  // on top of each other: part them in the id's direction
                    const double a = angle_of(order[i]);
                    dx = std::cos(a), dy = std::sin(a), len = 1.0;
                }
                sx += e.w * (x[e.j] + e.d * dx / len);
                sy += e.w * (y[e.j] + e.d * dy / len);
                sw += e.w;
            }
            if (sw > 0) x[i] = sx / sw, y[i] = sy / sw;
        }
    }

    /* Align to the last solve: turn about me (and mirror, if that fits better),
     * so the square never spins or flips between frames. */
    {
        std::vector<std::pair<std::size_t, std::pair<double, double>>> common;
        for (std::size_t i = 1; i < n; ++i) {
            auto p = pos_.find(order[i]);
            if (p != pos_.end()) common.push_back({i, p->second});
        }
        auto fit = [&](bool mirror, double& theta) {
            double a = 0, b = 0;
            for (const auto& [i, p] : common) {
                const double qx = x[i], qy = mirror ? -y[i] : y[i];
                a += qx * p.first + qy * p.second;
                b += qx * p.second - qy * p.first;
            }
            theta = std::atan2(b, a);
            double err = 0;
            const double c = std::cos(theta), s = std::sin(theta);
            for (const auto& [i, p] : common) {
                const double qx = x[i], qy = mirror ? -y[i] : y[i];
                const double rx = c * qx - s * qy, ry = s * qx + c * qy;
                err += (rx - p.first) * (rx - p.first) + (ry - p.second) * (ry - p.second);
            }
            return err;
        };
        if (!common.empty()) {
            double t0 = 0, t1 = 0;
            const double e0 = fit(false, t0);
            /* one point cannot tell a mirror from a turn: keep the handedness */
            const double e1 = common.size() >= 2 ? fit(true, t1) : std::numeric_limits<double>::infinity();
            const bool mirror = e1 < e0 * 0.9;  // mirror only when clearly better
            const double th = mirror ? t1 : t0;
            const double c = std::cos(th), s = std::sin(th);
            for (std::size_t i = 1; i < n; ++i) {
                const double qx = x[i], qy = mirror ? -y[i] : y[i];
                x[i] = c * qx - s * qy;
                y[i] = s * qx + c * qy;
            }
        }
    }

    /* Glide, and keep only who is placed now. */
    std::map<std::string, std::pair<double, double>> next;
    for (std::size_t i = 0; i < n; ++i) {
        double nx = x[i], ny = y[i];
        auto p = pos_.find(order[i]);
        if (i > 0 && p != pos_.end()) {
            nx = p->second.first + opt_.glide * (x[i] - p->second.first);
            ny = p->second.second + opt_.glide * (y[i] - p->second.second);
        }
        if (i == 0) nx = ny = 0;
        next[order[i]] = {nx, ny};
    }
    pos_ = std::move(next);

    std::vector<Place> out;
    out.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        Place p;
        p.id = order[i];
        p.x = pos_[order[i]].first;
        p.y = pos_[order[i]].second;
        double inv = 0;
        for (const Link* l : adj[order[i]]) {
            const std::string& o = l->a == order[i] ? l->b : l->a;
            if (!chosen.count(o)) continue;
            inv += 1.0 / std::max(1e-6, l->sigma_m * l->sigma_m);
            if (o == self_) p.measured_from_me = true;
        }
        p.sigma_m = i == 0 ? 0.0 : (inv > 0 ? 1.0 / std::sqrt(inv) : opt_.max_m);
        out.push_back(std::move(p));
    }
    std::sort(out.begin() + (out.empty() ? 0 : 1), out.end(), [](const Place& a, const Place& b) {
        return std::hypot(a.x, a.y) < std::hypot(b.x, b.y);
    });
    last_ = out;
    return out;
}

std::optional<Distance> Square::distance(const std::string& a, const std::string& b, double now) const {
    if (a == b) return Distance{0, 0, true};
    if (auto l = link(a, b, now)) return Distance{l->meters, l->sigma_m, true};
    const Place* pa = nullptr;
    const Place* pb = nullptr;
    for (const Place& p : last_) {
        if (p.id == a) pa = &p;
        if (p.id == b) pb = &p;
    }
    if (!pa || !pb) return std::nullopt;
    return Distance{std::hypot(pa->x - pb->x, pa->y - pb->y), std::hypot(pa->sigma_m, pb->sigma_m), false};
}

}  // namespace voidbuzz::locate
