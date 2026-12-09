#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Email {
public:
    explicit Email(const string& address) : _address(""), _user(""), _domain("") {
        set_address(address);
    }

    const string& address() const {
        return _address;
    }

    void set_address(const string& value) {
        size_t at_pos = value.find('@');
        if (at_pos == string::npos || value.find('@', at_pos + 1) != string::npos) {
            throw invalid_argument("Email address must contain exactly one '@'");
        }

        string local_part = value.substr(0, at_pos);
        string domain_part = value.substr(at_pos + 1);

        if (local_part.empty() || domain_part.empty()) {
            throw invalid_argument("Local and domain parts cannot be empty");
        }

        size_t dot_pos = domain_part.find('.');
        if (dot_pos == string::npos || dot_pos == 0 || dot_pos == domain_part.size() - 1) {
            throw invalid_argument("Domain must contain a dot with non-empty labels around it");
        }

        _address = value;
        _user = local_part;
        _domain = domain_part;
    }

    const string& user() const {
        return _user;
    }

    const string& domain() const {
        return _domain;
    }

private:
    string _address;
    string _user;
    string _domain;
};

void demo() {
    Email e("student@example.edu");
    cout << "Address: " << e.address()
         << ", User: " << e.user()
         << ", Domain: " << e.domain() << "\n";

    e.set_address("dev.team@mail.org");
    cout << "Updated -> Address: " << e.address()
         << ", User: " << e.user()
         << ", Domain: " << e.domain() << "\n";
}

void run_tests() {
    Email e("alice@example.com");
    assert(e.address() == "alice@example.com");
    assert(e.user() == "alice");
    assert(e.domain() == "example.com");

    e.set_address("bob.smith@sub.domain.ua");
    assert(e.user() == "bob.smith");
    assert(e.domain() == "sub.domain.ua");

    bool no_at = false;
    try {
        e.set_address("invalid.example.com");
    } catch (const invalid_argument&) {
        no_at = true;
    }
    assert(no_at);

    bool two_at = false;
    try {
        e.set_address("a@b@example.com");
    } catch (const invalid_argument&) {
        two_at = true;
    }
    assert(two_at);

    bool empty_user = false;
    try {
        e.set_address("@example.com");
    } catch (const invalid_argument&) {
        empty_user = true;
    }
    assert(empty_user);

    bool empty_domain = false;
    try {
        e.set_address("user@");
    } catch (const invalid_argument&) {
        empty_domain = true;
    }
    assert(empty_domain);

    bool no_dot = false;
    try {
        e.set_address("user@localhost");
    } catch (const invalid_argument&) {
        no_dot = true;
    }
    assert(no_dot);
}

int main() {
    demo();
    run_tests();
    return 0;
}