#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class Account {
private:
    double balance_;

protected:
    void set_balance(double new_balance) {
        balance_ = new_balance;
    }

public:
    explicit Account(double balance = 0.0) : balance_(balance) {
        if (!std::isfinite(balance_) || balance_ < 0.0) {
            throw std::invalid_argument("Initial balance must be a finite non-negative number");
        }
    }

    virtual ~Account() = default;

    double balance() const {
        return balance_;
    }

    void deposit(double amount) {
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Deposit amount must be positive and finite");
        }
        balance_ += amount;
    }

    virtual bool withdraw(double amount) {
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Withdraw amount must be positive and finite");
        }
        if (amount > balance_) {
            return false;
        }
        balance_ -= amount;
        return true;
    }

    static std::string doc() {
        return "Base bank account class managing balance and standard withdrawals.";
    }
};

class SavingsAccount : public Account {
private:
    double interest_rate_;

public:
    SavingsAccount(double balance, double interest_rate)
        : Account(balance), interest_rate_(interest_rate) {
        if (!std::isfinite(interest_rate_) || interest_rate_ < 0.0) {
            throw std::invalid_argument("Interest rate must be a finite non-negative number");
        }
    }

    double interest_rate() const {
        return interest_rate_;
    }

    void add_interest() {
        double interest = balance() * interest_rate_;
        if (interest > 0.0) {
            deposit(interest);
        }
    }

    static std::string doc() {
        return "SavingsAccount subclass of Account with interest rate and add_interest().";
    }
};

class CheckingAccount : public Account {
private:
    double overdraft_limit_;

public:
    CheckingAccount(double balance, double overdraft_limit)
        : Account(balance), overdraft_limit_(overdraft_limit) {
        if (!std::isfinite(overdraft_limit_) || overdraft_limit_ < 0.0) {
            throw std::invalid_argument("Overdraft limit must be a finite non-negative number");
        }
    }

    double overdraft_limit() const {
        return overdraft_limit_;
    }

    bool withdraw(double amount) override {
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Withdraw amount must be positive and finite");
        }
        if (amount <= balance()) {
            return Account::withdraw(amount);
        }
        if (amount <= balance() + overdraft_limit_) {
            set_balance(balance() - amount);
            return true;
        }
        return false;
    }

    static std::string doc() {
        return "CheckingAccount subclass of Account with overdraft limit and overridden withdraw().";
    }
};

static void test_savings_and_checking_withdraw() {
    SavingsAccount savings(1000.0, 0.05);
    assert(!savings.withdraw(1200.0));
    assert(std::abs(savings.balance() - 1000.0) < 1e-9);
    savings.add_interest();
    assert(std::abs(savings.balance() - 1050.0) < 1e-9);

    CheckingAccount checking(200.0, 300.0);
    assert(checking.withdraw(450.0));
    assert(std::abs(checking.balance() - (-250.0)) < 1e-9);
    assert(!checking.withdraw(300.0));
    assert(std::abs(checking.balance() - (-250.0)) < 1e-9);
}

static void test_dynamic_cast_and_polymorphism() {
    std::unique_ptr<Account> acc1 = std::make_unique<SavingsAccount>(500.0, 0.1);
    std::unique_ptr<Account> acc2 = std::make_unique<CheckingAccount>(100.0, 150.0);

    assert(dynamic_cast<SavingsAccount*>(acc1.get()) != nullptr);
    assert(dynamic_cast<CheckingAccount*>(acc1.get()) == nullptr);
    assert(dynamic_cast<CheckingAccount*>(acc2.get()) != nullptr);
    assert(dynamic_cast<SavingsAccount*>(acc2.get()) == nullptr);

    assert(acc2->withdraw(200.0));
    assert(std::abs(acc2->balance() - (-100.0)) < 1e-9);
}

static void test_validation_and_docs() {
    bool bad_bal_threw = false;
    try {
        Account bad(-50.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_bal_threw = true;
    }
    assert(bad_bal_threw);

    bool bad_rate_threw = false;
    try {
        SavingsAccount bad(100.0, -0.02);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_rate_threw = true;
    }
    assert(bad_rate_threw);

    bool bad_overdraft_threw = false;
    try {
        CheckingAccount bad(100.0, -10.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_overdraft_threw = true;
    }
    assert(bad_overdraft_threw);

    assert(!Account::doc().empty());
    assert(!SavingsAccount::doc().empty());
    assert(!CheckingAccount::doc().empty());
}

int main() {
    test_savings_and_checking_withdraw();
    test_dynamic_cast_and_polymorphism();
    test_validation_and_docs();
    return 0;
}