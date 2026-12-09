#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

class Temperature {
public:
    explicit Temperature(double celsius = 0.0) : _celsius(0.0) {
        set_celsius(celsius);
    }

    double celsius() const {
        return _celsius;
    }

    void set_celsius(double value) {
        if (!isfinite(value) || value < -273.15) {
            throw invalid_argument("Temperature cannot be below absolute zero (-273.15 C)");
        }
        _celsius = value;
    }

    double fahrenheit() const {
        return _celsius * 9.0 / 5.0 + 32.0;
    }

    void set_fahrenheit(double value) {
        if (!isfinite(value)) {
            throw invalid_argument("Temperature must be finite");
        }
        set_celsius((value - 32.0) * 5.0 / 9.0);
    }

private:
    double _celsius;
};

void demo() {
    Temperature t(20.0);
    cout << "Celsius: " << t.celsius() << ", Fahrenheit: " << t.fahrenheit() << "\n";

    t.set_fahrenheit(68.0);
    cout << "After setting 68 F -> Celsius: " << t.celsius() << "\n";
}

void run_tests() {
    Temperature t(0.0);
    
    assert(fabs(t.celsius() - 0.0) < 1e-9);
    assert(fabs(t.fahrenheit() - 32.0) < 1e-9);

    t.set_fahrenheit(212.0);

    assert(fabs(t.celsius() - 100.0) < 1e-9);
    assert(fabs(t.fahrenheit() - 212.0) < 1e-9);

    t.set_celsius(-273.15);
    assert(fabs(t.celsius() - (-273.15)) < 1e-9);

    bool threw_c = false;
    try {
        t.set_celsius(-273.16);

    } catch (const invalid_argument&) {
        threw_c = true;
    }
    assert(threw_c);

    bool threw_f = false;
    try {
        t.set_fahrenheit(-500.0);

    } catch (const invalid_argument&) {
        threw_f = true;
    }
    assert(threw_f);
}

int main() {
    demo();
    run_tests();
    return 0;
}