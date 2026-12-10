#include <cassert>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Polynomial {
private:
    std::vector<double> coeffs_;

    static void validate_coeff(double value) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("Coefficient must be finite");
        }
    }

    void trim() {
        while (coeffs_.size() > 1 && coeffs_.back() == 0.0) {
            coeffs_.pop_back();
        }
        if (coeffs_.empty()) {
            coeffs_.push_back(0.0);
        }
    }

public:
    Polynomial() : coeffs_{0.0} {}

    Polynomial(std::initializer_list<double> init) : coeffs_(init) {
        for (double c : coeffs_) {
            validate_coeff(c);
        }
        trim();
    }

    explicit Polynomial(const std::vector<double>& coeffs) : coeffs_(coeffs) {
        for (double c : coeffs_) {
            validate_coeff(c);
        }
        trim();
    }

    const std::vector<double>& coefficients() const {
        return coeffs_;
    }

    std::size_t degree() const {
        return coeffs_.size() - 1;
    }

    double operator()(double x) const {
        validate_coeff(x);
        double result = 0.0;
        for (std::size_t i = coeffs_.size(); i > 0; --i) {
            result = result * x + coeffs_[i - 1];
        }
        return result;
    }

    Polynomial operator+(const Polynomial& other) const {
        std::size_t n = std::max(coeffs_.size(), other.coeffs_.size());
        std::vector<double> res(n, 0.0);
        for (std::size_t i = 0; i < n; ++i) {
            double a = (i < coeffs_.size()) ? coeffs_[i] : 0.0;
            double b = (i < other.coeffs_.size()) ? other.coeffs_[i] : 0.0;
            res[i] = a + b;
        }
        return Polynomial(res);
    }

    Polynomial operator*(const Polynomial& other) const {
        std::vector<double> res(coeffs_.size() + other.coeffs_.size() - 1, 0.0);
        for (std::size_t i = 0; i < coeffs_.size(); ++i) {
            for (std::size_t j = 0; j < other.coeffs_.size(); ++j) {
                res[i + j] += coeffs_[i] * other.coeffs_[j];
            }
        }
        return Polynomial(res);
    }

    bool operator==(const Polynomial& other) const {
        return coeffs_ == other.coeffs_;
    }

    bool operator!=(const Polynomial& other) const {
        return !(*this == other);
    }

    std::string str() const {
        std::ostringstream oss;
        bool first = true;

        for (std::size_t i = 0; i < coeffs_.size(); ++i) {
            double c = coeffs_[i];
            if (c == 0.0) {
                continue;
            }

            double abs_c = (c < 0.0) ? -c : c;
            if (first) {
                if (c < 0.0) {
                    oss << "-";
                }
            } else {
                oss << (c < 0.0 ? " - " : " + ");
            }

            if (i == 0 || abs_c != 1.0) {
                oss << abs_c;
            }

            if (i == 1) {
                oss << "x";
            } else if (i > 1) {
                oss << "x^" << i;
            }

            first = false;
        }

        if (first) {
            return "0";
        }
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Polynomial([";
        for (std::size_t i = 0; i < coeffs_.size(); ++i) {
            if (i > 0) {
                oss << ", ";
            }
            oss << coeffs_[i];
        }
        oss << "])";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Polynomial& p) {
        return os << p.str();
    }
};

static void test_operations_and_immutability() {
    const Polynomial p1{1.0, 0.0, 2.0};
    const Polynomial p2{3.0, 4.0};

    assert(p1.str() == "1 + 2x^2");
    assert(p1.degree() == 2);
    assert(p1.repr() == "Polynomial([1, 0, 2])");

    const Polynomial sum = p1 + p2;
    assert(sum == Polynomial({4.0, 4.0, 2.0}));
    assert(sum.str() == "4 + 4x + 2x^2");
    assert(p1 == Polynomial({1.0, 0.0, 2.0}));
    assert(p2 == Polynomial({3.0, 4.0}));

    const Polynomial prod = p1 * p2;
    assert(prod == Polynomial({3.0, 4.0, 6.0, 8.0}));
    assert(prod.degree() == 3);
    assert(prod.str() == "3 + 4x + 6x^2 + 8x^3");
}

static void test_evaluation_and_zero() {
    const Polynomial p{2.0, -3.0, 1.0};
    assert(std::abs(p(0.0) - 2.0) < 1e-9);
    assert(std::abs(p(3.0) - 2.0) < 1e-9);
    assert(std::abs(p(2.0) - 0.0) < 1e-9);

    const Polynomial zero{0.0, 0.0};
    assert(zero.degree() == 0);
    assert(zero.str() == "0");
    assert(std::abs(zero(10.0) - 0.0) < 1e-9);
}

static void test_validation() {
    bool threw = false;
    try {
        Polynomial bad{1.0, std::numeric_limits<double>::quiet_NaN()};
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    test_operations_and_immutability();
    test_evaluation_and_zero();
    test_validation();
    return 0;
}