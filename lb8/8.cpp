#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

class Component {
protected:
    Component() = default;

public:
    virtual ~Component() = default;

    static std::string doc() {
        return "Base component owned by Entity via композиція.";
    }
};

class Health : public Component {
private:
    int current_;
    int max_;

public:
    explicit Health(int max_hp) : current_(max_hp), max_(max_hp) {
        if (max_hp <= 0) {
            throw std::invalid_argument("Max health must be positive");
        }
    }

    int current() const {
        return current_;
    }

    int max() const {
        return max_;
    }

    bool is_alive() const {
        return current_ > 0;
    }

    void take_damage(int amount) {
        if (amount < 0) {
            throw std::invalid_argument("Damage amount cannot be negative");
        }
        current_ = (amount >= current_) ? 0 : (current_ - amount);
    }

    static std::string doc() {
        return "Health component owned by Entity via композиція; tracks current and max hit points.";
    }
};

class Mover : public Component {
private:
    double speed_;
    double x_ = 0.0;
    double y_ = 0.0;

public:
    explicit Mover(double speed) : speed_(speed) {
        if (speed_ <= 0.0) {
            throw std::invalid_argument("Movement speed must be positive");
        }
    }

    double speed() const {
        return speed_;
    }

    double x() const {
        return x_;
    }

    double y() const {
        return y_;
    }

    void move_by(double dx, double dy) {
        x_ += dx;
        y_ += dy;
    }

    static std::string doc() {
        return "Mover component owned by Entity via композиція; tracks speed and 2D position.";
    }
};

class Attacker : public Component {
private:
    int damage_;

public:
    explicit Attacker(int damage) : damage_(damage) {
        if (damage_ <= 0) {
            throw std::invalid_argument("Attack damage must be positive");
        }
    }

    int damage() const {
        return damage_;
    }

    static std::string doc() {
        return "Attacker component owned by Entity via композиція; defines outgoing damage.";
    }
};

class Entity {
private:
    std::string name_;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> components_;

public:
    explicit Entity(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("Entity name cannot be empty");
        }
    }

    const std::string& name() const {
        return name_;
    }

    template <typename Comp, typename... Args>
    Comp& add_component(Args&&... args) {
        static_assert(std::is_base_of_v<Component, Comp>, "Comp must inherit from Component");
        const std::type_index key(typeid(Comp));
        if (components_.find(key) != components_.end()) {
            throw std::logic_error("Component already attached to Entity");
        }
        auto ptr = std::make_unique<Comp>(std::forward<Args>(args)...);
        Comp& ref = *ptr;
        components_.emplace(key, std::move(ptr));
        return ref;
    }

    template <typename Comp>
    bool has_component() const {
        static_assert(std::is_base_of_v<Component, Comp>, "Comp must inherit from Component");
        return components_.find(std::type_index(typeid(Comp))) != components_.end();
    }

    template <typename Comp>
    Comp* get_component() {
        static_assert(std::is_base_of_v<Component, Comp>, "Comp must inherit from Component");
        const auto it = components_.find(std::type_index(typeid(Comp)));
        if (it == components_.end()) {
            return nullptr;
        }
        return static_cast<Comp*>(it->second.get());
    }

    template <typename Comp>
    const Comp* get_component() const {
        static_assert(std::is_base_of_v<Component, Comp>, "Comp must inherit from Component");
        const auto it = components_.find(std::type_index(typeid(Comp)));
        if (it == components_.end()) {
            return nullptr;
        }
        return static_cast<const Comp*>(it->second.get());
    }

    std::size_t component_count() const {
        return components_.size();
    }

    static std::string doc() {
        return "Entity owns its attached Component objects via композиція and prevents external mutation of internal storage.";
    }
};

class Orc : public Entity {
public:
    Orc(std::string name, int max_hp, double speed, int damage)
        : Entity(std::move(name)) {
        add_component<Health>(max_hp);
        add_component<Mover>(speed);
        add_component<Attacker>(damage);
    }

    static std::string doc() {
        return "Orc archetype built via композиція with Health, Mover, and Attacker components.";
    }
};

class Tower : public Entity {
public:
    Tower(std::string name, int max_hp, int damage)
        : Entity(std::move(name)) {
        add_component<Health>(max_hp);
        add_component<Attacker>(damage);
    }

    static std::string doc() {
        return "Tower archetype built via композиція with Health and Attacker components (stationary).";
    }
};

class Rock : public Entity {
public:
    Rock(std::string name, int max_hp)
        : Entity(std::move(name)) {
        add_component<Health>(max_hp);
    }

    static std::string doc() {
        return "Rock archetype built via композиція with only a Health component.";
    }
};

static std::string attack_doc() {
    return "Executes an attack from entity a to entity b only if a has Attacker and b has Health; throws std::logic_error otherwise.";
}

static int attack(const Entity& attacker_entity, Entity& target_entity) {
    const Attacker* atk = attacker_entity.get_component<Attacker>();
    if (atk == nullptr) {
        throw std::logic_error("Attacker entity lacks Attacker component");
    }

    Health* hp = target_entity.get_component<Health>();
    if (hp == nullptr) {
        throw std::logic_error("Target entity lacks Health component");
    }

    hp->take_damage(atk->damage());
    return hp->current();
}

static void test_archetypes_composition_and_docstrings() {
    assert(Component::doc().find("композиція") != std::string::npos);
    assert(Health::doc().find("композиція") != std::string::npos);
    assert(Mover::doc().find("композиція") != std::string::npos);
    assert(Attacker::doc().find("композиція") != std::string::npos);
    assert(Entity::doc().find("композиція") != std::string::npos);
    assert(Orc::doc().find("композиція") != std::string::npos);
    assert(Tower::doc().find("композиція") != std::string::npos);
    assert(Rock::doc().find("композиція") != std::string::npos);
    assert(!attack_doc().empty());

    Orc orc("Grom", 120, 6.5, 25);
    Tower tower("Watchtower", 300, 40);
    Rock rock("Boulder", 500);

    assert(orc.has_component<Health>());
    assert(orc.has_component<Mover>());
    assert(orc.has_component<Attacker>());
    assert(orc.component_count() == 3);

    assert(tower.has_component<Health>());
    assert(!tower.has_component<Mover>());
    assert(tower.has_component<Attacker>());
    assert(tower.component_count() == 2);

    assert(rock.has_component<Health>());
    assert(!rock.has_component<Mover>());
    assert(!rock.has_component<Attacker>());
    assert(rock.component_count() == 1);
}

static void test_valid_attacks_and_health_reduction() {
    Orc orc("Thrall", 100, 5.0, 30);
    Tower tower("Bastion", 200, 45);
    Rock rock("Granite", 80);

    const int remaining_rock_hp = attack(orc, rock);
    assert(remaining_rock_hp == 50);
    assert(rock.get_component<Health>()->current() == 50);

    const int remaining_orc_hp = attack(tower, orc);
    assert(remaining_orc_hp == 55);
    assert(orc.get_component<Health>()->current() == 55);

    attack(tower, rock);
    assert(rock.get_component<Health>()->current() == 5);
    attack(tower, rock);
    assert(rock.get_component<Health>()->current() == 0);
    assert(!rock.get_component<Health>()->is_alive());
}

static void test_invalid_attack_without_attacker_or_health() {
    Rock rock("Stone", 100);
    Tower tower("Cannon", 150, 25);
    Entity ghost("Phantom");

    bool rock_attack_threw = false;
    try {
        (void)attack(rock, tower);
    } catch (const std::logic_error&) {
        rock_attack_threw = true;
    }
    assert(rock_attack_threw);
    assert(tower.get_component<Health>()->current() == 150);

    bool no_health_target_threw = false;
    try {
        (void)attack(tower, ghost);
    } catch (const std::logic_error&) {
        no_health_target_threw = true;
    }
    assert(no_health_target_threw);
}

int main() {
    test_archetypes_composition_and_docstrings();
    test_valid_attacks_and_health_reduction();
    test_invalid_attack_without_attacker_or_health();

    Orc raider("Azog", 140, 7.0, 35);
    Tower archer_tower("North Spire", 250, 50);
    Rock cliff_rock("Basalt", 90);

    raider.get_component<Mover>()->move_by(12.0, 4.0);
    const int rock_hp = attack(raider, cliff_rock);
    const int orc_hp = attack(archer_tower, raider);

    std::cout << raider.name() << " moved to ("
              << raider.get_component<Mover>()->x() << ", "
              << raider.get_component<Mover>()->y() << "), HP left: " << orc_hp << "\n";
    std::cout << cliff_rock.name() << " HP after attack: " << rock_hp << "\n";

    return 0;
}