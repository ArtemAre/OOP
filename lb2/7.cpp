#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Money {
public:
    Money(long long kopiyky = 0) : kopiyky(kopiyky) {}

    static Money from_float(double amount) {
        if (!isfinite(amount)) {
            throw invalid_argument("Invalid amount");
        }

        long long cents = llround(amount * 100.0);
        return Money(cents);
    }

    static Money from_string(const string& text) {
        size_t idx = 0;
        double parsed = 0.0;
        try {
            parsed = stod(text, &idx);
        } 
        
        catch (...) {
            throw invalid_argument("Cannot parse money string");
        }
        if (idx != text.size() || !isfinite(parsed)) {
            throw invalid_argument("Invalid money string format");
        }
        return from_float(parsed);
    }



    double to_float() const {
        return static_cast<double>(kopiyky) / 100.0;
    }



    string to_str() const {
        bool neg = kopiyky < 0;
        unsigned long long abs_cents = neg ? static_cast<unsigned long long>(-kopiyky)
                                            : static_cast<unsigned long long>(kopiyky);
        unsigned long long hryvni = abs_cents / 100;
        unsigned long long cents = abs_cents % 100;

        char buf[64];
        if (neg) {
            snprintf(buf, sizeof(buf), "-%llu.%02llu грн", hryvni, cents);
        } else {
            snprintf(buf, sizeof(buf), "%llu.%02llu грн", hryvni, cents);
        }
        return string(buf);
    }

    friend ostream& operator<<(ostream& os, const Money& m) {
        return os << m.to_str();
    }
    

    long long kopiyky;
};

void demo() {
    Money m1;
    Money m2 = Money::from_float(12.5);
    Money m3 = Money::from_string("12.50");

    cout << m1 << " | float: " << m1.to_float() << "\n";
    cout << m2 << " | float: " << m2.to_float() << "\n";
    cout << m3 << " | float: " << m3.to_float() << "\n";
}

void run_tests() {
    Money zero;
    assert(zero.kopiyky == 0);
    assert(fabs(zero.to_float() - 0.0) < 1e-9);
    assert(zero.to_str() == "0.00 грн");

    Money from_f = Money::from_float(19.99);
    assert(from_f.kopiyky == 1999);
    assert(fabs(from_f.to_float() - 19.99) < 1e-9);
    assert(from_f.to_str() == "19.99 грн");

    Money from_s = Money::from_string("12.50");
    assert(from_s.kopiyky == 1250);
    assert(fabs(from_s.to_float() - 12.5) < 1e-9);
    assert(from_s.to_str() == "12.50 грн");
    assert(from_s.kopiyky != from_f.kopiyky);

    bool threw = false;
    try {
        Money::from_string("abc");
    } catch (const invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    demo();
    run_tests();
    return 0;
}