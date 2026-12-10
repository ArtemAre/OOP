#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159
#endif

class Shape {
public:
    virtual ~Shape() = default;

   
    virtual double area() const = 0;


    virtual double perimeter() const = 0;
    static std::string doc() {
        return "Abstract base class for geometric shapes with area() and perimeter().";
    }
};


class Circle : public Shape {
private:
    double radius_;

public:
    
    explicit Circle(double radius) : radius_(radius) {
        if (!std::isfinite(radius_) || radius_ <= 0.0) {
            throw std::invalid_argument("Circle radius must be positive and finite");
        }
    }

   
    double radius() const {
        return radius_;
    }

    double area() const override {
        return static_cast<double>(M_PI) * radius_ * radius_;
    }

   
    double perimeter() const override {
        return 2.0 * static_cast<double>(M_PI) * radius_;
    }

    
    static std::string doc() {
        return "Circle shape with radius r, area = pi * r^2, and perimeter = 2 * pi * r.";
    }
};


class Rectangle : public Shape {
private:
    double width_;
    double height_;

public:
    
    Rectangle(double width, double height) : width_(width), height_(height) {
        if (!std::isfinite(width_) || width_ <= 0.0) {
            throw std::invalid_argument("Rectangle width must be positive and finite");
        }
        if (!std::isfinite(height_) || height_ <= 0.0) {
            throw std::invalid_argument("Rectangle height must be positive and finite");
        }
    }

    
    double width() const {
        return width_;
    }

    
    double height() const {
        return height_;
    }

   
    double area() const override {
        return width_ * height_;
    }

   
    double perimeter() const override {
        return 2.0 * (width_ + height_);
    }

    
    static std::string doc() {
        return "Rectangle shape with width w and height h.";
    }
};


class Triangle : public Shape {
private:
    double a_;
    double b_;
    double c_;

public:
   
    Triangle(double a, double b, double c) : a_(a), b_(b), c_(c) {
        if (!std::isfinite(a_) || !std::isfinite(b_) || !std::isfinite(c_) ||
            a_ <= 0.0 || b_ <= 0.0 || c_ <= 0.0) {
            throw std::invalid_argument("Triangle sides must be positive and finite");
        }
        if (a_ + b_ <= c_ || a_ + c_ <= b_ || b_ + c_ <= a_) {
            throw std::invalid_argument("Triangle inequality violated");
        }
    }

   
    double area() const override {
        const double s = perimeter() / 2.0;
        return std::sqrt(s * (s - a_) * (s - b_) * (s - c_));
    }

    double perimeter() const override {
        return a_ + b_ + c_;
    }

   
    static std::string doc() {
        return "Triangle shape defined by side lengths a, b, and c.";
    }
};


static std::string total_area_doc() {
    return "Computes the sum of areas across a collection of shapes.";
}


static double total_area(const std::vector<const Shape*>& shapes) {
    double sum = 0.0;
    for (const Shape* s : shapes) {
        if (s != nullptr) {
            sum += s->area();
        }
    }
    return sum;
}


static std::string largest_doc() {
    return "Finds and returns a pointer to the shape with the largest area, or nullptr if empty.";
}


static const Shape* largest(const std::vector<const Shape*>& shapes) {
    const Shape* best = nullptr;
    for (const Shape* s : shapes) {
        if (s == nullptr) {
            continue;
        }
        if (best == nullptr || s->area() > best->area()) {
            best = s;
        }
    }
    return best;
}


static std::string sort_by_area_doc() {
    return "Returns a new list of shape pointers sorted in ascending order of area().";
}

static std::vector<const Shape*> sort_by_area(const std::vector<const Shape*>& shapes) {
    std::vector<const Shape*> sorted;
    sorted.reserve(shapes.size());
    for (const Shape* s : shapes) {
        if (s != nullptr) {
            sorted.push_back(s);
        }
    }
    std::stable_sort(sorted.begin(), sorted.end(), [](const Shape* lhs, const Shape* rhs) {
        return lhs->area() < rhs->area();
    });
    return sorted;
}

static void test_total_area_and_perimeters() {
    const Circle c(2.0);          // area = 4*pi, perim = 4*pi
    const Rectangle r(3.0, 4.0);   // area = 12, perim = 14
    const Triangle t(3.0, 4.0, 5.0); // area = 6, perim = 12

    assert(std::abs(r.area() - 12.0) < 1e-9);
    assert(std::abs(r.perimeter() - 14.0) < 1e-9);
    assert(std::abs(t.area() - 6.0) < 1e-9);
    assert(std::abs(t.perimeter() - 12.0) < 1e-9);
    assert(std::abs(c.perimeter() - (4.0 * static_cast<double>(M_PI))) < 1e-9);

    const std::vector<const Shape*> list{&c, &r, &t};
    const double expected_total = (4.0 * static_cast<double>(M_PI)) + 12.0 + 6.0;
    assert(std::abs(total_area(list) - expected_total) < 1e-9);
}

static void test_largest_and_sorting() {
    const Rectangle small(2.0, 2.0);      // area = 4
    const Triangle medium(3.0, 4.0, 5.0); // area = 6
    const Circle large(3.0);              // area = 9*pi ~ 28.27

    const std::vector<const Shape*> mixed{&large, &small, &medium};

    assert(largest(mixed) == &large);
    assert(largest({}) == nullptr);

    const auto sorted = sort_by_area(mixed);
    assert(sorted.size() == 3);
    assert(sorted[0] == &small);
    assert(sorted[1] == &medium);
    assert(sorted[2] == &large);
}

static void test_validation_and_docstrings() {
    bool bad_circle_threw = false;
    try {
        Circle bad(0.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_circle_threw = true;
    }
    assert(bad_circle_threw);

    bool bad_triangle_threw = false;
    try {
        Triangle bad(1.0, 2.0, 10.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_triangle_threw = true;
    }
    assert(bad_triangle_threw);

    assert(!Shape::doc().empty());
    assert(!Circle::doc().empty());
    assert(!Rectangle::doc().empty());
    assert(!Triangle::doc().empty());
    assert(!total_area_doc().empty());
    assert(!largest_doc().empty());
    assert(!sort_by_area_doc().empty());
}

int main() {
    test_total_area_and_perimeters();
    test_largest_and_sorting();
    test_validation_and_docstrings();

    std::vector<std::unique_ptr<Shape>> owned;
    owned.push_back(std::make_unique<Circle>(2.5));
    owned.push_back(std::make_unique<Rectangle>(2.0, 5.0));
    owned.push_back(std::make_unique<Triangle>(5.0, 5.0, 6.0));

    std::vector<const Shape*> views;
    views.reserve(owned.size());
    for (const auto& item : owned) {
        views.push_back(item.get());
    }

    const auto sorted_views = sort_by_area(views);
    for (const Shape* s : sorted_views) {
        std::cout << "area=" << s->area() << ", perimeter=" << s->perimeter() << "\n";
    }
    std::cout << "total_area=" << total_area(views) << "\n";
    if (const Shape* top = largest(views)) {
        std::cout << "largest_area=" << top->area() << "\n";
    }

    return 0;
}