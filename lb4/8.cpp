#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Version {
private:
    std::vector<int> parts_;

    static void parse_and_validate(const std::string& raw, std::vector<int>& out) {
        out.clear();
        if (raw.empty()) {
            throw std::invalid_argument("Version string cannot be empty");
        }

        std::size_t pos = 0;
        while (pos < raw.size()) {
            std::size_t dot = raw.find('.', pos);
            std::string token = (dot == std::string::npos)
                                    ? raw.substr(pos)
                                    : raw.substr(pos, dot - pos);

            if (token.empty()) {
                throw std::invalid_argument("Empty version component");
            }
            for (char ch : token) {
                if (!std::isdigit(static_cast<unsigned char>(ch))) {
                    throw std::invalid_argument("Version component must be a non-negative integer");
                }
            }

            int value = 0;
            try {
                value = std::stoi(token);
            } catch (...) {
                throw std::invalid_argument("Version component out of range");
            }
            if (value < 0) {
                throw std::invalid_argument("Version component cannot be negative");
            }
            out.push_back(value);

            if (dot == std::string::npos) {
                break;
            }
            pos = dot + 1;
            if (pos == raw.size()) {
                throw std::invalid_argument("Trailing dot in version string");
            }
        }
    }

    static int compare_parts(const std::vector<int>& a, const std::vector<int>& b) {
        std::size_t max_len = std::max(a.size(), b.size());
        for (std::size_t i = 0; i < max_len; ++i) {
            int va = (i < a.size()) ? a[i] : 0;
            int vb = (i < b.size()) ? b[i] : 0;
            if (va < vb) {
                return -1;
            }
            if (va > vb) {
                return 1;
            }
        }
        return 0;
    }

public:
    explicit Version(const std::string& version_str) {
        parse_and_validate(version_str, parts_);
    }

    explicit Version(const std::vector<int>& parts) : parts_(parts) {
        if (parts_.empty()) {
            throw std::invalid_argument("Version cannot be empty");
        }
        for (int p : parts_) {
            if (p < 0) {
                throw std::invalid_argument("Version component cannot be negative");
            }
        }
    }

    const std::vector<int>& parts() const {
        return parts_;
    }

    bool operator==(const Version& other) const {
        return compare_parts(parts_, other.parts_) == 0;
    }

    bool operator!=(const Version& other) const {
        return !(*this == other);
    }

    bool operator<(const Version& other) const {
        return compare_parts(parts_, other.parts_) < 0;
    }

    bool operator<=(const Version& other) const {
        return compare_parts(parts_, other.parts_) <= 0;
    }

    bool operator>(const Version& other) const {
        return compare_parts(parts_, other.parts_) > 0;
    }

    bool operator>=(const Version& other) const {
        return compare_parts(parts_, other.parts_) >= 0;
    }

    std::size_t hash() const {
        std::size_t seed = 0;
        std::size_t trim_len = parts_.size();
        while (trim_len > 1 && parts_[trim_len - 1] == 0) {
            --trim_len;
        }
        for (std::size_t i = 0; i < trim_len; ++i) {
            std::size_t h = std::hash<int>{}(parts_[i]);
            seed ^= h + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
        }
        return seed;
    }

    std::string str() const {
        std::ostringstream oss;
        for (std::size_t i = 0; i < parts_.size(); ++i) {
            if (i > 0) {
                oss << ".";
            }
            oss << parts_[i];
        }
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Version(\"" << str() << "\")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Version& v) {
        return os << v.str();
    }
};

namespace std {
template <>
struct hash<Version> {
    std::size_t operator()(const Version& v) const noexcept {
        return v.hash();
    }
};
}

static std::vector<Version> sorted(const std::vector<Version>& items) {
    std::vector<Version> copy = items;
    std::sort(copy.begin(), copy.end());
    return copy;
}

static void test_comparison_and_sorting() {
    const Version v1("1.2.10");
    const Version v2("1.2.9");
    const Version v3("1.2.10.0");

    assert(v1 > v2);
    assert(v2 < v1);
    assert(v1 == v3);
    assert(v1.hash() == v3.hash());
    assert(v1.str() == "1.2.10");
    assert(v1.repr() == "Version(\"1.2.10\")");

    const std::vector<Version> raw{
        Version("2.0.0"),
        Version("1.2.9"),
        Version("1.10.0"),
        Version("1.2.10"),
        Version("0.9.9")
    };

    const std::vector<Version> ordered = sorted(raw);
    assert(ordered.size() == 5);
    assert(ordered[0] == Version("0.9.9"));
    assert(ordered[1] == Version("1.2.9"));
    assert(ordered[2] == Version("1.2.10"));
    assert(ordered[3] == Version("1.10.0"));
    assert(ordered[4] == Version("2.0.0"));
    assert(raw[0] == Version("2.0.0"));
}

static void test_equality_and_hash() {
    const Version a("3.1.4");
    const Version b("3.1.4");
    const Version c("3.1.5");

    assert(a == b);
    assert(a <= b);
    assert(a >= b);
    assert(a != c);
    assert(a < c);
    assert(c > a);
    assert(std::hash<Version>{}(a) == std::hash<Version>{}(b));
}

static void test_validation() {
    bool empty_threw = false;
    try {
        Version bad("");
    } catch (const std::invalid_argument&) {
        empty_threw = true;
    }
    assert(empty_threw);

    bool non_digit_threw = false;
    try {
        Version bad("1.2.a");
    } catch (const std::invalid_argument&) {
        non_digit_threw = true;
    }
    assert(non_digit_threw);

    bool trailing_dot_threw = false;
    try {
        Version bad("1.2.");
    } catch (const std::invalid_argument&) {
        trailing_dot_threw = true;
    }
    assert(trailing_dot_threw);
}

int main() {
    test_comparison_and_sorting();
    test_equality_and_hash();
    test_validation();
    return 0;
}