#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Version {
    std::vector<int> parts_;
    std::string raw_;

    static std::vector<int> parse(const std::string& s) {
        if (s.empty() || s.front() == '.' || s.back() == '.') {
            throw std::invalid_argument("Invalid version string");
        }
        std::vector<int> out;
        std::stringstream ss(s);
        std::string tok;
        while (std::getline(ss, tok, '.')) {
            if (tok.empty()) throw std::invalid_argument("Empty part");
            for (char ch : tok) {
                if (!std::isdigit(static_cast<unsigned char>(ch))) {
                    throw std::invalid_argument("Non-digit part");
                }
            }
            out.push_back(std::stoi(tok));
        }
        return out;
    }

    static int cmp_parts(const std::vector<int>& a, const std::vector<int>& b) {
        std::size_t n = std::max(a.size(), b.size());
        for (std::size_t i = 0; i < n; ++i) {
            int va = (i < a.size()) ? a[i] : 0;
            int vb = (i < b.size()) ? b[i] : 0;
            if (va != vb) return (va < vb) ? -1 : 1;
        }
        return 0;
    }

public:
    explicit Version(const std::string& ver) : parts_(parse(ver)), raw_(ver) {}

    bool operator==(const Version& o) const {
        return cmp_parts(parts_, o.parts_) == 0;
    }

    bool operator<(const Version& o) const {
        return cmp_parts(parts_, o.parts_) < 0;
    }

    std::size_t hash() const {
        std::size_t h = 0;
        std::size_t active = parts_.size();
        while (active > 1 && parts_[active - 1] == 0) --active;
        for (std::size_t i = 0; i < active; ++i) {
            h ^= std::hash<int>{}(parts_[i]) + 0x9e3779b9 + (h << 6) + (h >> 2);
        }
        return h;
    }

    std::string str() const { return raw_; }
};

namespace std {
template <>
struct hash<Version> {
    std::size_t operator()(const Version& v) const noexcept { return v.hash(); }
};
}

static void test_version() {
    const Version v1("1.2.9"), v2("1.2.10"), v3("1.2.10.0");
    assert(v1 < v2 && !(v2 < v1) && v2 == v3);
    assert(v2.hash() == v3.hash());
    assert(std::hash<Version>{}(v2) == std::hash<Version>{}(v3));
    assert(v2.str() == "1.2.10");

    std::vector<Version> list{
        Version("2.0.0"), Version("1.2.10"), Version("1.2.9"), Version("1.10.0")
    };
    std::sort(list.begin(), list.end());
    assert(list[0].str() == "1.2.9" && list[1].str() == "1.2.10");
    assert(list[2].str() == "1.10.0" && list[3].str() == "2.0.0");

    bool bad = false;
    try { Version invalid("1.2.a"); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
}

int main() {
    test_version();
    return 0;
}