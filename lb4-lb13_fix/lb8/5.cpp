#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
class OrderLine {
    std::string prod_; int qty_; double price_;
    static void check(const std::string& p, int q, double u) {
        if (p.empty() || q <= 0 || !std::isfinite(u) || u < 0.0)
            throw std::invalid_argument("Bad line");
    }
public:
    OrderLine(std::string p, int q, double u)
        : prod_(std::move(p)), qty_(q), price_(u) {
        check(prod_, qty_, price_);
    }
    const std::string& product() const { return prod_; }
    int qty() const { return qty_; }
    double price() const { return price_; }
    double sub() const { return static_cast<double>(qty_) * price_; }
    auto tup() const { return std::make_tuple(prod_, qty_, price_); }
    static std::string doc() { return "OrderLine via композиція."; }
};
class Order {
    std::string id_;
    std::vector<std::unique_ptr<OrderLine>> lines_;
public:
    explicit Order(std::string id) : id_(std::move(id)) {
        if (id_.empty()) throw std::invalid_argument("Empty id");
    }
    const std::string& id() const { return id_; }
    void add(const std::string& p, int q, double u = 0.0) {
        OrderLine tmp(p, q, u);
        for (auto& ln : lines_) {
            if (ln->product() == p) {
                double pr = (ln->price() > 0.0) ? ln->price() : u;
                ln = std::make_unique<OrderLine>(p, ln->qty() + q, pr);
                return;
            }
        }
        lines_.push_back(std::make_unique<OrderLine>(p, q, u));
    }
    double total() const {
        double s = 0.0;
        for (const auto& ln : lines_) s += ln->sub();
        return s;
    }
    auto lines() const {
        std::vector<std::tuple<std::string, int, double>> out;
        out.reserve(lines_.size());
        for (const auto& ln : lines_) out.push_back(ln->tup());
        return out;
    }
    std::size_t count() const { return lines_.size(); }
    static std::string doc() { return "Order via композиція."; }
};
static void test_comp() {
    assert(Order::doc().find("композиція") != std::string::npos);
    assert(OrderLine::doc().find("композиція") != std::string::npos);
    Order o("ORD-1"); o.add("Book", 2, 15.0); o.add("Pen", 3, 2.5);
    assert(o.count() == 2 && std::abs(o.total() - 37.5) < 1e-9);
}
static void test_merge_snap() {
    Order o("ORD-2");
    o.add("Pad", 1, 10.0); o.add("Pen", 4, 1.5); o.add("Pad", 2, 10.0);
    assert(o.count() == 2 && std::abs(o.total() - 36.0) < 1e-9);
    auto snap = o.lines();
    assert(std::get<1>(snap[0]) == 3);
    std::get<1>(snap[0]) = 99;
    assert(std::get<1>(o.lines()[0]) == 3);
}
static void test_err() {
    Order o("ORD-3");
    bool e1 = false, e2 = false, e3 = false;
    try { o.add("X", 0, 5.0); }
    catch (const std::invalid_argument&) { e1 = true; }
    try { o.add("", 1, 5.0); }
    catch (const std::invalid_argument&) { e2 = true; }
    try { Order bad(""); (void)bad; }
    catch (const std::invalid_argument&) { e3 = true; }
    assert(e1 && e2 && e3);
}
int main() {
    test_comp(); test_merge_snap(); test_err();
    Order o("ORD-777");
    o.add("Buckwheat", 2, 45.0); o.add("Liver", 1, 90.0);
    o.add("Buckwheat", 3, 45.0);
    std::cout << o.id() << " " << o.total() << "\n";
    return 0;
}