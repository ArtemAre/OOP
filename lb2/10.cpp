#include <cassert>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class Registry {
public:
    inline static vector<Registry*> items;

    Registry(const string& name = "Unnamed") : name(name) {
        items.push_back(this);
    }

    ~Registry() {
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] == this) {
                items.erase(items.begin() + static_cast<long>(i));
                break;
            }
        }
    }

    static const vector<Registry*>& all() {
        return items;
    }

    static optional<Registry*> find(const string& target_name) {
        for (auto* item : items) {
            if (item != nullptr && item->name == target_name) {
                return item;
            }
        }
        return nullopt;
    }

    static void clear() {
        items.clear();
    }

    string name;
};

void demo() {
    Registry::clear();

    Registry r1("Alpha");
    Registry r2("Beta");
    Registry r3;

    cout << "Registered count: " << Registry::all().size() << "\n";
    for (const Registry* item : Registry::all()) {
        cout << " - " << item->name << "\n";
    }

    auto found = Registry::find("Beta");
    cout << "Find Beta: " << (found.has_value() ? (*found)->name : "not found") << "\n";

    auto missing = Registry::find("Gamma");
    cout << "Find Gamma: " << (missing.has_value() ? (*missing)->name : "not found") << "\n";

    Registry::clear();
    cout << "After clear: " << Registry::all().size() << "\n";
}

void run_tests() {
    Registry::clear();
    assert(Registry::all().empty());
    assert(!Registry::find("First").has_value());

    Registry first("First");
    Registry second("Second");
    assert(Registry::all().size() == 2);

    auto found_first = Registry::find("First");
    assert(found_first.has_value());
    assert(*found_first == &first);
    assert((*found_first)->name == "First");

    auto found_second = Registry::find("Second");
    assert(found_second.has_value());
    assert(*found_second == &second);
    assert(!Registry::find("Other").has_value());

    Registry::clear();
    assert(Registry::all().empty());
    assert(!Registry::find("First").has_value());
}

int main() {
    demo();
    run_tests();
    return 0;
}