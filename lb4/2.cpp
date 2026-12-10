#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>

class Fraction {
private:
    long long num_;
    long long den_;

    void normalize() {
        if (den_ == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        if (den_ < 0) {
            num_ = -num_;
            den_ = -den_;
        }
        if (num_ == 0) {
            den_ = 1;
            return;
        }
        long long g = std::gcd(std::llabs(num_), std::llabs(den_));
        num_ /= g;
        den_ /= g;
    }

public:
    Fraction(long long numerator = 0, long long denominator = 1)
        : num_(numerator), den_(denominator) {
        normalize();
    }

    long long numerator() const {
        return num_;
    }

    long long denominator() const {
        return den_;
    }

    Fraction operator+(const Fraction& other) const {
        long long n = num_ * other.den_ + other.num_ * den_;
        long long d = den_ * other.den_;
        return Fraction(n, d);
    }

    Fraction operator-(const Fraction& other) const {
        long long n = num_ * other.den_ - other.num_ * den_;
        long long d = den_ * other.den_;
        return Fraction(n, d);
    }

    Fraction operator*(const Fraction& other) const {
        return Fraction(num_ * other.num_, den_ * other.den_);
    }

    Fraction operator/(const Fraction& other) const {
        if (other.num_ == 0) {
            throw std::domain_error("Division by zero fraction");
        }
        return Fraction(num_ * other.den_, den_ * other.num_);
    }

    bool operator==(const Fraction& other) const {
        return num_ == other.num_ && den_ == other.den_;
    }

    bool operator!=(const Fraction& other) const {
        return !(*this == other);
    }

    bool operator<(const Fraction& other) const {
        return num_ * other.den_ < other.num_ * den_;
    }

    bool operator<=(const Fraction& other) const {
        return *this < other || *this == other;
    }

    bool operator>(const Fraction& other) const {
        return other < *this;
    }

    bool operator>=(const Fraction& other) const {
        return other <= *this;
    }

    double to_float() const {
        return static_cast<double>(num_) / static_cast<double>(den_);
    }

    explicit operator double() const {
        return to_float();
    }

    std::string str() const {
        std::ostringstream oss;
        if (den_ == 1) {
            oss << num_;
        } else {
            oss << num_ << "/" << den_;
        }
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Fraction(" << num_ << ", " << den_ << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        return os << f.str();
    }
};

static void test_reduction_and_immutability() {
    const Fraction a(2, 4);
    assert(a.numerator() == 1);
    assert(a.denominator() == 2);

    const Fraction b(3, -9);
    assert(b == Fraction(-1, 3));

    const Fraction sum = a + b;
    assert(sum == Fraction(1, 6));
    assert(a == Fraction(1, 2));
    assert(b == Fraction(-1, 3));

    assert(a - b == Fraction(5, 6));
    assert(a * b == Fraction(-1, 6));
    assert(a / b == Fraction(-3, 2));
}

static void test_comparisons_and_float() {
    const Fraction f1(1, 3);
    const Fraction f2(1, 2);
    const Fraction f3(2, 6);

    assert(f1 < f2);
    assert(f1 <= f2);
    assert(f2 > f1);
    assert(f2 >= f1);
    assert(f1 == f3);
    assert(f1 <= f3);
    assert(f1 >= f3);
    assert(f1 != f2);

    assert(std::abs(f2.to_float() - 0.5) < 1e-9);
    assert(std::abs(static_cast<double>(f2) - 0.5) < 1e-9);
    assert(f1.str() == "1/3");
    assert(f1.repr() == "Fraction(1, 3)");
}

static void test_validation() {
    bool zero_den = false;
    try {
        Fraction bad(1, 0);
    } catch (const std::invalid_argument&) {
        zero_den = true;
    }
    assert(zero_den);

    bool div_zero = false;
    try {
        Fraction a(1, 2);
        Fraction zero(0, 1);
        auto res = a / zero;
        (void)res;
    } catch (const std::domain_error&) {
        div_zero = true;
    }
    assert(div_zero);
}

int main() {
    test_reduction_and_immutability();
    test_comparisons_and_float();
    test_validation();
    return 0;
}