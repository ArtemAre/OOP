#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Character {
private:
    std::string name_;
    int base_damage_;

public:
    Character(std::string name, int base_damage)
        : name_(std::move(name)), base_damage_(base_damage) {
        if (name_.empty()) {
            throw std::invalid_argument("Character name cannot be empty");
        }
        if (base_damage_ < 0) {
            throw std::invalid_argument("Base damage cannot be negative");
        }
    }

    virtual ~Character() = default;

    const std::string& name() const {
        return name_;
    }

    int base_damage() const {
        return base_damage_;
    }

    virtual int attack() = 0;

    static std::string doc() {
        return "Abstract base class for combat characters with an attack() action.";
    }
};

class Warrior : public Character {
private:
    int rage_bonus_;

public:
    Warrior(std::string name, int base_damage, int rage_bonus = 5)
        : Character(std::move(name), base_damage), rage_bonus_(rage_bonus) {
        if (rage_bonus_ < 0) {
            throw std::invalid_argument("Rage bonus cannot be negative");
        }
    }

    int rage_bonus() const {
        return rage_bonus_;
    }

    int attack() override {
        return base_damage() + rage_bonus_;
    }

    static std::string doc() {
        return "Melee warrior dealing base damage plus rage bonus.";
    }
};

class Mage : public Character {
private:
    int mana_;
    int mana_cost_;
    int spell_damage_;
    int staff_damage_;

public:
    Mage(
        std::string name,
        int mana,
        int mana_cost = 10,
        int spell_damage = 30,
        int staff_damage = 4
    )
        : Character(std::move(name), staff_damage),
          mana_(mana),
          mana_cost_(mana_cost),
          spell_damage_(spell_damage),
          staff_damage_(staff_damage) {
        if (mana_ < 0 || mana_cost_ <= 0 || spell_damage_ < 0 || staff_damage_ < 0) {
            throw std::invalid_argument("Invalid Mage combat parameters");
        }
    }

    int mana() const {
        return mana_;
    }

    int attack() override {
        if (mana_ >= mana_cost_) {
            mana_ -= mana_cost_;
            return spell_damage_;
        }
        return staff_damage_;
    }

    static std::string doc() {
        return "Spellcaster consuming mana for high damage and falling back to weak staff hit when out of mana.";
    }
};

class Archer : public Character {
public:
    using MissRoll = std::function<bool()>;

private:
    MissRoll roll_miss_;

public:
    Archer(std::string name, int arrow_damage, MissRoll roll_miss = nullptr)
        : Character(std::move(name), arrow_damage),
          roll_miss_(roll_miss ? std::move(roll_miss) : MissRoll([]() { return false; })) {}

    int attack() override {
        if (roll_miss_()) {
            return 0;
        }
        return base_damage();
    }

    static std::string doc() {
        return "Ranged archer whose hit or miss is determined by an injected roll function.";
    }
};

static std::string battle_doc() {
    return "Simulates combat rounds until enemy hp drops to zero or below; returns rounds needed.";
}

static int battle(const std::vector<Character*>& team, int hp) {
    if (hp <= 0) {
        return 0;
    }

    bool has_active_attacker = false;
    for (Character* member : team) {
        if (member != nullptr) {
            has_active_attacker = true;
            break;
        }
    }
    if (!has_active_attacker) {
        throw std::invalid_argument("Team must contain at least one character");
    }

    int remaining_hp = hp;
    int rounds = 0;

    while (remaining_hp > 0) {
        ++rounds;
        int round_damage = 0;
        for (Character* member : team) {
            if (member != nullptr) {
                round_damage += member->attack();
            }
        }
        if (round_damage <= 0) {
            throw std::logic_error("Team dealt zero damage; enemy cannot be defeated");
        }
        remaining_hp -= round_damage;
    }

    return rounds;
}

static void test_mage_mana_and_archer_rolls() {
    Mage mage("Kael", 20, 10, 25, 3);
    assert(mage.attack() == 25);
    assert(mage.mana() == 10);
    assert(mage.attack() == 25);
    assert(mage.mana() == 0);
    assert(mage.attack() == 3);

    int idx = 0;
    const std::vector<bool> script{true, false, true};
    Archer archer("Legolas", 18, [&idx, &script]() {
        const bool miss = script[idx % script.size()];
        ++idx;
        return miss;
    });

    assert(archer.attack() == 0);
    assert(archer.attack() == 18);
    assert(archer.attack() == 0);
}

static void test_battle_rounds() {
    Warrior w("Thorin", 10, 5);
    Mage m("Gandalf", 10, 10, 20, 2);
    Archer a("Robin", 15, []() { return false; });

    const std::vector<Character*> team{&w, &m, &a};
    assert(battle(team, 50) == 1);
    assert(battle(team, 51) == 2);
    assert(battle(team, 0) == 0);
}

static void test_validation_and_docstrings() {
    bool empty_team_threw = false;
    try {
        (void)battle({}, 100);
    } catch (const std::invalid_argument&) {
        empty_team_threw = true;
    }
    assert(empty_team_threw);

    bool zero_damage_threw = false;
    try {
        Archer always_miss("Blind", 20, []() { return true; });
        (void)battle({&always_miss}, 10);
    } catch (const std::logic_error&) {
        zero_damage_threw = true;
    }
    assert(zero_damage_threw);

    assert(!Character::doc().empty());
    assert(!Warrior::doc().empty());
    assert(!Mage::doc().empty());
    assert(!Archer::doc().empty());
    assert(!battle_doc().empty());
}

int main() {
    test_mage_mana_and_archer_rolls();
    test_battle_rounds();
    test_validation_and_docstrings();

    std::vector<std::unique_ptr<Character>> party;
    party.push_back(std::make_unique<Warrior>("Ragnar", 12, 6));
    party.push_back(std::make_unique<Mage>("Merlin", 20, 10, 30, 5));

    int call = 0;
    party.push_back(std::make_unique<Archer>("Hawkeye", 14, [&call]() {
        ++call;
        return (call % 3 == 0);
    }));

    std::vector<Character*> fighters;
    fighters.reserve(party.size());
    for (const auto& unit : party) {
        fighters.push_back(unit.get());
    }

    const int enemy_hp = 140;
    const int rounds_needed = battle(fighters, enemy_hp);
    std::cout << "Enemy HP: " << enemy_hp << ", rounds to defeat: " << rounds_needed << "\n";

    return 0;
}