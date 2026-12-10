#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Bag {
private:
    std::map<std::string, std::size_t> counts_;

    static void validate_item(const std::string& item) {
        if (item.empty()) {
            throw std::invalid_argument("Item cannot be empty");
        }
    }

public:
    class Iterator {
    private:
        using MapIter = std::map<std::string, std::size_t>::const_iterator;
        MapIter it_;
        MapIter end_;
        std::size_t remaining_ = 0;

        void advance_to_valid() {
            while (it_ != end_ && remaining_ == 0) {
                ++it_;
                if (it_ != end_) {
                    remaining_ = it_->second;
                }
            }
        }

    public:
        Iterator(MapIter current, MapIter end) : it_(current), end_(end) {
            if (it_ != end_) {
                remaining_ = it_->second;
            }
            advance_to_valid();
        }

        const std::string& operator*() const {
            return it_->first;
        }

        Iterator& operator++() {
            if (it_ != end_) {
                --remaining_;
                if (remaining_ == 0) {
                    ++it_;
                    if (it_ != end_) {
                        remaining_ = it_->second;
                    }
                    advance_to_valid();
                }
            }
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return it_ == other.it_ && remaining_ == other.remaining_;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }
    };

    Bag() = default;

    Bag(std::initializer_list<std::string> items) {
        for (const auto& item : items) {
            validate_item(item);
            counts_[item] += 1;
        }
    }

    explicit Bag(const std::vector<std::string>& items) {
        for (const auto& item : items) {
            validate_item(item);
            counts_[item] += 1;
        }
    }

    std::size_t operator[](const std::string& item) const {
        validate_item(item);
        auto it = counts_.find(item);
        if (it == counts_.end()) {
            return 0;
        }
        return it->second;
    }

    void set_count(const std::string& item, std::size_t count) {
        validate_item(item);
        if (count == 0) {
            counts_.erase(item);
        } else {
            counts_[item] = count;
        }
    }

    std::size_t len() const {
        std::size_t total = 0;
        for (const auto& kv : counts_) {
            total += kv.second;
        }
        return total;
    }

    bool contains(const std::string& item) const {
        validate_item(item);
        auto it = counts_.find(item);
        return it != counts_.end() && it->second > 0;
    }

    Bag operator+(const Bag& other) const {
        Bag merged(*this);
        for (const auto& kv : other.counts_) {
            merged.counts_[kv.first] += kv.second;
        }
        return merged;
    }

    bool operator==(const Bag& other) const {
        return counts_ == other.counts_;
    }

    bool operator!=(const Bag& other) const {
        return !(*this == other);
    }

    Iterator begin() const {
        return Iterator(counts_.begin(), counts_.end());
    }

    Iterator end() const {
        return Iterator(counts_.end(), counts_.end());
    }

    std::string str() const {
        std::ostringstream oss;
        oss << "{";
        bool first = true;
        for (const auto& kv : counts_) {
            if (!first) {
                oss << ", ";
            }
            oss << "'" << kv.first << "': " << kv.second;
            first = false;
        }
        oss << "}";
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Bag(" << str() << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Bag& b) {
        return os << b.str();
    }
};

static void test_indexing_len_and_iteration() {
    Bag b{"a", "b", "a"};
    assert(b["a"] == 2);
    assert(b["b"] == 1);
    assert(b["missing"] == 0);
    assert(!b.contains("missing"));
    assert(b.contains("a"));
    assert(b.len() == 3);

    b.set_count("a", 3);
    assert(b["a"] == 3);
    assert(b.len() == 4);

    b.set_count("a", 0);
    assert(b["a"] == 0);
    assert(!b.contains("a"));
    assert(b.len() == 1);

    Bag items{"b", "a", "b"};
    std::vector<std::string> iterated;
    for (const auto& elem : items) {
        iterated.push_back(elem);
    }
    assert(iterated == std::vector<std::string>({"a", "b", "b"}));
    assert(items.str() == "{'a': 1, 'b': 2}");
    assert(items.repr() == "Bag({'a': 1, 'b': 2})");
}

static void test_merge_equality_and_immutability() {
    const Bag b1{"x", "y"};
    const Bag b2{"y", "z"};

    const Bag merged = b1 + b2;
    assert(merged == Bag({"x", "y", "y", "z"}));
    assert(merged != b1);
    assert(b1 == Bag({"x", "y"}));
    assert(b2 == Bag({"y", "z"}));
    assert(merged.len() == 4);
}

static void test_validation() {
    bool threw = false;
    try {
        Bag bad{""};
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    bool set_threw = false;
    try {
        Bag b;
        b.set_count("", 2);
    } catch (const std::invalid_argument&) {
        set_threw = true;
    }
    assert(set_threw);
}

int main() {
    test_indexing_len_and_iteration();
    test_merge_equality_and_immutability();
    test_validation();
    return 0;
}