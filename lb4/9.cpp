#include <algorithm>
#include <cassert>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Money {
private:
    long long cents_;
    std::string currency_;

    static std::string normalize_currency(const std::string& raw) {
        if (raw.empty()) {
            throw std::invalid_argument("Currency cannot be empty");
        }
        std::string res;
        res.reserve(raw.size());
        for (unsigned char ch : raw) {
            if (std::isspace(ch)) {
                throw std::invalid_argument("Currency cannot contain whitespace");
            }
            res.push_back(static_cast<char>(std::toupper(ch)));
        }
        return res;
    }

    static void validate_same_currency(const Money& a, const Money& b) {
        if (a.currency_ != b.currency_) {
            throw std::invalid_argument("Currency mismatch");
        }
    }

    static void validate_factor(double factor) {
        if (!std::isfinite(factor)) {
            throw std::invalid_argument("Multiplier must be finite");
        }
    }

public:
    Money(long long cents = 0, const std::string& currency = "UAH")
        : cents_(cents), currency_(normalize_currency(currency)) {}

    long long cents() const {
        return cents_;
    }

    const std::string& currency() const {
        return currency_;
    }

    explicit operator bool() const {
        return cents_ != 0;
    }

    Money operator+(const Money& other) const {
        validate_same_currency(*this, other);
        return Money(cents_ + other.cents_, currency_);
    }

    friend Money operator+(long long zero_val, const Money& m) {
        if (zero_val != 0) {
            throw std::invalid_argument("Can only add integer 0 to Money");
        }
        return Money(m.cents_, m.currency_);
    }

    Money operator-(const Money& other) const {
        validate_same_currency(*this, other);
        return Money(cents_ - other.cents_, currency_);
    }

    Money operator*(double factor) const {
        validate_factor(factor);
        long long scaled = static_cast<long long>(std::llround(static_cast<double>(cents_) * factor));
        return Money(scaled, currency_);
    }

    friend Money operator*(double factor, const Money& m) {
        return m * factor;
    }

    bool operator==(const Money& other) const {
        return currency_ == other.currency_ && cents_ == other.cents_;
    }

    bool operator!=(const Money& other) const {
        return !(*this == other);
    }

    bool operator<(const Money& other) const {
        validate_same_currency(*this, other);
        return cents_ < other.cents_;
    }

    bool operator<=(const Money& other) const {
        validate_same_currency(*this, other);
        return cents_ <= other.cents_;
    }

    bool operator>(const Money& other) const {
        validate_same_currency(*this, other);
        return cents_ > other.cents_;
    }

    bool operator>=(const Money& other) const {
        validate_same_currency(*this, other);
        return cents_ >= other.cents_;
    }

    std::string str() const {
        bool neg = cents_ < 0;
        long long abs_cents = neg ? -cents_ : cents_;
        long long whole = abs_cents / 100;
        long long rem = abs_cents % 100;

        std::ostringstream oss;
        if (neg) {
            oss << "-";
        }
        oss << whole << ".";
        if (rem < 10) {
            oss << "0";
        }
        oss << rem << " " << currency_;
        return oss.str();
    }

    std::string repr() const {
        std::ostringstream oss;
        oss << "Money(" << cents_ << ", \"" << currency_ << "\")";
        return oss.str();
    }

    friend std::ostream& operator<<(std::ostream& os, const Money& m) {
        return os << m.str();
    }
};

template <typename T>
Money sum(const std::vector<T>& items) {
    Money acc(0, "UAH");
    bool has_currency = false;
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (!has_currency) {
            acc = 0 + items[i];
            has_currency = true;
        } else {
            acc = acc + items[i];
        }
    }
    return acc;
}

static void test_operations_sum_and_immutability() {
    const Money a(1550, "uah");
    const Money b(450, "UAH");

    assert(a.str() == "15.50 UAH");
    assert(a.repr() == "Money(1550, \"UAH\")");
    assert(static_cast<bool>(a));
    assert(!static_cast<bool>(Money(0, "UAH")));

    const Money total = a + b;
    assert(total == Money(2000, "UAH"));
    assert(a == Money(1550, "UAH"));
    assert(b == Money(450, "UAH"));

    const Money diff = a - b;
    assert(diff == Money(1100, "UAH"));

    assert(a * 2.0 == Money(3100, "UAH"));
    assert(0.5 * b == Money(225, "UAH"));

    const std::vector<Money> list_of_money{Money(100, "USD"), Money(250, "USD"), Money(150, "USD")};
    assert(sum(list_of_money) == Money(500, "USD"));
}

static void test_comparisons() {
    const Money small(100, "EUR");
    const Money large(500, "EUR");
    const Money same(100, "eur");

    assert(small < large);
    assert(small <= large);
    assert(large > small);
    assert(large >= small);
    assert(small == same);
    assert(small != large);
}

static void test_validation_and_currency_errors() {
    bool diff_currency_threw = false;
    try {
        Money uah(100, "UAH");
        Money usd(100, "USD");
        auto res = uah + usd;
        (void)res;
    } catch (const std::invalid_argument&) {
        diff_currency_threw = true;
    }
    assert(diff_currency_threw);

    bool empty_currency_threw = false;
    try {
        Money bad(100, "");
    } catch (const std::invalid_argument&) {
        empty_currency_threw = true;
    }
    assert(empty_currency_threw);

    bool bad_zero_add_threw = false;
    try {
        Money m(100, "UAH");
        auto res = 1 + m;
        (void)res;
    } catch (const std::invalid_argument&) {
        bad_zero_add_threw = true;
    }
    assert(bad_zero_add_threw);
}

int main() {
    test_operations_sum_and_immutability();
    test_comparisons();
    test_validation_and_currency_errors();
    return 0;
}