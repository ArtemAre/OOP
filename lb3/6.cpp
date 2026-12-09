#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

class Thermostat {
public:

    Thermostat(double target = 20.0, double min_t = 10.0, double max_t = 30.0)
        : _min_t(min_t), _max_t(max_t), _target(min_t) {
        if (!isfinite(_min_t) || !isfinite(_max_t) || _min_t > _max_t) {
            throw invalid_argument("Invalid temperature bounds");
        }
        set_target(target);
    }

    double target() const {
        return _target;
    }

    void set_target(double value) {
        if (!isfinite(value)) {
            throw invalid_argument("Target temperature must be finite");
        }
        _target = clamp(value, _min_t, _max_t);
    }

    double min_t() const {
        return _min_t;
    }

    double max_t() const {
        return _max_t;
    }

    bool heating_needed(double current) const {
        return current < _target;
    }

private:
    double _min_t;
    double _max_t;
    double _target;
};

void demo() {
    Thermostat th(22.0, 15.0, 28.0);
    cout << "Target: " << th.target()
         << ", heating at 19.5: " << (th.heating_needed(19.5) ? "yes" : "no") << "\n";

    th.set_target(35.0);
    cout << "Clamped target (35 -> 28): " << th.target()
         << ", heating at 29.0: " << (th.heating_needed(29.0) ? "yes" : "no") << "\n";
}

void run_tests() {
    Thermostat th(21.0, 16.0, 26.0);
    assert(fabs(th.target() - 21.0) < 1e-9);
    assert(th.heating_needed(18.0));
    assert(!th.heating_needed(21.0));
    assert(!th.heating_needed(24.0));

    th.set_target(10.0);
    assert(fabs(th.target() - 16.0) < 1e-9);

    th.set_target(40.0);
    assert(fabs(th.target() - 26.0) < 1e-9);

    bool bad_bounds = false;
    try {
        Thermostat invalid(20.0, 25.0, 15.0);
    } catch (const invalid_argument&) {
        bad_bounds = true;
    }
    assert(bad_bounds);
}

int main() {
    demo();
    run_tests();
    return 0;
}