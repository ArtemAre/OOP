#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

class Rectangle {
public:

    Rectangle(double width = 1.0, double height = 1.0) : _width(1.0), _height(1.0) {
        set_width(width);
        set_height(height);
    }


    double width() const {
        return _width;
    }

    void set_width(double value) {
        if (!isfinite(value) || value <= 0.0) {
            throw invalid_argument("Width must be positive");
        }
        _width = value;
    }

    double height() const {
        return _height;
    }


    void set_height(double value) {
        if (!isfinite(value) || value <= 0.0) {
            throw invalid_argument("Height must be positive");
        }

        _height = value;
    }

    double area() const {
        return _width * _height;
    }

    double perimeter() const {
        return 2.0 * (_width + _height);
    }

private:
    double _width;
    double _height;
};

void demo() {
    Rectangle rect(4.0, 6.0);
    cout << "Width: " << rect.width() << ", Height: " << rect.height() << "\n";
    cout << "Area: " << rect.area() << ", Perimeter: " << rect.perimeter() << "\n";

    rect.set_width(10.0);
    cout << "Updated area: " << rect.area() << ", Updated perimeter: " << rect.perimeter() << "\n";
}

void run_tests() {
    Rectangle def;
    assert(fabs(def.width() - 1.0) < 1e-9);
    assert(fabs(def.height() - 1.0) < 1e-9);
    assert(fabs(def.area() - 1.0) < 1e-9);
    assert(fabs(def.perimeter() - 4.0) < 1e-9);

    Rectangle r(3.0, 5.0);
    assert(fabs(r.area() - 15.0) < 1e-9);
    assert(fabs(r.perimeter() - 16.0) < 1e-9);

    r.set_height(8.0);
    assert(fabs(r.area() - 24.0) < 1e-9);
    assert(fabs(r.perimeter() - 22.0) < 1e-9);

    bool bad_width = false;
    try {

        r.set_width(0.0);
    } 
    catch (const invalid_argument&) {
        bad_width = true;
    }
    assert(bad_width);

    bool bad_height = false;
    try {

        r.set_height(-2.5);
    } 
    catch (const invalid_argument&) {
        bad_height = true;
    }
    assert(bad_height);
}

int main() {
    demo();
    run_tests();
    return 0;
}