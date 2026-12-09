#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;



class BankAccount {
public:
     
    BankAccount(const string& owner, double initial_balance = 0.0)
        : _owner(owner), _balance(0.0) {
        if (_owner.empty()) {
            throw invalid_argument("Owner name cannot be empty");
        }
        if (initial_balance < 0.0) {
            throw invalid_argument("Initial balance cannot be negative");
        }
        _balance = initial_balance;
        if (_balance > 0.0) {
            _history.push_back("init: +" + to_string(_balance));
        }
    }

  
    const string& owner() const {
        return _owner;
    }

  
    double balance() const {
        return _balance;
    }

   
    void deposit(double amount) {
        if (amount <= 0.0) {
            throw invalid_argument("Deposit amount must be positive");
        }
        _balance += amount;
        _history.push_back("deposit: +" + to_string(amount));
    }

   
    void withdraw(double amount) {
        if (amount <= 0.0) {
            throw invalid_argument("Withdraw amount must be positive");
        }
        if (amount > _balance) {
            throw invalid_argument("Insufficient funds: balance cannot be below 0");
        }
        _balance -= amount;
        _history.push_back("withdraw: -" + to_string(amount));
    }

    
    vector<string> history() const {
        return _history;
    }

private:
    string _owner;
    double _balance;
    vector<string> _history;
};

void demo() {
    BankAccount acc("Olena", 500.0);
    acc.deposit(250.0);
    acc.withdraw(150.0);

    cout << "Owner: " << acc.owner() << ", Balance: " << acc.balance() << "\n";
    for (const string& entry : acc.history()) {
        cout << " - " << entry << "\n";
    }
}

void run_tests() {
    BankAccount acc("Ivan", 100.0);
    acc.deposit(50.0);
    acc.withdraw(30.0);


    assert(acc.balance() == 120.0);
    assert(acc.history().size() == 3);

    vector<string> copy = acc.history();
    copy.clear();
    assert(acc.history().size() == 3);

    bool threw_negative_withdraw = false;
    try {
        acc.withdraw(-10.0);

    } catch (const invalid_argument&) {
        threw_negative_withdraw = true;
    }
    assert(threw_negative_withdraw);
    assert(acc.balance() == 120.0);

    bool threw_overdraft = false;
    try {

        acc.withdraw(500.0);

    } catch (const invalid_argument&) {
        threw_overdraft = true;
    }
    assert(threw_overdraft);
    assert(acc.balance() == 120.0);

    bool threw_bad_deposit = false;
    try {
        acc.deposit(0.0);

    } catch (const invalid_argument&) {
        threw_bad_deposit = true;
    }
    
    assert(threw_bad_deposit);
}

int main() {
    demo();
    run_tests();
    return 0;
}