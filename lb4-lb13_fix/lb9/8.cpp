#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
class BaseError : public std::logic_error {
public:
    explicit BaseError(const std::string& m) : std::logic_error(m) {}
    static std::string doc() { return "Common interval error base."; }
};
class InvariantError : public BaseError {
    int lo_, hi_;
public:
    InvariantError(int lo, int hi, const std::string& m)
        : BaseError(m), lo_(lo), hi_(hi) {}
    int lo() const { return lo_; }
    int hi() const { return hi_; }
    static std::string doc() { return "Invariant breach error."; }
};
class Interval {
    int lo_, hi_;
    static void check(int a, int b) {
        if (a > b) throw InvariantError(a, b, "lo > hi");
    }
public:
    Interval(int lo, int hi) : lo_(lo), hi_(hi) { check(lo_, hi_); }
    int lo() const { return lo_; }
    int hi() const { return hi_; }
    void shift(int d) {
        check(lo_ + d, hi_ + d);
        lo_ += d; hi_ += d;
    }
    void widen(int k) {
        check(lo_ - k, hi_ + k);
        lo_ -= k; hi_ += k;
    }
    void set_lo(int x) {
        check(x, hi_);
        lo_ = x;
    }
    static std::string doc() { return "Interval with lo <= hi."; }
};
static std::string interval_doc() { return "Interval contract module."; }
static void test_docs_and_valid_ops() {
    assert(!BaseError::doc().empty() && !InvariantError::doc().empty());
    assert(!Interval::doc().empty() && !interval_doc().empty());
    Interval iv(2, 6);
    iv.shift(3); assert(iv.lo() == 5 && iv.hi() == 9);
    iv.widen(2); assert(iv.lo() == 3 && iv.hi() == 11);
    iv.set_lo(7); assert(iv.lo() == 7 && iv.hi() == 11);
}
static void test_invariant_throws_without_mutation() {
    Interval iv(1, 5);
    bool t1 = false, t2 = false, t3 = false;
    try { iv.widen(-3); } catch (const InvariantError&) { t1 = true; }
    assert(t1 && iv.lo() == 1 && iv.hi() == 5);
    try { iv.set_lo(8); } catch (const InvariantError& e) {
        t2 = (e.lo() == 8 && e.hi() == 5);
    }
    assert(t2 && iv.lo() == 1 && iv.hi() == 5);
    try { Interval bad(10, 4); } catch (const BaseError&) { t3 = true; }
    assert(t3);
}
static void test_shift_edge() {
    Interval iv(-4, 4);
    iv.shift(-2);
    assert(iv.lo() == -6 && iv.hi() == 2);
}
int main() {
    test_docs_and_valid_ops();
    test_invariant_throws_without_mutation();
    test_shift_edge();
    Interval cur(0, 10);
    cur.shift(5); cur.widen(-2);
    std::cout << "[" << cur.lo() << ", " << cur.hi() << "]\n";
    return 0;
}