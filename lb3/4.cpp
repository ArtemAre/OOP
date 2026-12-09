#include <cassert>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Password {
public:
    explicit Password(const string& initial) : _hash(0) {
        set(initial);
    }

    void set(const string& new_password) {
        if (new_password.size() < 8) {
            throw invalid_argument("Password must be at least 8 characters long");
        }
        _hash = compute_hash(new_password);
    }

    bool check(const string& candidate) const {
        return compute_hash(candidate) == _hash;
    }

private:
    static size_t compute_hash(const string& value) {
        return hash<string>{}(value);
    }

    size_t _hash;
};

void demo() {
    Password pw("secret_key_2026");
    cout << "Check valid: " << (pw.check("secret_key_2026") ? "true" : "false") << "\n";
    cout << "Check wrong: " << (pw.check("other_pass") ? "true" : "false") << "\n";

    pw.set("new_strong_pass");
    cout << "Check old after update: " << (pw.check("secret_key_2026") ? "true" : "false") << "\n";
    cout << "Check new after update: " << (pw.check("new_strong_pass") ? "true" : "false") << "\n";
}

void run_tests() {
    Password pw("InitialPass123");
    assert(pw.check("InitialPass123"));
    assert(!pw.check("initialpass123"));
    assert(!pw.check("wrong"));

    pw.set("UpdatedPass456");
    assert(!pw.check("InitialPass123"));
    assert(pw.check("UpdatedPass456"));

    bool threw_short = false;
    try {

        pw.set("1234567");
    } 
    catch (const invalid_argument&) {
        threw_short = true;
    }
    assert(threw_short);
    assert(pw.check("UpdatedPass456"));

    bool threw_ctor = false;
    try {

        Password bad("short");
    }
     catch (const invalid_argument&) {
        threw_ctor = true;
    }
    assert(threw_ctor);
}

int main() {
    demo();
    run_tests();
    return 0;
}