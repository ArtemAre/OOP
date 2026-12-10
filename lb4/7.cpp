#include <algorithm>
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Playlist {
private:
    std::vector<std::string> tracks_;

    static void validate_track(const std::string& track) {
        if (track.empty()) {
            throw std::invalid_argument("Track title cannot be empty");
        }
    }

    std::size_t normalize_index(long long index) const {
        long long n = static_cast<long long>(tracks_.size());
        if (index < 0) {
            index += n;
        }
        if (index < 0 || index >= n) {
            throw std::out_of_range("Playlist index out of range");
        }
        return static_cast<std::size_t>(index);
    }

    static std::size_t clamp_start(long long start, long long len, long long step) {
        if (step > 0) {
            if (start < 0) {
                start += len;
            }
            if (start < 0) {
                start = 0;
            }
            if (start > len) {
                start = len;
            }
        } else {
            if (start < 0) {
                start += len;
            }
            if (start < 0) {
                return static_cast<std::size_t>(-1);
            }
            if (start >= len) {
                start = len - 1;
            }
        }
        return static_cast<std::size_t>(start);
    }

    static long long clamp_stop(long long stop, long long len, long long step) {
        if (step > 0) {
            if (stop < 0) {
                stop += len;
            }
            if (stop < 0) {
                stop = 0;
            }
            if (stop > len) {
                stop = len;
            }
        } else {
            if (stop < 0) {
                stop += len;
            }
            if (stop < -1) {
                stop = -1;
            }
            if (stop >= len) {
                stop = len - 1;
            }
        }
        return stop;
    }

public:
    Playlist() = default;

    Playlist(std::initializer_list<std::string> tracks) : tracks_(tracks) {
        for (const auto& t : tracks_) {
            validate_track(t);
        }
    }

    explicit Playlist(const std::vector<std::string>& tracks) : tracks_(tracks) {
        for (const auto& t : tracks_) {
            validate_track(t);
        }
    }

    std::size_t len() const {
        return tracks_.size();
    }

    bool empty() const {
        return tracks_.empty();
    }

    explicit operator bool() const {
        return !tracks_.empty();
    }

    const std::string& operator[](long long index) const {
        return tracks_[normalize_index(index)];
    }

    Playlist slice(long long start, long long stop, long long step = 1) const {
        if (step == 0) {
            throw std::invalid_argument("Slice step cannot be zero");
        }
        long long n = static_cast<long long>(tracks_.size());
        std::vector<std::string> result;

        if (step > 0) {
            long long s = clamp_start(start, n, step);
            long long e = clamp_stop(stop, n, step);
            for (long long i = s; i < e; i += step) {
                result.push_back(tracks_[static_cast<std::size_t>(i)]);
            }
        } else {
            long long s = (start < 0) ? start + n : start;
            if (s >= n) {
                s = n - 1;
            }
            long long e = (stop < 0) ? stop + n : stop;
            if (e < -1) {
                e = -1;
            }
            for (long long i = s; i > e && i >= 0; i += step) {
                result.push_back(tracks_[static_cast<std::size_t>(i)]);
            }
        }
        return Playlist(std::move(result));
    }

    bool contains(const std::string& track) const {
        return std::find(tracks_.begin(), tracks_.end(), track) != tracks_.end();
    }

    std::vector<std::string>::const_iterator begin() const {
        return tracks_.begin();
    }

    std::vector<std::string>::const_iterator end() const {
        return tracks_.end();
    }

    Playlist operator+(const Playlist& other) const {
        std::vector<std::string> combined = tracks_;
        combined.insert(combined.end(), other.tracks_.begin(), other.tracks_.end());
        return Playlist(std::move(combined));
    }

    Playlist& operator+=(const std::string& track) {
        validate_track(track);
        tracks_.push_back(track);
        return *this;
    }

    bool operator==(const Playlist& other) const {
        return tracks_ == other.tracks_;
    }

    bool operator!=(const Playlist& other) const {
        return !(*this == other);
    }

    std::string str() const {
        std::ostringstream oss;
        oss << "[";
        for (std::size_t i = 0; i < tracks_.size(); ++i) {
            if (i > 0) {
                oss << ", ";
            }
            oss << "'" << tracks_[i] << "'";
        }
        oss << "]";
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Playlist(" << str() << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Playlist& p) {
        return os << p.str();
    }
};

static void test_indexing_slicing_and_iteration() {
    Playlist p{"Song A", "Song B", "Song C", "Song D"};
    assert(p.len() == 4);
    assert(static_cast<bool>(p));
    assert(p[0] == "Song A");
    assert(p[-1] == "Song D");
    assert(p.contains("Song B"));
    assert(!p.contains("Song Z"));

    const Playlist sub = p.slice(1, 3);
    assert(sub == Playlist({"Song B", "Song C"}));

    const Playlist rev = p.slice(3, -1, -1);
    assert(rev == Playlist({"Song D", "Song C", "Song B", "Song A"}));

    std::vector<std::string> collected;
    for (const auto& track : p) {
        collected.push_back(track);
    }
    assert(collected == std::vector<std::string>({"Song A", "Song B", "Song C", "Song D"}));
    assert(p.str() == "['Song A', 'Song B', 'Song C', 'Song D']");
    assert(p.repr() == "Playlist(['Song A', 'Song B', 'Song C', 'Song D'])");
}

static void test_concatenation_and_immutability() {
    const Playlist p1{"Track 1", "Track 2"};
    const Playlist p2{"Track 3"};

    const Playlist merged = p1 + p2;
    assert(merged == Playlist({"Track 1", "Track 2", "Track 3"}));
    assert(p1 == Playlist({"Track 1", "Track 2"}));
    assert(p2 == Playlist({"Track 3"}));

    Playlist mutable_p{"Init"};
    mutable_p += "Next";
    assert(mutable_p == Playlist({"Init", "Next"}));

    const Playlist empty;
    assert(empty.len() == 0);
    assert(!static_cast<bool>(empty));
}

static void test_validation_and_bounds() {
    bool empty_track_threw = false;
    try {
        Playlist bad{""};
    } catch (const std::invalid_argument&) {
        empty_track_threw = true;
    }
    assert(empty_track_threw);

    bool bad_plus_eq_threw = false;
    try {
        Playlist p{"Valid"};
        p += "";
    } catch (const std::invalid_argument&) {
        bad_plus_eq_threw = true;
    }
    assert(bad_plus_eq_threw);

    bool out_of_range_threw = false;
    try {
        Playlist p{"Only One"};
        (void)p[5];
    } catch (const std::out_of_range&) {
        out_of_range_threw = true;
    }
    assert(out_of_range_threw);
}

int main() {
    test_indexing_slicing_and_iteration();
    test_concatenation_and_immutability();
    test_validation_and_bounds();
    return 0;
}