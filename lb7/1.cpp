#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class Shape {
protected:
    Shape() = default;

public:
    virtual ~Shape() = default;

    virtual double area() const = 0;

    virtual double perimeter() const = 0;

    virtual std::string type_name() const = 0;

    std::string describe() const {
        std::ostringstream oss;
        oss.setf(std::ios::fixed);
        oss.precision(4);
        oss << type_name() << ": area=" << area() << ", perimeter=" << perimeter();
        return oss.str();
    }

    static std::string doc() {
        return "Abstract base class for geometric shapes with area(), perimeter(), and describe().";
    }
};

template <typename T, typename = void>
struct is_shape_interface : std::false_type {};

template <typename T>
struct is_shape_interface<
    T,
    std::void_t<
        decltype(std::declval<const T&>().area()),
        decltype(std::declval<const T&>().perimeter()),
        decltype(std::declval<const T&>().describe())
    >
> : std::is_base_of<Shape, T> {};

template <typename T>
inline constexpr bool is_shape_interface_v = is_shape_interface<T>::value;

class Rect : public Shape {
private:
    double width_;
    double height_;

public:
    Rect(double width, double height) : width_(width), height_(height) {
        if (!std::isfinite(width_) || width_ <= 0.0 || !std::isfinite(height_) || height_ <= 0.0) {
            throw std::invalid_argument("Rect width and height must be positive and finite");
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

    std::string type_name() const override {
        return "Rect";
    }

    static std::string doc() {
        return "Rectangle shape defined by positive width and height.";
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

    std::string type_name() const override {
        return "Circle";
    }

    static std::string doc() {
        return "Circle shape defined by a positive radius.";
    }
};

static void test_shape_abstract_cannot_be_instantiated() {
    static_assert(std::is_abstract_v<Shape>);
    static_assert(!std::is_constructible_v<Shape>);
    static_assert(is_shape_interface_v<Rect>);
    static_assert(is_shape_interface_v<Circle>);
    assert(!Shape::doc().empty());
}

static void test_rect_geometry_and_describe() {
    const Rect rect(3.0, 4.0);
    assert(std::abs(rect.area() - 12.0) < 1e-9);
    assert(std::abs(rect.perimeter() - 14.0) < 1e-9);
    assert(rect.describe() == "Rect: area=12.0000, perimeter=14.0000");
    assert(!Rect::doc().empty());
}

static void test_circle_geometry_and_validation() {
    const Circle circle(2.5);
    assert(std::abs(circle.area() - (static_cast<double>(M_PI) * 6.25)) < 1e-9);
    assert(std::abs(circle.perimeter() - (2.0 * static_cast<double>(M_PI) * 2.5)) < 1e-9);

    bool threw = false;
    try {
        Circle invalid(0.0);
        (void)invalid;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
    assert(!Circle::doc().empty());
}

int main() {
    test_shape_abstract_cannot_be_instantiated();
    test_rect_geometry_and_describe();
    test_circle_geometry_and_validation();

    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Rect>(5.0, 2.0));
    shapes.push_back(std::make_unique<Circle>(3.0));
    shapes.push_back(std::make_unique<Rect>(1.5, 6.0));
    shapes.push_back(std::make_unique<Circle>(1.0));

    for (const auto& shape : shapes) {
        std::cout << shape->describe() << "\n";
    }

    return 0;
}