#include <cassert>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
static void check_nonneg(double v, const char* msg) {
    if (!std::isfinite(v) || v < 0.0) throw std::invalid_argument(msg);
}
static void check_pos(double v, const char* msg) {
    if (!std::isfinite(v) || v <= 0.0) throw std::invalid_argument(msg);
}
class Account {
    double bal_;
protected:
    void set_balance(double v) { bal_ = v; }
public:
    explicit Account(double bal = 0.0) : bal_(bal) {
        check_nonneg(bal_, "Invalid initial balance");
    }
    virtual ~Account() = default;
    double balance() const { return bal_; }
    void deposit(double amt) {
        check_pos(amt, "Invalid deposit");
        bal_ += amt;
    }
    virtual bool withdraw(double amt) {
        check_pos(amt, "Invalid withdrawal");
        if (amt > bal_) return false;
        bal_ -= amt;
        return true;
    }
    static std::string doc() { return "Base bank account class."; }
};
class SavingsAccount : public Account {
    double rate_;
public:
    SavingsAccount(double bal, double rate) : Account(bal), rate_(rate) {
        check_nonneg(rate_, "Invalid interest rate");
    }
    double interest_rate() const { return rate_; }
    void add_interest() {
        double i = balance() * rate_;
        if (i > 0.0) deposit(i);
    }
    static std::string doc() { return "SavingsAccount with interest."; }
};

class CheckingAccount : public Account {
    double limit_;

public:
    CheckingAccount(double bal, double limit) : Account(bal), limit_(limit) {
        check_nonneg(limit_, "Invalid overdraft limit");
    }
    double overdraft_limit() const { return limit_; }
    bool withdraw(double amt) override {
        check_pos(amt, "Invalid withdrawal");
        if (amt <= balance()) return Account::withdraw(amt);
        if (amt <= balance() + limit_) { set_balance(balance() - amt); return true; }
        return false;
    }
    static std::string doc() { return "CheckingAccount with overdraft."; }
};

static void test_accounts_and_cast() {
    SavingsAccount sav(1000.0, 0.05);
    assert(!sav.withdraw(1200.0) && std::abs(sav.balance() - 1000.0) < 1e-9);
    sav.add_interest();
    assert(std::abs(sav.balance() - 1050.0) < 1e-9);

    CheckingAccount chk(200.0, 300.0);
    assert(chk.withdraw(450.0) && std::abs(chk.balance() + 250.0) < 1e-9);
    assert(!chk.withdraw(300.0) && std::abs(chk.balance() + 250.0) < 1e-9);

    std::unique_ptr<Account> a1 = std::make_unique<SavingsAccount>(500.0, 0.1);
    std::unique_ptr<Account> a2 = std::make_unique<CheckingAccount>(100.0, 150.0);
    assert(dynamic_cast<SavingsAccount*>(a1.get()) != nullptr);
    assert(dynamic_cast<CheckingAccount*>(a1.get()) == nullptr);
    assert(dynamic_cast<CheckingAccount*>(a2.get()) != nullptr);
    assert(a2->withdraw(200.0) && std::abs(a2->balance() + 100.0) < 1e-9);
}
static void test_account_errors_and_docs() {
    bool e1 = false, e2 = false, e3 = false;
    try { Account bad(-50.0); (void)bad; }
    catch (const std::invalid_argument&) { e1 = true; }
    try { SavingsAccount bad(100.0, -0.02); (void)bad; }
    catch (const std::invalid_argument&) { e2 = true; }
    try { CheckingAccount bad(100.0, -10.0); (void)bad; }
    catch (const std::invalid_argument&) { e3 = true; }
    assert(e1 && e2 && e3);
    assert(!Account::doc().empty() && !SavingsAccount::doc().empty());
    assert(!CheckingAccount::doc().empty());
}

int main() {
    test_accounts_and_cast();
    test_account_errors_and_docs();
    return 0;
}