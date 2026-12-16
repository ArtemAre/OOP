#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <utility>
class Component {
protected: Component() = default;public:
virtual ~Component() = default;
    static std::string doc() { return "Component via композиція.";}};
class Health : public Component {
    int hp_, max_;public:
    explicit Health(int m) : hp_(m), max_(m) {
        if (m <= 0) throw std::invalid_argument("Bad hp");}
    int current() const { return hp_; }
    bool alive() const { return hp_ > 0; }
    void hit(int d) {
        if (d < 0) throw std::invalid_argument("Neg dmg");
        hp_ = (d >= hp_) ? 0 : (hp_ - d);}
    static std::string doc() { return "Health via композиція."; }};
class Mover : public Component {
    double spd_, x_ = 0.0, y_ = 0.0;
public:explicit Mover(double s) : spd_(s) {
        if (s <= 0.0) throw std::invalid_argument("Bad spd");}
    double x() const { return x_; }
    double y() const { return y_; }
    void step(double dx, double dy) { x_ += dx; y_ += dy; }
    static std::string doc() { return"Mover via композиція.";}};
class Attacker : public Component {
    int dmg_;public:
    explicit Attacker(int d) : dmg_(d) {
        if (d <= 0) throw std::invalid_argument("Bad dmg");}
    int dmg() const { return dmg_; }
    static std::string doc() { return "Attacker via композиція."; }};
class Entity {std::string n_;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> c_;
    template <typename C> static std::type_index key() {
        static_assert(std::is_base_of_v<Component, C>);
        return std::type_index(typeid(C));}public:
    explicit Entity(std::string n) : n_(std::move(n)) {
        if (n_.empty())throw std::invalid_argument("Empty name");}
    const std::string& name() const { return n_; }
    template <typename C, typename... A> C& add(A&&... a) {
        auto k = key<C>();
        if (c_.count(k)) throw std::logic_error("Dup comp");
        auto p = std::make_unique<C>(std::forward<A>(a)...);
        C& r = *p; c_.emplace(k, std::move(p)); return r;}
    template <typename C> bool has()const{ return c_.count(key<C>()) > 0;}
    template <typename C> C* get() {auto it = c_.find(key<C>());
        if (it == c_.end()) return nullptr;
        return static_cast<C*>(it->second.get());}
    template <typename C> const C* get() const {
        auto it = c_.find(key<C>());
        if (it == c_.end()) return nullptr;
        return static_cast<const C*>(it->second.get());}
    std::size_t count() const { return c_.size(); }
    static std::string doc() { return "Entity via композиція."; }};
class Orc : public Entity {public:
    Orc(std::string n, int hp, double s, int d) : Entity(std::move(n)) {
        add<Health>(hp); add<Mover>(s); add<Attacker>(d);}
    static std::string doc() { return "Orc via композиція."; }};
class Tower : public Entity {public:
    Tower(std::string n, int hp, int d) : Entity(std::move(n)) {
        add<Health>(hp); add<Attacker>(d);}
    static std::string doc() { return "Tower via композиція."; }};
class Rock : public Entity {public:
    explicit Rock(std::string n, int hp) : Entity(std::move(n)) {
        add<Health>(hp);}
    static std::string doc() { return "Rock via композиція."; }};
static int attack(const Entity& a, Entity& b) {
    const auto* atk = a.get<Attacker>();
    auto* hp = b.get<Health>();
    if (!atk || !hp) throw std::logic_error("Missing comp");
    hp->hit(atk->dmg());return hp->current();}
static void test_arch() {
    assert(Entity::doc().find("композиція") != std::string::npos);
    assert(Orc::doc().find("композиція") != std::string::npos);
    assert(Tower::doc().find("композиція") != std::string::npos);
    assert(Rock::doc().find("композиція") != std::string::npos);
    Orc o("Grom", 100, 5.0, 20); Tower t("T", 200, 30); Rock r("R", 50);
    assert(o.count() == 3 && t.count() == 2 && r.count() == 1);}
static void test_atk() {
    Orc o("Thrall", 100, 5.0, 25); Rock r("Stone", 40);
    assert(attack(o, r) == 15 && attack(o, r) == 0);
    assert(!r.get<Health>()->alive());}
static void test_err() {
    Rock r("R", 50); Tower t("T", 100, 20); Entity g("G");
    bool e1 = false, e2 = false;
    try { (void)attack(r, t); } catch (const std::logic_error&) { e1 =true;}
    try { (void)attack(t, g); } catch (const std::logic_error&) { e2 =true;}
    assert(e1 && e2);}
int main() {
    test_arch(); test_atk(); test_err();
    Orc raider("Azog", 140, 7.0, 35); Rock rock("Basalt", 90);
    raider.get<Mover>()->step(12.0, 4.0);
    std::cout << raider.name() << " " << attack(raider, rock) << "\n";}