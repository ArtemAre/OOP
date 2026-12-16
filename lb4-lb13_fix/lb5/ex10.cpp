#include <cassert>
#include <cmath>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
static void chk_nonneg(double v, const char* m) {
    if (!std::isfinite(v) || v < 0.0) throw std::invalid_argument(m);}
class Item {std::string name_;double weight_;
public:
    Item(std::string n, double w) : name_(std::move(n)), weight_(w) {
        if (name_.empty()) throw std::invalid_argument("Empty name");
        chk_nonneg(weight_, "Bad weight");}
    virtual ~Item() = default;
    const std::string& name() const { return name_; }
    double weight() const { return weight_; }
    virtual std::string describe() const {
        return name_ + " (weight: " + std::to_string(weight_) + ")";}
    static std::string doc() { return "Base inventory item class."; }};
class Weapon : public Item {
    int dmg_;
public:
    Weapon(std::string n, double w, int d) : Item(std::move(n), w), dmg_(d) {
        if (dmg_ < 0) throw std::invalid_argument("Bad damage");}
    int damage() const { return dmg_; }
    std::string describe() const override {
        return Item::describe() + ", damage: " + std::to_string(dmg_);}
    static std::string doc() { return "Weapon item subclass."; }};
class Potion : public Item {
    int heal_;
public:
    Potion(std::string n, double w, int h) : Item(std::move(n), w), heal_(h) {
        if (heal_ < 0) throw std::invalid_argument("Bad healing");}
    int healing() const { return heal_; }
    std::string describe() const override {
        return Item::describe() + ", healing: " + std::to_string(heal_);}
    static std::string doc() { return "Potion item subclass."; }};
class Armor : public Item {int def_;public:
    Armor(std::string n, double w, int d) : Item(std::move(n), w), def_(d) {
        if (def_ < 0) throw std::invalid_argument("Bad defense");}
    int defense() const { return def_; }
    std::string describe() const override {
        return Item::describe() + ", defense: " + std::to_string(def_);}
    static std::string doc() { return "Armor item subclass."; }};
template <typename T> bool isinstance(const Item* p) {
    return p != nullptr && dynamic_cast<const T*>(p) != nullptr;}
class Inventory {
    std::vector<std::shared_ptr<Item>> items_;
public:Inventory() = default;
    void add(std::shared_ptr<Item> it) {
        if (!it) throw std::invalid_argument("Null item");items_.push_back(std::move(it));}
    std::size_t size() const { return items_.size(); }
    double total_weight()const{double s = 0.0;
        for (const auto& it : items_) s += it->weight();
        return s;}
    template <typename T> std::vector<std::shared_ptr<T>> of_type() const {
        std::vector<std::shared_ptr<T>> out;
        for (const auto& it : items_) {
            if (isinstance<T>(it.get()))
                out.push_back(std::dynamic_pointer_cast<T>(it));}
        return out;}
    std::shared_ptr<Weapon> strongest_weapon() const {
        std::shared_ptr<Weapon> best;
        for (const auto& w : of_type<Weapon>()) {
            if (!best || w->damage() > best->damage()) best = w;}
    return best; }
    static std::string doc() { return "Inventory container for items."; }
};
static void test_inv() {
    Inventory inv;
    auto dag = std::make_shared<Weapon>("Iron Dagger", 1.5, 12);
    auto swd = std::make_shared<Weapon>("Claymore", 4.0, 35);
    auto pot = std::make_shared<Potion>("Healing Draught", 0.5, 25);
    auto shd = std::make_shared<Armor>("Oak Shield", 3.0, 15);
    inv.add(dag); inv.add(pot); inv.add(swd); inv.add(shd);
    assert(inv.size() == 4 && std::abs(inv.total_weight() - 9.0) < 1e-9);
    const auto ws = inv.of_type<Weapon>();
    assert(ws.size() == 2 && ws[0]->name() == "Iron Dagger");
    assert(ws[1]->name() == "Claymore" && inv.strongest_weapon() == swd);
    assert(inv.strongest_weapon()->damage() == 35);
    std::shared_ptr<Item> w = std::make_shared<Weapon>("Bow", 2.0, 20);
    std::shared_ptr<Item> p = std::make_shared<Potion>("Mana Vial", 0.3, 15);
    std::shared_ptr<Item> a = std::make_shared<Armor>("Leather Vest", 2.5, 8);
    assert(isinstance<Weapon>(w.get()) && !isinstance<Potion>(w.get()));
    assert(isinstance<Potion>(p.get()) && isinstance<Armor>(a.get()));
    assert(dynamic_cast<Weapon*>(w.get()) && !dynamic_cast<Armor*>(w.get()));
}
static void test_inv_err() {
    bool e1 = false, e2 = false;
    try { Potion b("Bad", -1.0, 10); (void)b; } catch (...) { e1 = true; }
    try { Weapon b("Stick", 1.0, -5); (void)b; } catch (...) { e2 = true; }
    Inventory empty;
    assert(e1 && e2 && empty.strongest_weapon() == nullptr);
    assert(std::abs(empty.total_weight()) < 1e-9);
    assert(!Item::doc().empty() && !Weapon::doc().empty());
    assert(!Potion::doc().empty() && !Armor::doc().empty() && !Inventory::doc().empty());
}
int main() { test_inv(); test_inv_err(); return 0; }