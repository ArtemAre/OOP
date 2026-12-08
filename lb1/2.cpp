#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

class Rectangle {
public:
    Rectangle(double width = 1.0, double height = 1.0)
        : width_(width), height_(height) {
        if (width_ <= 0.0 || height_ <= 0.0) {
            throw std::invalid_argument("Width and height must be positive");
        }
    }

    double area() const {
        return width_ * height_;
    }

    double perimeter() const {
        return 2.0 * (width_ + height_);
    }

    bool is_square() const {
        return std::fabs(width_ - height_) < 1e-9;
    }

    double width() const {
        return width_;
    }

    double height() const {
        return height_;
    }

private:
    double width_;
    double height_;
};

void demo() {
    Rectangle r1(4.0, 6.0);
    Rectangle r2(5.0, 5.0);
    Rectangle r3(2.5, 8.0);

    cout << "r1: " << r1.width() << "x" << r1.height()
              << " area=" << r1.area()
              << " perimeter=" << r1.perimeter()
              << " square=" << r1.is_square() << "\n";

    cout << "r2: " << r2.width() << "x" << r2.height()
              << " area=" << r2.area()
              << " perimeter=" << r2.perimeter()
              << " square=" << r2.is_square() << "\n";

    cout << "r3: " << r3.width() << "x" << r3.height()
              << " area=" << r3.area()
              << " perimeter=" << r3.perimeter()
              << " square=" << r3.is_square() << "\n";
}

void run_tests() {
    Rectangle a(3.0, 4.0);
    assert(std::fabs(a.area() - 12.0) < 1e-9);
    assert(std::fabs(a.perimeter() - 14.0) < 1e-9);
    assert(!a.is_square());

    Rectangle b(7.0, 7.0);
    assert(std::fabs(b.area() - 49.0) < 1e-9);
    assert(std::fabs(b.perimeter() - 28.0) < 1e-9);
    assert(b.is_square());

    Rectangle c1(2.0, 5.0);
    Rectangle c2(10.0, 10.0);
    assert(std::fabs(c1.area() - 10.0) < 1e-9);
    assert(std::fabs(c2.area() - 100.0) < 1e-9);
    assert(!c1.is_square() && c2.is_square());

    bool threw = false;
    try {
        Rectangle bad(-1.0, 5.0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    demo();
    run_tests();
    return 0;
}