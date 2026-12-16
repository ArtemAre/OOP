#include <algorithm>
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct Slice { long long start, stop, step = 1; };

class Playlist {
    std::vector<std::string> items_;

    static void check(const std::string& s) {
        if (s.empty()) throw std::invalid_argument("Empty track");
    }

    std::size_t idx(long long i) const {
        long long n = static_cast<long long>(items_.size());
        if (i < 0) i += n;
        if (i < 0 || i >= n) throw std::out_of_range("Index out of range");
        return static_cast<std::size_t>(i);
    }

    std::vector<std::string> make_slice(Slice sl, long long n) const {
        std::vector<std::string> res;
        long long s = (sl.start < 0) ? sl.start + n : sl.start;
        long long e = (sl.stop < 0) ? sl.stop + n : sl.stop;
        if (sl.step > 0) {
            for (long long i = std::clamp(s, 0LL, n);
                 i < std::clamp(e, 0LL, n); i += sl.step) {
                res.push_back(items_[static_cast<std::size_t>(i)]);
            }
        } else {
            s = std::min(s, n - 1);
            e = std::max(e, -1LL);
            for (long long i = s; i > e && i >= 0; i += sl.step) {
                res.push_back(items_[static_cast<std::size_t>(i)]);
            }
        }
        return res;
    }

public:
    using Iter = std::vector<std::string>::const_iterator;
    Playlist() = default;
    Playlist(std::initializer_list<std::string> list) : items_(list) {
        for (const auto& t : items_) check(t);
    }
    explicit Playlist(std::vector<std::string> list) : items_(std::move(list)) {
        for (const auto& t : items_) check(t);
    }
    std::size_t len() const { return items_.size(); }
    explicit operator bool() const { return !items_.empty(); }
    const std::string& operator[](long long i) const { return items_[idx(i)]; }
    Playlist slice(Slice sl) const {
        if (sl.step == 0) throw std::invalid_argument("Zero step");
        return Playlist(make_slice(sl, static_cast<long long>(items_.size())));
    }
    bool contains(const std::string& t) const {
        return std::find(items_.begin(), items_.end(), t) != items_.end();
    }
    Playlist& operator+=(const std::string& t) {
        check(t); items_.push_back(t); return *this;
    }
    Iter begin() const { return items_.begin(); }
    Iter end() const { return items_.end(); }
};

static Playlist operator+(const Playlist& a, const Playlist& b) {
    std::vector<std::string> out(a.begin(), a.end());
    out.insert(out.end(), b.begin(), b.end());
    return Playlist(std::move(out));
}

static bool operator==(const Playlist& a, const Playlist& b) {
    return a.len() == b.len() && std::equal(a.begin(), a.end(), b.begin());
}

static void test_playlist() {
    Playlist p{"A", "B", "C", "D"};
    assert(p.len() == 4 && static_cast<bool>(p) && p[-1] == "D");
    assert(p.contains("B") && !p.contains("X"));
    assert(p.slice({1, 3}) == Playlist({"B", "C"}));
    assert(p.slice({3, -1, -1}) == Playlist({"D", "C", "B", "A"}));
    std::vector<std::string> got;
    for (const auto& x : p) got.push_back(x);
    assert(got == std::vector<std::string>({"A", "B", "C", "D"}));
    Playlist p2{"E"};
    p2 += "F";
    assert((p + p2).len() == 6);
    Playlist empty;
    assert(!static_cast<bool>(empty) && empty.len() == 0);
}

int main() {
    test_playlist();
    return 0;
}