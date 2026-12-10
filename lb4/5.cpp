#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

class Complex {
private:
    double real_;
    double imag_;

    static void validate_component(double value) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("Complex component must be finite");
        }
    }

public:
    Complex(double real = 0.0, double imag = 0.0) : real_(real), imag_(imag) {
        validate_component(real_);
        validate_component(imag_);
    }

    double real() const {
        return real_;
    }

    double imag() const {
        return imag_;
    }

    Complex operator+(const Complex& other) const {
        return Complex(real_ + other.real_, imag_ + other.imag_);
    }

    Complex operator+(double real_num) const {
        validate_component(real_num);
        return Complex(real_ + real_num, imag_);
    }

    friend Complex operator+(double real_num, const Complex& c) {
        return c + real_num;
    }

    Complex operator-(const Complex& other) const {
        return Complex(real_ - other.real_, imag_ - other.imag_);
    }

    Complex operator-(double real_num) const {
        validate_component(real_num);
        return Complex(real_ - real_num, imag_);
    }

    friend Complex operator-(double real_num, const Complex& c) {
        c.validate_component(real_num);
        return Complex(real_num - c.real_, -c.imag_);
    }

    Complex operator*(const Complex& other) const {
        double r = real_ * other.real_ - imag_ * other.imag_;
        double i = real_ * other.imag_ + imag_ * other.real_;
        return Complex(r, i);
    }

    Complex operator*(double real_num) const {
        validate_component(real_num);
        return Complex(real_ * real_num, imag_ * real_num);
    }

    friend Complex operator*(double real_num, const Complex& c) {
        return c * real_num;
    }

    double abs() const {
        return std::hypot(real_, imag_);
    }

    Complex conjugate() const {
        return Complex(real_, -imag_);
    }

    bool operator==(const Complex& other) const {
        return real_ == other.real_ && imag_ == other.imag_;
    }

    bool operator==(double real_num) const {
        validate_component(real_num);
        return real_ == real_num && imag_ == 0.0;
    }

    friend bool operator==(double real_num, const Complex& c) {
        return c == real_num;
    }

    bool operator!=(const Complex& other) const {
        return !(*this == other);
    }

    bool operator!=(double real_num) const {
        return !(*this == real_num);
    }

    friend bool operator!=(double real_num, const Complex& c) {
        return !(c == real_num);
    }

    std::string str() const {
        std::ostringstream oss;
        if (imag_ >= 0.0) {
            oss << real_ << " + " << imag_ << "i";
        } else {
            oss << real_ << " - " << (-imag_) << "i";
        }
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Complex(" << real_ << ", " << imag_ << ")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Complex& c) {
        return os << c.str();
    }
};

static void test_complex_and_real_operations() {
    const Complex a(3.0, 4.0);
    const Complex b(1.0, -2.0);

    const Complex sum = a + b;
    assert(sum == Complex(4.0, 2.0));
    assert(a == Complex(3.0, 4.0));
    assert(b == Complex(1.0, -2.0));

    assert(a + 2.0 == Complex(5.0, 4.0));
    assert(2.0 + a == Complex(5.0, 4.0));
    assert(a - 2.0 == Complex(1.0, 4.0));
    assert(2.0 - a == Complex(-1.0, -4.0));
    assert(a * 2.0 == Complex(6.0, 8.0));
    assert(2.0 * a == Complex(6.0, 8.0));
    assert(a * b == Complex(11.0, -2.0));
    assert(Complex(5.0, 0.0) == 5.0);
    assert(5.0 == Complex(5.0, 0.0));
}

static void test_abs_conjugate_and_formatting() {
    const Complex c(3.0, -4.0);
    assert(std::abs(c.abs() - 5.0) < 1e-9);
    assert(c.conjugate() == Complex(3.0, 4.0));
    assert(c == Complex(3.0, -4.0));
    assert(c.str() == "3 - 4i");
    assert(Complex(3.0, 4.0).str() == "3 + 4i");
    assert(c.repr() == "Complex(3, -4)");
}

static void test_validation() {
    bool threw = false;
    try {
        Complex bad(std::numeric_limits<double>::infinity(), 1.0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test_complex_and_real_operations();
    test_abs_conjugate_and_formatting();
    test_validation();
    return 0;
}