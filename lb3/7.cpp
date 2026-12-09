#include <cassert>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

using namespace std;

class Inventory {
public:
    Inventory() = default;

    void add(const string& name, int qty) {
        if (name.empty()) {
            throw invalid_argument("Item name cannot be empty");
        }
        if (qty <= 0) {
            throw invalid_argument("Quantity to add must be positive");
        }
        _stock[name] += qty;
    }

    void remove(const string& name, int qty) {
        if (name.empty()) {
            throw invalid_argument("Item name cannot be empty");
        }
        if (qty <= 0) {
            throw invalid_argument("Quantity to remove must be positive");
        }
        auto it = _stock.find(name);
        if (it == _stock.end() || qty > it->second) {
            throw invalid_argument("Cannot remove more than available in stock");
        }
        it->second -= qty;
    }

    int quantity(const string& name) const {
        auto it = _stock.find(name);
        if (it == _stock.end()) {
            return 0;
        }
        return it->second;
    }

    map<string, int> items() const {
        return _stock;
    }

private:
    map<string, int> _stock;
};

void demo() {
    Inventory inv;
    inv.add("Apples", 15);
    inv.add("Bananas", 8);
    inv.remove("Apples", 5);

    cout << "Apples: " << inv.quantity("Apples")
         << ", Bananas: " << inv.quantity("Bananas")
         << ", Oranges: " << inv.quantity("Oranges") << "\n";

    for (const auto& [k, v] : inv.items()) {
        cout << " - " << k << ": " << v << "\n";
    }
}

void run_tests() {
    Inventory inv;
    assert(inv.quantity("Missing") == 0);
    assert(inv.items().empty());

    inv.add("Book", 10);
    inv.add("Book", 5);
    assert(inv.quantity("Book") == 15);

    inv.remove("Book", 4);
    assert(inv.quantity("Book") == 11);

    map<string, int> snapshot = inv.items();
    snapshot["Book"] = 999;
    assert(inv.quantity("Book") == 11);

    bool threw_over_remove = false;
    try {
        inv.remove("Book", 12);
    } catch (const invalid_argument&) {
        threw_over_remove = true;
    }
    assert(threw_over_remove);
    assert(inv.quantity("Book") == 11);

    bool threw_bad_qty = false;
    try {
        inv.add("Pen", 0);
    } catch (const invalid_argument&) {
        threw_bad_qty = true;
    }
    assert(threw_bad_qty);

    bool threw_empty_name = false;
    try {
        inv.add("", 3);
    } catch (const invalid_argument&) {
        threw_empty_name = true;
    }
    assert(threw_empty_name);
}

int main() {
    demo();
    run_tests();
    return 0;
}