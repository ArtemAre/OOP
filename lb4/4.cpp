#include <cassert>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class Time {
private:
    long long hours_;
    long long minutes_;
    long long seconds_;

    static long long to_seconds(long long h, long long m, long long s) {
        return h * 3600 + m * 60 + s;
    }

    static Time from_seconds(long long total_sec) {
        if (total_sec < 0) {
            total_sec = 0;
        }
        long long h = total_sec / 3600;
        long long rem = total_sec % 3600;
        long long m = rem / 60;
        long long s = rem % 60;
        return Time(h, m, s);
    }

    void validate() const {
        if (hours_ < 0 || minutes_ < 0 || seconds_ < 0) {
            throw std::invalid_argument("Time components cannot be negative");
        }
    }

    void normalize() {
        long long total = to_seconds(hours_, minutes_, seconds_);
        hours_ = total / 3600;
        long long rem = total % 3600;
        minutes_ = rem / 60;
        seconds_ = rem % 60;
    }

public:
    Time(long long hours = 0, long long minutes = 0, long long seconds = 0)
        : hours_(hours), minutes_(minutes), seconds_(seconds) {
        validate();
        normalize();
    }

    long long hours() const {
        return hours_;
    }

    long long minutes() const {
        return minutes_;
    }

    long long seconds() const {
        return seconds_;
    }

    long long total_seconds() const {
        return to_seconds(hours_, minutes_, seconds_);
    }

    Time operator+(const Time& other) const {
        return from_seconds(total_seconds() + other.total_seconds());
    }

    Time operator-(const Time& other) const {
        long long diff = total_seconds() - other.total_seconds();
        if (diff < 0) {
            diff = 0;
        }
        return from_seconds(diff);
    }

    bool operator==(const Time& other) const {
        return total_seconds() == other.total_seconds();
    }

    bool operator!=(const Time& other) const {
        return !(*this == other);
    }

    bool operator<(const Time& other) const {
        return total_seconds() < other.total_seconds();
    }

    bool operator<=(const Time& other) const {
        return *this < other || *this == other;
    }

    bool operator>(const Time& other) const {
        return other < *this;
    }

    bool operator>=(const Time& other) const {
        return other <= *this;
    }

    std::size_t hash() const {
        return std::hash<long long>{}(total_seconds());
    }

    std::string str() const {
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << hours_ << ":"
            << std::setw(2) << std::setfill('0') << minutes_ << ":"
            << std::setw(2) << std::setfill('0') << seconds_;
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Time(" << hours_ << ", " << minutes_ << ", " << seconds_ << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Time& t) {
        return os << t.str();
    }
};

namespace std {
template <>
struct hash<Time> {
    std::size_t operator()(const Time& t) const noexcept {
        return t.hash();
    }
};
}

static void test_normalization_and_immutability() {
    const Time t1(1, 75, 125);
    assert(t1.str() == "02:17:05");
    assert(t1.repr() == "Time(2, 17, 5)");

    const Time t2(0, 45, 55);
    const Time sum = t1 + t2;
    assert(sum.str() == "03:03:00");
    assert(t1.str() == "02:17:05");
    assert(t2.str() == "00:45:55");

    const Time diff = t2 - t1;
    assert(diff.str() == "00:00:00");
    assert(t2.str() == "00:45:55");
}

static void test_comparisons_and_hash() {
    const Time a(1, 30, 0);
    const Time b(0, 90, 0);
    const Time c(2, 0, 0);

    assert(a == b);
    assert(a <= b);
    assert(a >= b);
    assert(a < c);
    assert(c > a);
    assert(a != c);
    assert(a.hash() == b.hash());
    assert(std::hash<Time>{}(a) == std::hash<Time>{}(b));
}

static void test_validation() {
    bool threw = false;
    try {
        Time bad(0, -5, 0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test_normalization_and_immutability();
    test_comparisons_and_hash();
    test_validation();
    return 0;
}