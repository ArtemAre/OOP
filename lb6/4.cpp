#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class PaymentMethod {
public:
    virtual ~PaymentMethod() = default;

    virtual std::pair<double, double> pay(double amount) const = 0;

    static std::string doc() {
        return "Abstract base class for payment methods returning {charged, fee}.";
    }
};

class Card : public PaymentMethod {
private:
    static constexpr double kRate = 0.015;

public:
    std::pair<double, double> pay(double amount) const override {
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Payment amount must be positive and finite");
        }
        const double fee = amount * kRate;
        return {amount + fee, fee};
    }

    static std::string doc() {
        return "Card payment method with a 1.5% fee.";
    }
};

class PayPal : public PaymentMethod {
private:
    static constexpr double kRate = 0.03;
    static constexpr double kFixedFee = 5.0;

public:
    std::pair<double, double> pay(double amount) const override {
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Payment amount must be positive and finite");
        }
        const double fee = amount * kRate + kFixedFee;
        return {amount + fee, fee};
    }

    static std::string doc() {
        return "PayPal payment method with a 3% fee plus 5 UAH.";
    }
};

class Crypto : public PaymentMethod {
private:
    static constexpr double kRate = 0.005;

public:
    std::pair<double, double> pay(double amount) const override {
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Payment amount must be positive and finite");
        }
        const double fee = amount * kRate;
        return {amount + fee, fee};
    }

    static std::string doc() {
        return "Crypto payment method with a 0.5% fee.";
    }
};

static std::string cheapest_doc() {
    return "Selects the PaymentMethod with the lowest total charged amount for a given sum.";
}

static const PaymentMethod* cheapest(
    const std::vector<const PaymentMethod*>& methods,
    double amount
) {
    const PaymentMethod* best = nullptr;
    double best_charged = 0.0;

    for (const PaymentMethod* method : methods) {
        if (method == nullptr) {
            continue;
        }
        const auto [charged, fee] = method->pay(amount);
        (void)fee;
        if (best == nullptr || charged < best_charged) {
            best = method;
            best_charged = charged;
        }
    }

    return best;
}

static void test_fees_and_charges() {
    const Card card;
    const PayPal paypal;
    const Crypto crypto;

    const auto [c_charged, c_fee] = card.pay(1000.0);
    assert(std::abs(c_fee - 15.0) < 1e-9);
    assert(std::abs(c_charged - 1015.0) < 1e-9);

    const auto [p_charged, p_fee] = paypal.pay(1000.0);
    assert(std::abs(p_fee - 35.0) < 1e-9);
    assert(std::abs(p_charged - 1035.0) < 1e-9);

    const auto [cr_charged, cr_fee] = crypto.pay(1000.0);
    assert(std::abs(cr_fee - 5.0) < 1e-9);
    assert(std::abs(cr_charged - 1005.0) < 1e-9);
}

static void test_cheapest_selection() {
    const Card card;
    const PayPal paypal;
    const Crypto crypto;

    const std::vector<const PaymentMethod*> methods{&paypal, &card, &crypto};

    assert(cheapest(methods, 1000.0) == &crypto);
    assert(cheapest(methods, 100.0) == &crypto);
    assert(cheapest({}, 100.0) == nullptr);
}

static void test_validation_and_docstrings() {
    bool bad_amount_threw = false;
    try {
        const Card card;
        (void)card.pay(0.0);
    } catch (const std::invalid_argument&) {
        bad_amount_threw = true;
    }
    assert(bad_amount_threw);

    assert(!PaymentMethod::doc().empty());
    assert(!Card::doc().empty());
    assert(!PayPal::doc().empty());
    assert(!Crypto::doc().empty());
    assert(!cheapest_doc().empty());
}

int main() {
    test_fees_and_charges();
    test_cheapest_selection();
    test_validation_and_docstrings();

    std::vector<std::unique_ptr<PaymentMethod>> owned;
    owned.push_back(std::make_unique<Card>());
    owned.push_back(std::make_unique<PayPal>());
    owned.push_back(std::make_unique<Crypto>());

    std::vector<const PaymentMethod*> views;
    views.reserve(owned.size());
    for (const auto& item : owned) {
        views.push_back(item.get());
    }

    const double sum = 500.0;
    for (const PaymentMethod* method : views) {
        const auto [charged, fee] = method->pay(sum);
        std::cout << "charged=" << charged << ", fee=" << fee << "\n";
    }

    if (const PaymentMethod* best = cheapest(views, sum)) {
        const auto [best_charged, best_fee] = best->pay(sum);
        std::cout << "cheapest_charged=" << best_charged << ", fee=" << best_fee << "\n";
    }

    return 0;
}