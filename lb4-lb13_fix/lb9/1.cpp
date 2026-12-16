#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
class BankError : public std::runtime_error {
public:
    explicit BankError(const std::string& m) : std::runtime_error(m) {}
    static std::string doc() { return "Base BankError."; }
};
class InsufficientFundsError : public BankError {
    double bal_, need_;
public:
    InsufficientFundsError(double b, double n)
        : BankError("Low funds: " + std::to_string(b) + " < " +
                    std::to_string(n)), bal_(b), need_(n) {}
    double balance() const { return bal_; }
    double needed() const { return need_; }
    static std::string doc() { return "InsufficientFundsError."; }
};
class AccountClosedError : public BankError {
    std::string id_;
public:
    explicit AccountClosedError(std::string id)
        : BankError("Closed: " + id), id_(std::move(id)) {}
    const std::string& account_id() const { return id_; }
    static std::string doc() { return "AccountClosedError."; }
};
class Account {
    std::string id_; double bal_; bool closed_ = false;
    void check_open() const { if (closed_) throw AccountClosedError(id_); }
    static void check_amt(double a) {
        if (!std::isfinite(a) || a <= 0.0) throw std::invalid_argument("Amt");
    }
public:
    Account(std::string id, double b = 0.0) : id_(std::move(id)), bal_(b) {
        if (id_.empty() || !std::isfinite(bal_) || bal_ < 0.0)
            throw std::invalid_argument("Bad account");
    }
    const std::string& id() const { return id_; }
    double balance() const { return bal_; }
    bool is_closed() const { return closed_; }
    void deposit(double a) { check_open(); check_amt(a); bal_ += a; }
    void withdraw(double a) {
        check_open(); check_amt(a);
        if (a > bal_) throw InsufficientFundsError(bal_, a);
        bal_ -= a;
    }
    void close() { closed_ = true; }
    static std::string doc() { return "Bank Account."; }
};
template <typename Fn> static bool caught_bank_err(Fn&& fn) {
    try { fn(); return false; } catch (const BankError&) { return true; }
}
static void test_basic() {
    assert(!BankError::doc().empty() && !Account::doc().empty());
    assert(!InsufficientFundsError::doc().empty());
    assert(!AccountClosedError::doc().empty());
    Account a("ACC-1", 100.0); a.deposit(50.0); a.withdraw(40.0);
    assert(std::abs(a.balance() - 110.0) < 1e-9);
}
static void test_funds() {
    Account a("ACC-2", 75.0);
    bool ok = false; double b = 0.0, n = 0.0;
    try { a.withdraw(120.0); }
    catch (const InsufficientFundsError& e) {
        ok = true; b = e.balance(); n = e.needed();
    }
    assert(ok && std::abs(b - 75.0) < 1e-9 && std::abs(n - 120.0) < 1e-9);
    assert(caught_bank_err([&a]() { a.withdraw(120.0); }));
}
static void test_closed() {
    Account a("ACC-3", 200.0); a.close();
    assert(a.is_closed());
    bool ok = false; std::string cid;
    try { a.deposit(25.0); }
    catch (const AccountClosedError& e) { ok = true; cid = e.account_id(); }
    assert(ok && cid == "ACC-3");
    assert(caught_bank_err([&a]() { a.withdraw(10.0); }));
}
int main() {
    test_basic(); test_funds(); test_closed();
    Account d("ACC-MAIN", 300.0); d.deposit(150.0); d.withdraw(120.0);
    std::cout << d.id() << " " << d.balance() << "\n";
    try { d.withdraw(900.0); }
    catch (const BankError& e) { std::cout << e.what() << "\n"; }
    d.close();
    try { d.withdraw(10.0); }
    catch (const BankError& e) { std::cout << e.what() << "\n"; }
    return 0;
}