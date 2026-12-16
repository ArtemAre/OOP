#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#ifndef M_PI
#define M_PI 3.14159
#endif
using namespace std;
static void chk_pos(double v, const char* m) {
    if (!isfinite(v) || v <= 0.0) throw invalid_argument(m);}
class Shape {public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    static string doc() { return "Abstract base shape."; }};
class Circle : public Shape {double r_;public:
    explicit Circle(double r) : r_(r) { chk_pos(r_, "Bad radius"); }
    double radius() const { return r_; }
    double area() const override { return static_cast<double>(M_PI) * r_ * r_; }
    double perimeter() const override { return 2.0 * static_cast<double>(M_PI) * r_; }
    static string doc() { return "Circle shape with radius r."; }
};
class Rectangle : public Shape {double w_, h_;public:
    Rectangle(double w, double h) : w_(w), h_(h) {
        chk_pos(w_, "Bad width"); chk_pos(h_, "Bad height");
    }
    double width() const { return w_; }
    double height() const { return h_; }
    double area() const override { return w_ * h_; }
    double perimeter() const override { return 2.0 * (w_ + h_); }
    static string doc() { return "Rectangle shape with width and height."; }
};
class Triangle : public Shape {
    double a_, b_, c_;
public:
    Triangle(double a, double b, double c) : a_(a), b_(b), c_(c) {
        chk_pos(a_, "Bad side a"); chk_pos(b_, "Bad side b"); chk_pos(c_, "Bad side c");
        if (a_ + b_ <= c_ || a_ + c_ <= b_ || b_ + c_ <= a_)
            throw invalid_argument("Triangle inequality violated");
    }
    double area() const override {
        const double s = perimeter() / 2.0;
        return sqrt(s * (s - a_) * (s - b_) * (s - c_));
    }
    double perimeter() const override { return a_ + b_ + c_; }
    static string doc() { return "Triangle shape with sides a, b, c."; }
};
static string total_area_doc() { return "Sum of shape areas."; }
static double total_area(const vector<const Shape*>& ss) {
    double sum = 0.0;
    for (const Shape* s : ss) if (s) sum += s->area();
    return sum;}
static string largest_doc() { return "Largest shape by area."; }
static const Shape* largest(const vector<const Shape*>& ss) {
    const Shape* best = nullptr;
    for (const Shape* s : ss) if (s && (!best || s->area() > best->area())) best = s;
    return best;}
static string sort_by_area_doc() { return "Sort shapes by area."; }
static vector<const Shape*> sort_by_area(const vector<const Shape*>& ss) {
    vector<const Shape*> out;
    for (const Shape* s : ss) if (s) out.push_back(s);
    stable_sort(out.begin(), out.end(), [](const Shape* l, const Shape* r) {
        return l->area() < r->area();});return out;}
static void test_shapes() {
    const Circle c(2.0); const Rectangle r(3.0, 4.0); const Triangle t(3.0, 4.0, 5.0);
    assert(abs(r.area() - 12.0) < 1e-9 && abs(r.perimeter() - 14.0) < 1e-9);
    assert(abs(t.area() - 6.0) < 1e-9 && abs(t.perimeter() - 12.0) < 1e-9);
    assert(abs(c.perimeter() - 4.0 * static_cast<double>(M_PI)) < 1e-9);
    const vector<const Shape*> list{&c, &r, &t};
    assert(abs(total_area(list) - (4.0 * static_cast<double>(M_PI) + 18.0)) < 1e-9);
    const Rectangle sm(2.0, 2.0); const Triangle md(3.0, 4.0, 5.0); const Circle lg(3.0);
    const vector<const Shape*> mix{&lg, &sm, &md};
    assert(largest(mix) == &lg && largest({}) == nullptr);
    const auto srt = sort_by_area(mix);
    assert(srt.size() == 3 && srt[0] == &sm && srt[1] == &md && srt[2] == &lg);}
static void test_shape_err_and_docs() {
    bool e1 = false, e2 = false;
    try { Circle b(0.0); (void)b; } catch (...) { e1 = true; }
    try { Triangle b(1.0, 2.0, 10.0); (void)b; } catch (...) { e2 = true; }
    assert(e1 && e2 && !Shape::doc().empty() && !Circle::doc().empty());
    assert(!Rectangle::doc().empty() && !Triangle::doc().empty());
    assert(!total_area_doc().empty() && !largest_doc().empty() && !sort_by_area_doc().empty());
}
int main() {
    test_shapes(); test_shape_err_and_docs();
    vector<unique_ptr<Shape>> owned;
    owned.push_back(make_unique<Circle>(2.5));
    owned.push_back(make_unique<Rectangle>(2.0, 5.0));
    owned.push_back(make_unique<Triangle>(5.0, 5.0, 6.0));
    vector<const Shape*> views;
    for (const auto& it : owned) views.push_back(it.get());
    for (const Shape* s : sort_by_area(views))
        cout << "area=" << s->area() << ", perimeter=" << s->perimeter() << "\n";
    cout << "total_area=" << total_area(views) << "\n";
    if (const Shape* top = largest(views)) cout << "largest_area=" << top->area() << "\n";
}