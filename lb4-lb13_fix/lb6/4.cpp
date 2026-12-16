#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;

static pair<double, double> calc_charge(double amt, double rate, double fix) {
    if (!isfinite(amt) || amt <= 0.0) {
        throw invalid_argument("Amount must be positive and finite");
    }
    const double fee = amt * rate + fix;
    return {amt + fee, fee};
}
class PaymentMethod {
public:
    virtual ~PaymentMethod() = default;
    virtual pair<double, double> pay(double amount) const = 0;
    static string doc() { return "Base payment method returning {charged, fee}."; }
};
class Card : public PaymentMethod {
    static constexpr double kRate = 0.015;
public:
    pair<double, double> pay(double amount) const override {
        return calc_charge(amount, kRate, 0.0);
    }
    static string doc() { return "Card payment method with 1.5% fee."; }
};
class PayPal : public PaymentMethod {
    static constexpr double kRate = 0.03, kFix = 5.0;
public:
    pair<double, double> pay(double amount) const override {
        return calc_charge(amount, kRate, kFix);
    }
    static string doc() { return "PayPal payment method with 3% + 5 UAH."; }
};
class Crypto : public PaymentMethod {
    static constexpr double kRate = 0.005;
public:
    pair<double, double> pay(double amount) const override {
        return calc_charge(amount, kRate, 0.0);
    }
    static string doc() { return "Crypto payment method with 0.5% fee."; }
};
static string cheapest_doc() { return "Lowest total charged payment method."; }
static const PaymentMethod* cheapest(
    const vector<const PaymentMethod*>& methods, double amount) {
    const PaymentMethod* best = nullptr;
    double best_ch = 0.0;
    for (const PaymentMethod* m : methods) {
        if (!m) continue;
        const auto [ch, fee] = m->pay(amount);
        (void)fee;
        if (!best || ch < best_ch) { best = m; best_ch = ch; }
    }
    return best;
}
static void test_payments() {
    const Card card; const PayPal pp; const Crypto cr;
    const auto [cc, cf] = card.pay(1000.0);
    const auto [pc, pf] = pp.pay(1000.0);
    const auto [rc, rf] = cr.pay(1000.0);
    assert(abs(cf - 15.0) < 1e-9 && abs(cc - 1015.0) < 1e-9);
    assert(abs(pf - 35.0) < 1e-9 && abs(pc - 1035.0) < 1e-9);
    assert(abs(rf - 5.0) < 1e-9 && abs(rc - 1005.0) < 1e-9);
    const vector<const PaymentMethod*> ms{&pp, &card, &cr};
    assert(cheapest(ms, 1000.0) == &cr && cheapest(ms, 100.0) == &cr);
    assert(cheapest({}, 100.0) == nullptr);
}
static void test_pay_err_and_docs() {
    bool err = false;
    try { const Card c; (void)c.pay(0.0); } catch (...) { err = true; }
    assert(err && !PaymentMethod::doc().empty() && !Card::doc().empty());
    assert(!PayPal::doc().empty() && !Crypto::doc().empty() && !cheapest_doc().empty());
}
int main() {
    test_payments(); test_pay_err_and_docs();
    vector<unique_ptr<PaymentMethod>> owned;
    owned.push_back(make_unique<Card>());
    owned.push_back(make_unique<PayPal>());
    owned.push_back(make_unique<Crypto>());
    vector<const PaymentMethod*> views;
    for (const auto& it : owned) views.push_back(it.get());
    const double sum = 500.0;
    for (const PaymentMethod* m : views) {
        const auto [ch, fee] = m->pay(sum);
        cout << "charged=" << ch << ", fee=" << fee << "\n";
    }
    if (const PaymentMethod* best = cheapest(views, sum)) {
        const auto [bc, bf] = best->pay(sum);
        cout << "cheapest_charged=" << bc << ", fee=" << bf << "\n";
    }
    return 0;
}