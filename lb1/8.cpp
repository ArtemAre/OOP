#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

class Product {
public:
    Product(const std::string& name, double price, double discount = 0.0)
        : name_(name), price_(price), discount_(0.0) {
        if (price_ < 0.0) {
            throw std::invalid_argument("Price must be non-negative");
        }
        set_discount(discount);
    }

    void set_discount(double p) {
        if (p < 0.0 || p > 100.0) {
            throw std::invalid_argument("Discount must be in range [0, 100]");
        }
        discount_ = p;
    }

    double final_price() const {
        return price_ * (1.0 - discount_ / 100.0);
    }

    double total(int qty) const {
        if (qty < 0) {
            throw std::invalid_argument("Quantity must be non-negative");
        }
        return final_price() * static_cast<double>(qty);
    }

    const std::string& name() const {
        return name_;
    }

    double price() const {
        return price_;
    }

    double discount() const {
        return discount_;
    }

private:
    std::string name_;
    double price_;
    double discount_;
};

void demo() {
    Product p1("SSD 1TB", 2400.0);
    Product p2("Mechanical Keyboard", 3500.0, 15.0);
    Product p3("USB-C Cable", 400.0, 50.0);

    p1.set_discount(10.0);
    p2.set_discount(20.0);

    std::cout << p1.name() << ": base=" << p1.price()
              << " disc=" << p1.discount() << "%"
              << " final=" << p1.final_price()
              << " total(2)=" << p1.total(2) << "\n";

    std::cout << p2.name() << ": base=" << p2.price()
              << " disc=" << p2.discount() << "%"
              << " final=" << p2.final_price()
              << " total(3)=" << p2.total(3) << "\n";

    std::cout << p3.name() << ": base=" << p3.price()
              << " disc=" << p3.discount() << "%"
              << " final=" << p3.final_price()
              << " total(5)=" << p3.total(5) << "\n";
}

void run_tests() {
    Product item("Mouse", 1000.0);
    assert(std::fabs(item.discount() - 0.0) < 1e-9);
    assert(std::fabs(item.final_price() - 1000.0) < 1e-9);
    assert(std::fabs(item.total(3) - 3000.0) < 1e-9);

    item.set_discount(25.0);
    assert(std::fabs(item.final_price() - 750.0) < 1e-9);
    assert(std::fabs(item.total(4) - 3000.0) < 1e-9);

    item.set_discount(100.0);
    assert(std::fabs(item.final_price() - 0.0) < 1e-9);
    assert(std::fabs(item.total(10) - 0.0) < 1e-9);

    Product first("A", 500.0, 10.0);
    Product second("B", 500.0, 10.0);
    first.set_discount(50.0);
    assert(std::fabs(first.final_price() - 250.0) < 1e-9);
    assert(std::fabs(second.final_price() - 450.0) < 1e-9);

    bool threw = false;
    try {
        item.set_discount(150.0);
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