#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

class BankError : public std::runtime_error {
public:
    explicit BankError(const std::string& message)
        : std::runtime_error(message) {}

    static std::string doc() {
        return "Common base exception class for all banking domain errors.";
    }
};

class InsufficientFundsError : public BankError {
private:
    double balance_;
    double needed_;

    static std::string format_message(double balance, double needed) {
        return "Insufficient funds: balance=" + std::to_string(balance) +
               ", needed=" + std::to_string(needed);
    }

public:
    InsufficientFundsError(double balance, double needed)
        : BankError(format_message(balance, needed)),
          balance_(balance),
          needed_(needed) {}

    double balance() const {
        return balance_;
    }

    double needed() const {
        return needed_;
    }

    static std::string doc() {
        return "Exception derived from BankError storing balance and needed amounts when withdrawal exceeds available funds.";
    }
};

class AccountClosedError : public BankError {
private:
    std::string account_id_;

    static std::string format_message(const std::string& account_id) {
        return "Account is closed: " + account_id;
    }

public:
    explicit AccountClosedError(std::string account_id)
        : BankError(format_message(account_id)),
          account_id_(std::move(account_id)) {}

    const std::string& account_id() const {
        return account_id_;
    }

    static std::string doc() {
        return "Exception derived from BankError storing account_id when operating on a closed account.";
    }
};

class Account {
private:
    std::string id_;
    double balance_;
    bool closed_ = false;

    void ensure_open() const {
        if (closed_) {
            throw AccountClosedError(id_);
        }
    }

public:
    Account(std::string id, double initial_balance = 0.0)
        : id_(std::move(id)), balance_(initial_balance) {
        if (id_.empty()) {
            throw std::invalid_argument("Account id cannot be empty");
        }
        if (!std::isfinite(balance_) || balance_ < 0.0) {
            throw std::invalid_argument("Initial balance must be non-negative and finite");
        }
    }

    const std::string& id() const {
        return id_;
    }

    double balance() const {
        return balance_;
    }

    bool is_closed() const {
        return closed_;
    }

    void deposit(double amount) {
        ensure_open();
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Deposit amount must be positive and finite");
        }
        balance_ += amount;
    }

    void withdraw(double amount) {
        ensure_open();
        if (!std::isfinite(amount) || amount <= 0.0) {
            throw std::invalid_argument("Withdrawal amount must be positive and finite");
        }
        if (amount > balance_) {
            throw InsufficientFundsError(balance_, amount);
        }
        balance_ -= amount;
    }

    void close() {
        closed_ = true;
    }

    static std::string doc() {
        return "Bank account supporting deposit, withdraw, and close with custom BankError exceptions.";
    }
};

static std::string catch_via_bank_error_doc() {
    return "Helper running a callable and returning true if a BankError (or subclass) is caught.";
}

template <typename Fn>
static bool caught_as_bank_error(Fn&& fn) {
    try {
        fn();
        return false;
    } catch (const BankError&) {
        return true;
    }
}

static void test_deposit_withdraw_and_docstrings() {
    assert(!BankError::doc().empty());
    assert(!InsufficientFundsError::doc().empty());
    assert(!AccountClosedError::doc().empty());
    assert(!Account::doc().empty());
    assert(!catch_via_bank_error_doc().empty());

    Account acc("ACC-001", 100.0);
    acc.deposit(50.0);
    assert(std::abs(acc.balance() - 150.0) < 1e-9);

    acc.withdraw(40.0);
    assert(std::abs(acc.balance() - 110.0) < 1e-9);
}

static void test_insufficient_funds_error_attributes_and_base_catch() {
    Account acc("ACC-002", 75.0);

    bool caught_specific = false;
    double captured_balance = -1.0;
    double captured_needed = -1.0;

    try {
        acc.withdraw(120.0);
    } catch (const InsufficientFundsError& ex) {
        caught_specific = true;
        captured_balance = ex.balance();
        captured_needed = ex.needed();
    }

    assert(caught_specific);
    assert(std::abs(captured_balance - 75.0) < 1e-9);
    assert(std::abs(captured_needed - 120.0) < 1e-9);
    assert(std::abs(acc.balance() - 75.0) < 1e-9);

    const bool caught_base = caught_as_bank_error([&acc]() {
        acc.withdraw(120.0);
    });
    assert(caught_base);
}

static void test_account_closed_error_and_base_catch() {
    Account acc("ACC-003", 200.0);
    acc.close();
    assert(acc.is_closed());

    bool caught_closed = false;
    std::string captured_id;

    try {
        acc.deposit(25.0);
    } catch (const AccountClosedError& ex) {
        caught_closed = true;
        captured_id = ex.account_id();
    }

    assert(caught_closed);
    assert(captured_id == "ACC-003");

    const bool caught_withdraw_closed = caught_as_bank_error([&acc]() {
        acc.withdraw(10.0);
    });
    assert(caught_withdraw_closed);
}

int main() {
    test_deposit_withdraw_and_docstrings();
    test_insufficient_funds_error_attributes_and_base_catch();
    test_account_closed_error_and_base_catch();

    Account demo("ACC-MAIN", 300.0);
    demo.deposit(150.0);
    demo.withdraw(120.0);
    std::cout << "Account " << demo.id() << " balance: " << demo.balance() << "\n";

    try {
        demo.withdraw(900.0);
    } catch (const BankError& err) {
        std::cout << "Caught via BankError: " << err.what() << "\n";
    }

    demo.close();
    try {
        demo.withdraw(10.0);
    } catch (const BankError& err) {
        std::cout << "Caught via BankError after close: " << err.what() << "\n";
    }

    return 0;
}