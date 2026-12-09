#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

class Temperature {
public:
    Temperature(double c = 0.0) : c(c) {
        if (!is_valid(c)) {
            throw invalid_argument("Invalid argument");
        }
    }

    static Temperature from_fahrenheit(double f) {
        return Temperature((f - 32.0) * 5.0 / 9.0);
    }

    static Temperature from_kelvin(double k) {
        return Temperature(k - 273.15);
    }

    double to_fahrenheit() const {
        return c * 9.0 / 5.0 + 32.0;
    }

    static bool is_valid(double c) {
        return c >= -273.15;
    }

    double c;
};

void demo() {
    Temperature t1;
    Temperature t2 = Temperature::from_fahrenheit(68.0);
    Temperature t3 = Temperature::from_kelvin(300.0);

    cout << "t1: " << t1.c << " C (" << t1.to_fahrenheit() << " F)\n";
    cout << "t2: " << t2.c << " C (" << t2.to_fahrenheit() << " F)\n";
    cout << "t3: " << t3.c << " C (" << t3.to_fahrenheit() << " F)\n";
}

void run_tests() {
    Temperature def;
    assert(fabs(def.c - 0.0) < 1e-9);
    assert(fabs(def.to_fahrenheit() - 32.0) < 1e-9);

    Temperature from_f = Temperature::from_fahrenheit(212.0);
    assert(fabs(from_f.c - 100.0) < 1e-9);

    Temperature from_k = Temperature::from_kelvin(273.15);
    assert(fabs(from_k.c - 0.0) < 1e-9);
    assert(fabs(from_f.c - 100.0) < 1e-9);

    assert(Temperature::is_valid(20.0));
    assert(!Temperature::is_valid(-300.0));

    bool threw = false;
    try {
        Temperature bad(-500.0);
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