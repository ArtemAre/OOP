#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>

class Fraction {
    long long n_, d_;

    void norm() {
        if (d_ == 0) throw std::invalid_argument("Zero den");
        if (d_ < 0) { n_ = -n_; d_ = -d_; }
        if (n_ == 0) { d_ = 1; return; }
        long long g = std::gcd(std::llabs(n_), std::llabs(d_));
        n_ /= g; d_ /= g;
    }

public:
    Fraction(long long n = 0, long long d = 1) : n_(n), d_(d) { norm(); }
    long long num() const { return n_; }
    long long den() const { return d_; }
    double to_float() const { return static_cast<double>(n_) / d_; }
    Fraction operator+(const Fraction& o) const {
        return Fraction(n_ * o.d_ + o.n_ * d_, d_ * o.d_);
    }
    Fraction operator-(const Fraction& o) const {
        return Fraction(n_ * o.d_ - o.n_ * d_, d_ * o.d_);
    }
    Fraction operator*(const Fraction& o) const {
        return Fraction(n_ * o.n_, d_ * o.d_);
    }
    Fraction operator/(const Fraction& o) const {
        if (o.n_ == 0) throw std::domain_error("Div by zero");
        return Fraction(n_ * o.d_, d_ * o.n_);
    }
    bool operator==(const Fraction& o) const { return n_ == o.n_ && d_ == o.d_; }
    bool operator<(const Fraction& o) const { return n_ * o.d_ < o.n_ * o.d_; }
};

static std::string to_str(const Fraction& f) {
    std::ostringstream oss;
    if (f.den() == 1) oss << f.num();
    else oss << f.num() << "/" << f.den();
    return oss.str();
}

static std::string to_repr(const Fraction& f) {
    return "Fraction(" + std::to_string(f.num()) + ", " +
           std::to_string(f.den()) + ")";
}

static void test_ops() {
    const Fraction a(2, 4), b(3, -9);
    assert(a.num() == 1 && a.den() == 2);
    assert(b == Fraction(-1, 3));
    assert(a + b == Fraction(1, 6));
    assert(a - b == Fraction(5, 6));
    assert(a * b == Fraction(-1, 6));
    assert(a / b == Fraction(-3, 2));
    assert(a == Fraction(1, 2) && b == Fraction(-1, 3));
}

static void test_cmp_and_err() {
    assert(Fraction(1, 3) < Fraction(1, 2));
    assert(std::abs(Fraction(1, 2).to_float() - 0.5) < 1e-9);
    assert(to_str(Fraction(4, 2)) == "2");
    assert(to_repr(Fraction(1, 3)) == "Fraction(1, 3)");
    bool bad = false;
    try { Fraction z(1, 0); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bool dz = false;
    try { auto r = Fraction(1, 2) / Fraction(0, 1); (void)r; }
    catch (const std::domain_error&) { dz = true; }
    assert(dz);
}

int main() {
    test_ops();
    test_cmp_and_err();
    std::cout << to_str(Fraction(3, 6)) << "\n";
    return 0;
}