#include <cassert>
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

class Complex {
    double r_, i_;

public:
    static void check(double v) {
        if (!std::isfinite(v)) throw std::invalid_argument("Non-finite");
    }
    Complex(double r = 0.0, double i = 0.0) : r_(r), i_(i) {
        check(r_); check(i_);
    }
    double real() const { return r_; }
    double imag() const { return i_; }
    double abs() const { return std::hypot(r_, i_); }
    Complex conjugate() const { return Complex(r_, -i_); }
    std::string str() const {
        std::ostringstream o;
        o << r_ << (i_ >= 0.0 ? " + " : " - ") << (i_ >= 0.0 ? i_ : -i_) << "i";
        return o.str();
    }
    std::string repr() const {
        return "Complex(" + std::to_string(r_) + ", " + std::to_string(i_) + ")";
    }
};

static Complex operator+(const Complex& a, const Complex& b) {
    return Complex(a.real() + b.real(), a.imag() + b.imag());
}
static Complex operator+(const Complex& c, double s) {
    Complex::check(s); return Complex(c.real() + s, c.imag());
}
static Complex operator+(double s, const Complex& c) { return c + s; }
static Complex operator-(const Complex& a, const Complex& b) {
    return Complex(a.real() - b.real(), a.imag() - b.imag());
}
static Complex operator-(const Complex& c, double s) {
    Complex::check(s); return Complex(c.real() - s, c.imag());
}
static Complex operator-(double s, const Complex& c) {
    Complex::check(s); return Complex(s - c.real(), -c.imag());
}
static Complex operator*(const Complex& a, const Complex& b) {
    return Complex(a.real() * b.real() - a.imag() * b.imag(),
                   a.real() * b.imag() + a.imag() * b.real());
}
static Complex operator*(const Complex& c, double s) {
    Complex::check(s); return Complex(c.real() * s, c.imag() * s);
}
static Complex operator*(double s, const Complex& c) { return c * s; }
static bool operator==(const Complex& a, const Complex& b) {
    return a.real() == b.real() && a.imag() == b.imag();
}
static bool operator==(const Complex& c, double s) {
    Complex::check(s); return c.real() == s && c.imag() == 0.0;
}
static bool operator==(double s, const Complex& c) { return c == s; }
static bool operator!=(const Complex& a, const Complex& b) { return !(a == b); }
static bool operator!=(const Complex& c, double s) { return !(c == s); }
static bool operator!=(double s, const Complex& c) { return !(c == s); }

static void test_ops() {
    const Complex a(3.0, 4.0), b(1.0, -2.0);
    assert(a + b == Complex(4.0, 2.0) && a == Complex(3.0, 4.0));
    assert(b == Complex(1.0, -2.0) && a != b && b != 1.0);
    assert(a + 2.0 == Complex(5.0, 4.0) && 2.0 + a == Complex(5.0, 4.0));
    assert(a - 2.0 == Complex(1.0, 4.0) && 2.0 - a == Complex(-1.0, -4.0));
    assert(a * 2.0 == Complex(6.0, 8.0) && 2.0 * a == Complex(6.0, 8.0));
    assert(a * b == Complex(11.0, -2.0));
    assert(Complex(5.0, 0.0) == 5.0 && 5.0 == Complex(5.0, 0.0));
}

static void test_props_and_err() {
    const Complex c(3.0, -4.0);
    assert(std::abs(c.abs() - 5.0) < 1e-9 && c.conjugate() == Complex(3.0, 4.0));
    assert(c.str() == "3 - 4i" && Complex(3.0, 4.0).str() == "3 + 4i");
    assert(c.repr() == "Complex(3.000000, -4.000000)");
    bool threw = false;
    try { Complex bad(std::numeric_limits<double>::infinity(), 1.0); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
}

int main() {
    test_ops();
    test_props_and_err();
    return 0;
}