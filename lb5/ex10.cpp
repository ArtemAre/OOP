#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Item {
private:
    std::string name_;
    double weight_;

public:
    Item(std::string name, double weight)
        : name_(std::move(name)), weight_(weight) {
        if (name_.empty()) {
            throw std::invalid_argument("Item name cannot be empty");
        }
        if (!std::isfinite(weight_) || weight_ < 0.0) {
            throw std::invalid_argument("Item weight must be a finite non-negative number");
        }
    }

    virtual ~Item() = default;

    const std::string& name() const {
        return name_;
    }

    double weight() const {
        return weight_;
    }

    virtual std::string describe() const {
        return name_ + " (weight: " + std::to_string(weight_) + ")";
    }

    static std::string doc() {
        return "Base class for game inventory items with name and weight.";
    }
};

class Weapon : public Item {
private:
    int damage_;

public:
    Weapon(std::string name, double weight, int damage)
        : Item(std::move(name), weight), damage_(damage) {
        if (damage_ < 0) {
            throw std::invalid_argument("Weapon damage cannot be negative");
        }
    }

    int damage() const {
        return damage_;
    }

    std::string describe() const override {
        return Item::describe() + ", damage: " + std::to_string(damage_);
    }

    static std::string doc() {
        return "Weapon subclass of Item with attack damage.";
    }
};

class Potion : public Item {
private:
    int healing_;

public:
    Potion(std::string name, double weight, int healing)
        : Item(std::move(name), weight), healing_(healing) {
        if (healing_ < 0) {
            throw std::invalid_argument("Potion healing cannot be negative");
        }
    }

    int healing() const {
        return healing_;
    }

    std::string describe() const override {
        return Item::describe() + ", healing: " + std::to_string(healing_);
    }

    static std::string doc() {
        return "Potion subclass of Item with healing power.";
    }
};

class Armor : public Item {
private:
    int defense_;

public:
    Armor(std::string name, double weight, int defense)
        : Item(std::move(name), weight), defense_(defense) {
        if (defense_ < 0) {
            throw std::invalid_argument("Armor defense cannot be negative");
        }
    }

    int defense() const {
        return defense_;
    }

    std::string describe() const override {
        return Item::describe() + ", defense: " + std::to_string(defense_);
    }

    static std::string doc() {
        return "Armor subclass of Item with defense value.";
    }
};

template <typename Target>
bool isinstance(const Item* item) {
    return item != nullptr && dynamic_cast<const Target*>(item) != nullptr;
}

class Inventory {
private:
    std::vector<std::shared_ptr<Item>> items_;

public:
    Inventory() = default;

    void add(std::shared_ptr<Item> item) {
        if (!item) {
            throw std::invalid_argument("Cannot add null item to Inventory");
        }
        items_.push_back(std::move(item));
    }

    std::size_t size() const {
        return items_.size();
    }

    double total_weight() const {
        double total = 0.0;
        for (const auto& item : items_) {
            total += item->weight();
        }
        return total;
    }

    template <typename T>
    std::vector<std::shared_ptr<T>> of_type() const {
        std::vector<std::shared_ptr<T>> matched;
        for (const auto& item : items_) {
            if (isinstance<T>(item.get())) {
                matched.push_back(std::dynamic_pointer_cast<T>(item));
            }
        }
        return matched;
    }

    std::shared_ptr<Weapon> strongest_weapon() const {
        std::shared_ptr<Weapon> best = nullptr;
        for (const auto& item : items_) {
            if (isinstance<Weapon>(item.get())) {
                auto weapon = std::dynamic_pointer_cast<Weapon>(item);
                if (!best || weapon->damage() > best->damage()) {
                    best = weapon;
                }
            }
        }
        return best;
    }

    static std::string doc() {
        return "Inventory container managing Item instances, total weight, type filtering, and strongest weapon lookup.";
    }
};

static void test_inventory_operations() {
    Inventory inv;
    auto dagger = std::make_shared<Weapon>("Iron Dagger", 1.5, 12);
    auto sword = std::make_shared<Weapon>("Claymore", 4.0, 35);
    auto potion = std::make_shared<Potion>("Healing Draught", 0.5, 25);
    auto shield = std::make_shared<Armor>("Oak Shield", 3.0, 15);

    inv.add(dagger);
    inv.add(potion);
    inv.add(sword);
    inv.add(shield);

    assert(inv.size() == 4);
    assert(std::abs(inv.total_weight() - 9.0) < 1e-9);

    const auto weapons = inv.of_type<Weapon>();
    assert(weapons.size() == 2);
    assert(weapons[0]->name() == "Iron Dagger");
    assert(weapons[1]->name() == "Claymore");

    const auto best = inv.strongest_weapon();
    assert(best != nullptr);
    assert(best->name() == "Claymore");
    assert(best->damage() == 35);
}

static void test_dynamic_cast_and_isinstance() {
    std::shared_ptr<Item> w = std::make_shared<Weapon>("Bow", 2.0, 20);
    std::shared_ptr<Item> p = std::make_shared<Potion>("Mana Vial", 0.3, 15);
    std::shared_ptr<Item> a = std::make_shared<Armor>("Leather Vest", 2.5, 8);

    assert(isinstance<Weapon>(w.get()));
    assert(!isinstance<Potion>(w.get()));
    assert(isinstance<Potion>(p.get()));
    assert(isinstance<Armor>(a.get()));
    assert(dynamic_cast<Weapon*>(w.get()) != nullptr);
    assert(dynamic_cast<Armor*>(w.get()) == nullptr);
}

static void test_validation_and_docs() {
    bool bad_weight_threw = false;
    try {
        Potion bad("Bad Potion", -1.0, 10);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_weight_threw = true;
    }
    assert(bad_weight_threw);

    bool bad_damage_threw = false;
    try {
        Weapon bad("Broken Stick", 1.0, -5);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_damage_threw = true;
    }
    assert(bad_damage_threw);

    Inventory empty_inv;
    assert(empty_inv.strongest_weapon() == nullptr);
    assert(std::abs(empty_inv.total_weight() - 0.0) < 1e-9);

    assert(!Item::doc().empty());
    assert(!Weapon::doc().empty());
    assert(!Potion::doc().empty());
    assert(!Armor::doc().empty());
    assert(!Inventory::doc().empty());
}

int main() {
    test_inventory_operations();
    test_dynamic_cast_and_isinstance();
    test_validation_and_docs();
    return 0;
}