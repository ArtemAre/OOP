#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class Vector {
private:
    double x_;
    double y_;

    static void validate_component(double value) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("Vector component must be finite");
        }
    }

public:
    Vector(double x = 0.0, double y = 0.0) : x_(x), y_(y) {
        validate_component(x_);
        validate_component(y_);
    }

    double x() const {
        return x_;
    }

    double y() const {
        return y_;
    }

    Vector operator+(const Vector& other) const {
        return Vector(x_ + other.x_, y_ + other.y_);
    }

    Vector operator-(const Vector& other) const {
        return Vector(x_ - other.x_, y_ - other.y_);
    }

    Vector operator-() const {
        return Vector(-x_, -y_);
    }

    Vector operator*(double scalar) const {
        validate_component(scalar);
        return Vector(x_ * scalar, y_ * scalar);
    }

    friend Vector operator*(double scalar, const Vector& v) {
        return v * scalar;
    }

    template <typename T>
    auto operator*(const T&) const -> void = delete;

    double abs() const {
        return std::hypot(x_, y_);
    }

    bool operator==(const Vector& other) const {
        return x_ == other.x_ && y_ == other.y_;
    }

    bool operator!=(const Vector& other) const {
        return !(*this == other);
    }

    double dot(const Vector& other) const {
        return x_ * other.x_ + y_ * other.y_;
    }

    std::string str() const {
        std::ostringstream oss;
        oss << "(" << x_ << ", " << y_ << ")";
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Vector(" << x_ << ", " << y_ << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Vector& v) {
        return os << v.str();
    }
};

static void test_operations_and_immutability() {
    const Vector a(3.0, 4.0);
    const Vector b(1.0, -2.0);

    const Vector sum = a + b;
    assert(sum == Vector(4.0, 2.0));
    assert(a == Vector(3.0, 4.0));
    assert(b == Vector(1.0, -2.0));

    const Vector diff = a - b;
    assert(diff == Vector(2.0, 6.0));

    const Vector neg = -a;
    assert(neg == Vector(-3.0, -4.0));
    assert(a == Vector(3.0, 4.0));

    assert(a * 2.0 == Vector(6.0, 8.0));
    assert(2.0 * a == Vector(6.0, 8.0));
    assert(std::abs(a.abs() - 5.0) < 1e-9);
    assert(std::abs(a.dot(b) - (-5.0)) < 1e-9);
}

static void test_formatting() {
    const Vector v(2.5, -1.5);
    assert(v.str() == "(2.5, -1.5)");
    assert(v.repr() == "Vector(2.5, -1.5)");
}

static void test_validation() {
    bool threw = false;
    try {
        Vector invalid(std::numeric_limits<double>::quiet_NaN(), 0.0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test_operations_and_immutability();
    test_formatting();
    test_validation();
    return 0;
}