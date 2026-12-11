#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

class OrderLine {
private:
    std::string product_;
    int qty_;
    double unit_price_;

public:
    OrderLine(std::string product, int qty, double unit_price)
        : product_(std::move(product)), qty_(qty), unit_price_(unit_price) {
        if (product_.empty()) {
            throw std::invalid_argument("Product name cannot be empty");
        }
        if (qty_ <= 0) {
            throw std::invalid_argument("Quantity must be positive");
        }
        if (!std::isfinite(unit_price_) || unit_price_ < 0.0) {
            throw std::invalid_argument("Unit price must be non-negative and finite");
        }
    }

    const std::string& product() const {
        return product_;
    }

    int qty() const {
        return qty_;
    }

    double unit_price() const {
        return unit_price_;
    }

    double subtotal() const {
        return static_cast<double>(qty_) * unit_price_;
    }

    std::tuple<std::string, int, double> as_tuple() const {
        return std::make_tuple(product_, qty_, unit_price_);
    }

    static std::string doc() {
        return "OrderLine value object owned by Order via композиція; holds product, qty, and unit_price.";
    }
};

class Order {
private:
    std::string order_id_;
    std::vector<std::unique_ptr<OrderLine>> lines_;

public:
    explicit Order(std::string order_id) : order_id_(std::move(order_id)) {
        if (order_id_.empty()) {
            throw std::invalid_argument("Order id cannot be empty");
        }
    }

    const std::string& order_id() const {
        return order_id_;
    }

    void add(const std::string& product, int qty, double unit_price = 0.0) {
        if (product.empty()) {
            throw std::invalid_argument("Product name cannot be empty");
        }
        if (qty <= 0) {
            throw std::invalid_argument("Quantity must be positive");
        }
        if (!std::isfinite(unit_price) || unit_price < 0.0) {
            throw std::invalid_argument("Unit price must be non-negative and finite");
        }

        for (auto& existing : lines_) {
            if (existing->product() == product) {
                const double effective_price = (existing->unit_price() > 0.0) ? existing->unit_price() : unit_price;
                existing = std::make_unique<OrderLine>(product, existing->qty() + qty, effective_price);
                return;
            }
        }

        lines_.push_back(std::make_unique<OrderLine>(product, qty, unit_price));
    }

    double total() const {
        double sum = 0.0;
        for (const auto& line : lines_) {
            sum += line->subtotal();
        }
        return sum;
    }

    std::vector<std::tuple<std::string, int, double>> lines() const {
        std::vector<std::tuple<std::string, int, double>> snapshot;
        snapshot.reserve(lines_.size());
        for (const auto& line : lines_) {
            snapshot.push_back(line->as_tuple());
        }
        return snapshot;
    }

    std::size_t line_count() const {
        return lines_.size();
    }

    static std::string doc() {
        return "Order creates and owns OrderLine objects via композиція, merges duplicate products, and exposes read-only tuple snapshots.";
    }
};

static void test_order_composition_and_docstrings() {
    assert(Order::doc().find("композиція") != std::string::npos);
    assert(OrderLine::doc().find("композиція") != std::string::npos);

    Order order("ORD-1");
    order.add("Book", 2, 15.0);
    order.add("Pen", 3, 2.5);

    assert(order.line_count() == 2);
    assert(std::abs(order.total() - 37.5) < 1e-9);
}

static void test_merge_duplicates_and_readonly_snapshot() {
    Order order("ORD-2");
    order.add("Notebook", 1, 10.0);
    order.add("Pencil", 4, 1.5);
    order.add("Notebook", 2, 10.0);

    assert(order.line_count() == 2);
    assert(std::abs(order.total() - 36.0) < 1e-9);

    auto snapshot = order.lines();
    assert(snapshot.size() == 2);
    assert(std::get<0>(snapshot[0]) == "Notebook");
    assert(std::get<1>(snapshot[0]) == 3);
    assert(std::get<2>(snapshot[0]) == 10.0);

    std::get<1>(snapshot[0]) = 999;
    const auto fresh_snapshot = order.lines();
    assert(std::get<1>(fresh_snapshot[0]) == 3);
}

static void test_order_validation_errors() {
    Order order("ORD-3");

    bool bad_qty_threw = false;
    try {
        order.add("Item", 0, 5.0);
    } catch (const std::invalid_argument&) {
        bad_qty_threw = true;
    }
    assert(bad_qty_threw);

    bool empty_product_threw = false;
    try {
        order.add("", 1, 5.0);
    } catch (const std::invalid_argument&) {
        empty_product_threw = true;
    }
    assert(empty_product_threw);

    bool empty_order_threw = false;
    try {
        Order bad("");
        (void)bad;
    } catch (const std::invalid_argument&) {
        empty_order_threw = true;
    }
    assert(empty_order_threw);
}

int main() {
    test_order_composition_and_docstrings();
    test_merge_duplicates_and_readonly_snapshot();
    test_order_validation_errors();

    Order order("ORD-777");
    order.add("Buckwheat", 2, 45.0);
    order.add("Chicken Liver", 1, 90.0);
    order.add("Buckwheat", 3, 45.0);

    std::cout << "Order " << order.order_id() << " total: " << order.total() << "\n";
    for (const auto& tup : order.lines()) {
        std::cout << "  (" << std::get<0>(tup)
                  << ", qty=" << std::get<1>(tup)
                  << ", price=" << std::get<2>(tup) << ")\n";
    }

    return 0;
}