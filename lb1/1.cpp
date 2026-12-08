#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;
class Point {
public:
    Point(double x = 0.0, double y = 0.0) : x_(x), y_(y) {}

    double distance_to(const Point& other) const {
        return hypot(x_ - other.x_, y_ - other.y_);
    }

    void move(double dx, double dy) {
        x_ += dx;
        y_ += dy;
    }

    bool is_origin() const {
        return fabs(x_) < 1e-9 && fabs(y_) < 1e-9;
    }

    double x() const {
        return x_;
    }

    double y() const {
        return y_;
    }

private:
    double x_;
    double y_;
};

void demo() {
    Point p1;
    Point p2(3.0, 4.0);
    Point p3(-2.5, 1.5);

    cout << "Before move:\n";
    cout << "p1(" << p1.x() << ", " << p1.y() << ") origin=" << p1.is_origin() << "\n";
    cout << "p2(" << p2.x() << ", " << p2.y() << ") origin=" << p2.is_origin() << "\n";
    cout << "p3(" << p3.x() << ", " << p3.y() << ") origin=" << p3.is_origin() << "\n";
    cout << "distance p1->p2=" << p1.distance_to(p2) << "\n";

    p1.move(5.0, -2.0);
    p2.move(-3.0, -4.0);

    cout << "After move:\n";
    cout << "p1(" << p1.x() << ", " << p1.y() << ") origin=" << p1.is_origin() << "\n";
    cout << "p2(" << p2.x() << ", " << p2.y() << ") origin=" << p2.is_origin() << "\n";
    cout << "p3(" << p3.x() << ", " << p3.y() << ") origin=" << p3.is_origin() << "\n";
}

void run_tests() {
    Point origin;
    Point pt(1.0, -1.0);
    assert(origin.is_origin());
    assert(!pt.is_origin());

    Point a(0.0, 0.0);
    Point b(3.0, 4.0);
    assert(fabs(a.distance_to(b) - 5.0) < 1e-9);
    assert(fabs(b.distance_to(a) - 5.0) < 1e-9);

    Point c(2.0, -3.0);
    c.move(-2.0, 3.0);
    assert(c.is_origin());

    Point first(10.0, 10.0);
    Point second(10.0, 10.0);
    first.move(5.0, 0.0);
    assert(fabs(first.x() - 15.0) < 1e-9);
    assert(fabs(second.x() - 10.0) < 1e-9);
}

int main() {
    demo();
    run_tests();
    return 0;
}