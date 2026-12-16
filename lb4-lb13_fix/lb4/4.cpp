#include <cassert>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

class Time {
    long long hours_, minutes_, seconds_;

    static long long to_sec(long long h, long long m, long long s) {
        return h * 3600 + m * 60 + s;
    }

    static Time from_sec(long long sec) {
        if (sec < 0) sec = 0;
        return Time(sec / 3600, (sec % 3600) / 60, sec % 60);
    }

    void norm() {
        if (hours_ < 0 || minutes_ < 0 || seconds_ < 0) {
            throw std::invalid_argument("Negative time");
        }
        long long total = to_sec(hours_, minutes_, seconds_);
        hours_ = total / 3600;
        minutes_ = (total % 3600) / 60;
        seconds_ = total % 60;
    }

public:
    Time(long long h = 0, long long m = 0, long long s = 0)
        : hours_(h), minutes_(m), seconds_(s) { norm(); }

    long long hours() const { return hours_; }
    long long minutes() const { return minutes_; }
    long long seconds() const { return seconds_; }
    long long total_seconds() const { return to_sec(hours_, minutes_, seconds_); }
    Time operator+(const Time& o) const {
        return from_sec(total_seconds() + o.total_seconds());
    }
    Time operator-(const Time& o) const {
        long long d = total_seconds() - o.total_seconds();
        return from_sec(d < 0 ? 0 : d);
    }
    bool operator==(const Time& o) const {
        return total_seconds() == o.total_seconds();
    }
    std::size_t hash() const { return std::hash<long long>{}(total_seconds()); }

    std::string str() const {
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << hours_ << ":"
            << std::setw(2) << std::setfill('0') << minutes_ << ":"
            << std::setw(2) << std::setfill('0') << seconds_;
        return oss.str();
    }

    std::string repr() const {
        return "Time(" + std::to_string(hours_) + ", " +
               std::to_string(minutes_) + ", " + std::to_string(seconds_) + ")";
    }
};

namespace std {
template <>
struct hash<Time> {
    std::size_t operator()(const Time& t) const noexcept { return t.hash(); }
};
}

static void test_norm_and_math() {
    const Time t1(1, 75, 125), t2(0, 45, 55);
    assert(t1.str() == "02:17:05" && t1.repr() == "Time(2, 17, 5)");
    assert((t1 + t2).str() == "03:03:00");
    assert((t2 - t1).str() == "00:00:00");
    assert(t1.str() == "02:17:05" && t2.str() == "00:45:55");
}

static void test_eq_hash_err() {
    const Time a(1, 30, 0), b(0, 90, 0);
    assert(a == b);
    assert(a.hash() == b.hash() && std::hash<Time>{}(a) == std::hash<Time>{}(b));
    bool threw = false;
    try { Time bad(0, -5, 0); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
}

int main() {
    test_norm_and_math();
    test_eq_hash_err();
    return 0;
}