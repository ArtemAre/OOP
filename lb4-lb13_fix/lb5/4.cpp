#include <cassert>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

static void check_pos(double v, const char* msg) {
    if (!std::isfinite(v) || v <= 0.0) throw std::invalid_argument(msg);
}

class Shape {
    std::string label_;

public:
    explicit Shape(std::string label = "Shape") : label_(std::move(label)) {
        if (label_.empty()) throw std::invalid_argument("Empty label");
    }
    virtual ~Shape() = default;
    const std::string& label() const { return label_; }
    virtual double area() const = 0;
    virtual std::string describe() const { return "Shape(" + label_ + ")"; }
    static std::string doc() { return "Base shape with label and area()."; }
};

class Rectangle : public Shape {
    double w_, h_;

public:
    Rectangle(double w, double h, std::string label = "Rectangle")
        : Shape(std::move(label)), w_(w), h_(h) {
        check_pos(w_, "Invalid width");
        check_pos(h_, "Invalid height");
    }
    double width() const { return w_; }
    double height() const { return h_; }
    double area() const override { return w_ * h_; }
    std::string describe() const override {
        return Shape::describe() + " -> w=" + std::to_string(w_) +
               ", h=" + std::to_string(h_);
    }
    static std::string doc() { return "Rectangle subclass of Shape."; }
};

class Square : public Rectangle {
public:
    explicit Square(double side, std::string label = "Square")
        : Rectangle(side, side, std::move(label)) {}
    double side() const { return width(); }
    std::string describe() const override {
        return Rectangle::describe() + " [square]";
    }
    static std::string doc() { return "Square subclass of Rectangle."; }
};

static void test_shapes_and_cast() {
    const Rectangle rect(4.0, 6.0);
    const Square sq(5.0);
    assert(std::abs(rect.area() - 24.0) < 1e-9);
    assert(std::abs(sq.area() - 25.0) < 1e-9 && std::abs(sq.side() - 5.0) < 1e-9);
    assert(std::abs(sq.width() - 5.0) < 1e-9 && std::abs(sq.height() - 5.0) < 1e-9);

    std::unique_ptr<Shape> s1 = std::make_unique<Rectangle>(3.0, 7.0);
    std::unique_ptr<Shape> s2 = std::make_unique<Square>(4.0);
    assert(dynamic_cast<Rectangle*>(s1.get()) != nullptr);
    assert(dynamic_cast<Square*>(s1.get()) == nullptr);
    assert(dynamic_cast<Square*>(s2.get()) != nullptr);
    assert(dynamic_cast<Rectangle*>(s2.get()) != nullptr);
    assert(std::abs(s1->area() - 21.0) < 1e-9 && std::abs(s2->area() - 16.0) < 1e-9);
}

static void test_shape_errors_and_docs() {
    bool e1 = false, e2 = false;
    try { Rectangle bad(0.0, 5.0); (void)bad; }
    catch (const std::invalid_argument&) { e1 = true; }
    try { Square bad(-3.0); (void)bad; }
    catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2);
    assert(!Shape::doc().empty() && !Rectangle::doc().empty() && !Square::doc().empty());
}

int main() {
    test_shapes_and_cast();
    test_shape_errors_and_docs();
    return 0;
}