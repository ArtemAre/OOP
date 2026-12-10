#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class Shape {
private:
    std::string label_;

public:
    explicit Shape(std::string label = "Shape") : label_(std::move(label)) {
        if (label_.empty()) {
            throw std::invalid_argument("Shape label cannot be empty");
        }
    }

    virtual ~Shape() = default;

    const std::string& label() const {
        return label_;
    }

    virtual double area() const = 0;

    virtual std::string describe() const {
        return "Shape(" + label_ + ")";
    }

    static std::string doc() {
        return "Base class representing a geometric shape with a label and area() method.";
    }
};

class Rectangle : public Shape {
private:
    double width_;
    double height_;

public:
    Rectangle(double width, double height, std::string label = "Rectangle")
        : Shape(std::move(label)), width_(width), height_(height) {
        if (!std::isfinite(width_) || width_ <= 0.0) {
            throw std::invalid_argument("Width must be a positive finite number");
        }
        if (!std::isfinite(height_) || height_ <= 0.0) {
            throw std::invalid_argument("Height must be a positive finite number");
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

    std::string describe() const override {
        return Shape::describe() + " -> w=" + std::to_string(width_) + ", h=" + std::to_string(height_);
    }

    static std::string doc() {
        return "Rectangle subclass of Shape with width, height, and area computation.";
    }
};

class Square : public Rectangle {
public:
    explicit Square(double side, std::string label = "Square")
        : Rectangle(side, side, std::move(label)) {}

    double side() const {
        return width();
    }

    std::string describe() const override {
        return Rectangle::describe() + " [square]";
    }

    static std::string doc() {
        return "Square subclass of Rectangle constructed with equal width and height.";
    }
};

static void test_areas_and_inheritance() {
    const Rectangle rect(4.0, 6.0);
    const Square sq(5.0);

    assert(std::abs(rect.area() - 24.0) < 1e-9);
    assert(std::abs(sq.area() - 25.0) < 1e-9);
    assert(std::abs(sq.side() - 5.0) < 1e-9);
    assert(std::abs(sq.width() - 5.0) < 1e-9);
    assert(std::abs(sq.height() - 5.0) < 1e-9);
}

static void test_dynamic_cast_and_polymorphism() {
    std::unique_ptr<Shape> s1 = std::make_unique<Rectangle>(3.0, 7.0);
    std::unique_ptr<Shape> s2 = std::make_unique<Square>(4.0);

    assert(dynamic_cast<Rectangle*>(s1.get()) != nullptr);
    assert(dynamic_cast<Square*>(s1.get()) == nullptr);
    assert(dynamic_cast<Square*>(s2.get()) != nullptr);
    assert(dynamic_cast<Rectangle*>(s2.get()) != nullptr);

    assert(std::abs(s1->area() - 21.0) < 1e-9);
    assert(std::abs(s2->area() - 16.0) < 1e-9);
}

static void test_validation_and_docs() {
    bool bad_rect_threw = false;
    try {
        Rectangle bad(0.0, 5.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_rect_threw = true;
    }
    assert(bad_rect_threw);

    bool bad_square_threw = false;
    try {
        Square bad(-3.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_square_threw = true;
    }
    assert(bad_square_threw);

    assert(!Shape::doc().empty());
    assert(!Rectangle::doc().empty());
    assert(!Square::doc().empty());
}

int main() {
    test_areas_and_inheritance();
    test_dynamic_cast_and_polymorphism();
    test_validation_and_docs();
    return 0;
}