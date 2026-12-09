#include <cassert>
#include <cmath>
#include <iostream>
#include <numbers>
#include <stdexcept>

using namespace std;

class Circle {
public:
    explicit Circle(double radius = 1.0)
        : _radius(1.0), _cached_area(0.0), _dirty(true), _compute_count(0) {
        set_radius(radius);
    }

    double radius() const {
        return _radius;
    }

    void set_radius(double value) {
        if (!isfinite(value) || value <= 0.0) {
            throw invalid_argument("Radius must be positive");
        }
        if (value != _radius) {
            _radius = value;
            _dirty = true;
        }
    }

    double area() const {
        if (_dirty) {
            _cached_area = numbers::pi * _radius * _radius;
            _dirty = false;
            ++_compute_count;
        }
        return _cached_area;
    }

    int compute_count() const {
        return _compute_count;
    }

private:
    double _radius;
    mutable double _cached_area;
    mutable bool _dirty;
    mutable int _compute_count;
};

void demo() {
    Circle c(3.0);
    cout << "Radius: " << c.radius() << ", Area: " << c.area()
         << ", Computes: " << c.compute_count() << "\n";

    cout << "Second area() call: " << c.area()
         << ", Computes: " << c.compute_count() << "\n";

    c.set_radius(5.0);
    cout << "After radius -> 5.0, Area: " << c.area()
         << ", Computes: " << c.compute_count() << "\n";
}

void run_tests() {
    Circle c(2.0);
    assert(fabs(c.radius() - 2.0) < 1e-9);
    assert(c.compute_count() == 0);

    double a1 = c.area();
    assert(fabs(a1 - numbers::pi * 4.0) < 1e-9);
    assert(c.compute_count() == 1);

    double a2 = c.area();
    assert(fabs(a2 - a1) < 1e-9);
    assert(c.compute_count() == 1);

    c.set_radius(2.0);
    assert(c.compute_count() == 1);
    (void)c.area();
    assert(c.compute_count() == 1);

    c.set_radius(4.0);
    assert(c.compute_count() == 1);
    double a3 = c.area();
    assert(fabs(a3 - numbers::pi * 16.0) < 1e-9);
    assert(c.compute_count() == 2);

    bool bad_radius = false;
    try {
        c.set_radius(0.0);
    } catch (const invalid_argument&) {
        bad_radius = true;
    }
    assert(bad_radius);
    assert(fabs(c.radius() - 4.0) < 1e-9);
    assert(c.compute_count() == 2);
}

int main() {
    demo();
    run_tests();
    return 0;
}