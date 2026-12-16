#include <algorithm>
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
class Bag {
    using Map = std::map<std::string, std::size_t>;
    Map c_;
    static void check(const std::string& item) {
        if (item.empty()) throw std::invalid_argument("Empty item");}
public:
    class Iterator {
        using It = Map::const_iterator;
        It it_, end_;
        std::size_t rem_ = 0;
        void skip_empty() {
            while (it_ != end_ && rem_ == 0) {
                ++it_;
                if (it_ != end_) rem_ = it_->second;}}
    public:
        Iterator(It cur, It end) : it_(cur), end_(end) {
            if (it_ != end_) rem_ = it_->second;
            skip_empty();}
        const std::string& operator*() const { return it_->first; }
        Iterator& operator++() {
            if (it_ != end_ && --rem_ == 0) { ++it_; skip_empty(); }
            return *this;}
        bool operator==(const Iterator& o) const {
            return it_ == o.it_ && rem_ == o.rem_;}
        bool operator!=(const Iterator& o) const { return !(*this == o); }};
    Bag() = default;
    Bag(std::initializer_list<std::string> items) {
        for (const auto& x : items) { check(x); ++c_[x]; }}
    explicit Bag(const std::vector<std::string>& items) {
        for (const auto& x : items) { check(x); ++c_[x]; }}
    std::size_t operator[](const std::string& item) const {
        check(item);
        auto it = c_.find(item);
        return it == c_.end() ? 0 : it->second;}
    void set_count(const std::string& item, std::size_t cnt) {
        check(item);
        if (cnt == 0) c_.erase(item); else c_[item] = cnt;}
    std::size_t len() const {
        std::size_t sum = 0;
        for (const auto& kv : c_) sum += kv.second;
        return sum;}
    bool contains(const std::string& item) const {
        check(item);
        auto it = c_.find(item);
        return it != c_.end() && it->second > 0;}
    Iterator begin() const { return Iterator(c_.begin(), c_.end()); }
    Iterator end() const { return Iterator(c_.end(), c_.end()); }
    std::string str() const {
        std::ostringstream o;
        o << "{";
        bool first = true;
        for (const auto& kv : c_) {
            if (!first) o << ", ";
            o << "'" << kv.first << "': " << kv.second;
            first = false;}
        return o.str() + "}";}
    std::string repr() const { return "Bag(" + str() + ")"; }
    const Map& raw() const { return c_; }};
static Bag operator+(const Bag& a, const Bag& b) {
    Bag out(a);
    for (const auto& kv : b.raw()) out.set_count(kv.first, out[kv.first] + kv.second);
    return out;}
static bool operator==(const Bag& a, const Bag& b) { return a.raw() == b.raw(); }
static bool operator!=(const Bag& a, const Bag& b) { return !(a == b); }
static void test_bag_ops() {
    Bag b{"a", "b", "a"};
    assert(b["a"] == 2 && b["b"] == 1 && b["missing"] == 0);
    assert(!b.contains("missing") && b.contains("a") && b.len() == 3);
    b.set_count("a", 3);
    assert(b["a"] == 3 && b.len() == 4);
    b.set_count("a", 0);
    assert(b["a"] == 0 && !b.contains("a") && b.len() == 1);
    Bag items{"b", "a", "b"};
    std::vector<std::string> it_vec;
    for (const auto& e : items) it_vec.push_back(e);
    assert(it_vec == std::vector<std::string>({"a", "b", "b"}));
    assert(items.str() == "{'a': 1, 'b': 2}" && items.repr() == "Bag({'a': 1, 'b': 2})");}
static void test_merge_and_err() {
    const Bag b1{"x", "y"}, b2{"y", "z"}, m = b1 + b2;
    assert(m == Bag({"x", "y", "y", "z"}) && m != b1 && m.len() == 4);
    assert(b1 == Bag({"x", "y"}) && b2 == Bag({"y", "z"}));
    bool e1 = false, e2 = false;
    try { Bag bad{""}; } catch (const std::invalid_argument&) { e1 = true; }
    try { Bag x; x.set_count("", 2); } catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2);}
int main() {
    test_bag_ops();
    test_merge_and_err();
    return 0;}