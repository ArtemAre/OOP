#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;


class Pizza {
public:

    Pizza(size_t size = 30, const vector<string>& toppings = {})
        : size(size), toppings(toppings) {
        
    }

    Pizza& add(const string& topping) {
        toppings.push_back(topping);
        return *this;
    }


    double price() const {
        return base_price_for_size(size) + 10.0 * static_cast<double>(toppings.size());
    }


    static double base_price_for_size(int size) {
        if (size <= 25) {
            return 120.0;
        }
        if (size <= 30) {
            return 150.0;
        }
        if (size <= 40) {
            return 200.0;
        }
        return 200.0 + (size - 40) * 5.0;
    }

    size_t size;
    vector<string> toppings;
};

void demo() {
    Pizza p1;
    p1.add("cheese").add("bacon").add("olives");

    Pizza p2(40);
    p2.add("mushrooms").add("corn");

    Pizza p3(25, {"ham"});
    p3.add("pineapple");

    cout << "p1 (size " << p1.size << ", toppings " << p1.toppings.size() << "): " << p1.price() << "\n";
    cout << "p2 (size " << p2.size << ", toppings " << p2.toppings.size() << "): " << p2.price() << "\n";
    cout << "p3 (size " << p3.size << ", toppings " << p3.toppings.size() << "): " << p3.price() << "\n";
}

void run_tests() {
    Pizza def;
    assert(def.size == 30);
    assert(def.toppings.empty());
    assert(def.price() == 150.0);

    def.add("pepperoni").add("cheese");
    assert(def.toppings.size() == 2);
    assert(def.price() == 170.0);

    Pizza first(30);
    Pizza second(30);
    first.add("salami");
    assert(first.toppings.size() == 1);
    assert(second.toppings.empty());
    assert(first.price() == 160.0);
    assert(second.price() == 150.0);

    bool threw = false;
    try {
        Pizza bad(0);
    } catch (const invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    demo();
    run_tests();
    return 0;
}