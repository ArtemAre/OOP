#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

class Vector {
    double x_, y_;

    static void check_num(double val) {
        if (!std::isfinite(val)) {
            throw std::invalid_argument("Non-finite value");
        }
    }

public:
    Vector(double x = 0.0, double y = 0.0) : x_(x), y_(y) {
        check_num(x_);
        check_num(y_);
    }

    double x() const { return x_; }
    double y() const { return y_; }
    double abs() const { return std::hypot(x_, y_); }
    double dot(const Vector& o) const { return x_ * o.x_ + y_ * o.y_; }

    Vector operator+(const Vector& o) const { return Vector(x_ + o.x_, y_ + o.y_); }
    Vector operator-(const Vector& o) const { return Vector(x_ - o.x_, y_ - o.y_); }
    Vector operator-() const { return Vector(-x_, -y_); }
    Vector operator*(double s) const {
        check_num(s);
        return Vector(x_ * s, y_ * s);
    }

    bool operator==(const Vector& o) const { return x_ == o.x_ && y_ == o.y_; }
};

static Vector operator*(double s, const Vector& v) { return v * s; }

static std::string to_str(const Vector& v) {
    std::ostringstream oss;
    oss << "(" << v.x() << ", " << v.y() << ")";
    return oss.str();
}

static std::string to_repr(const Vector& v) {
    return "Vector" + to_str(v);
}

static std::ostream& operator<<(std::ostream& os, const Vector& v) {
    return os << to_str(v);
}

static void test_ops() {
    const Vector a(3.0, 4.0);
    const Vector b(1.0, -2.0);
    assert(a + b == Vector(4.0, 2.0));
    assert(a - b == Vector(2.0, 6.0));
    assert(-a == Vector(-3.0, -4.0));
    assert(a * 2.0 == Vector(6.0, 8.0));
    assert(2.0 * a == Vector(6.0, 8.0));
    assert(std::abs(a.abs() - 5.0) < 1e-9);
    assert(std::abs(a.dot(b) - (-5.0)) < 1e-9);
    assert(a == Vector(3.0, 4.0));
    assert(b == Vector(1.0, -2.0));
}

static void test_fmt_and_err() {
    const Vector v(2.5, -1.5);
    assert(to_str(v) == "(2.5, -1.5)");
    assert(to_repr(v) == "Vector(2.5, -1.5)");
    bool threw = false;
    try {
        Vector bad(std::numeric_limits<double>::quiet_NaN(), 0.0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test_ops();
    test_fmt_and_err();
    std::cout << Vector(3.0, 4.0) << "\n";
    return 0;
}