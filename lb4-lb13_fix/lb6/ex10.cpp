#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class Character {
    string n_;
    int d_;
public:
    Character(string n, int d) : n_(move(n)), d_(d) {
        if (n_.empty() || d_ < 0) throw invalid_argument("e");
    }
    virtual ~Character() = default;
    const string& name() const { return n_; }
    int base_damage() const { return d_; }
    virtual int attack() = 0;
    static string doc() { return "d"; }
};

class Warrior : public Character {
    int r_;
public:
    Warrior(string n, int d, int r = 5) : Character(move(n), d), r_(r) {
        if (r_ < 0) throw invalid_argument("e");
    }
    int rage_bonus() const { return r_; }
    int attack() override { return base_damage() + r_; }
    static string doc() { return "d"; }
};

class Mage : public Character {
    int m_, mc_, sd_, st_;
public:
    Mage(string n, int m, int mc = 10, int sd = 30, int st = 4)
        : Character(move(n), st), m_(m), mc_(mc), sd_(sd), st_(st) {
        if (m_ < 0 || mc_ <= 0 || sd_ < 0 || st_ < 0) throw invalid_argument("e");
    }
    int mana() const { return m_; }
    int attack() override { return m_ >= mc_ ? (m_ -= mc_, sd_) : st_; }
    static string doc() { return "d"; }
};

class Archer : public Character {
public:
    using MissRoll = function<bool()>;
private:
    MissRoll f_;
public:
    Archer(string n, int d, MissRoll f = nullptr)
        : Character(move(n), d), f_(f ? move(f) : MissRoll([] { return false; })) {}
    int attack() override { return f_() ? 0 : base_damage(); }
    static string doc() { return "d"; }
};
static string battle_doc() { return "d"; }
static int battle(const vector<Character*>& t, int hp) {
    if (hp <= 0) return 0;
    bool ok = false;
    for (auto* m : t) if (m) ok = true;
    if (!ok) throw invalid_argument("e");
    int r = 0;
    while (hp > 0) {
        ++r;
        int dmg = 0;
        for (auto* m : t) if (m) dmg += m->attack();
        if (dmg <= 0) throw logic_error("e");
        hp -= dmg;}
    return r;}
int main() {
    Mage m1("a", 20, 10, 25, 3);
    assert(m1.attack() == 25 && m1.mana() == 10 
    && m1.attack() == 25 && m1.mana() == 0 && m1.attack() == 3);
    int i = 0;
    vector<bool> s{1, 0, 1};
    Archer a1("a", 18, [&] { return s[i++ % 3]; });
    assert(a1.attack() == 0 && a1.attack() == 18 && a1.attack() == 0);
    Warrior w("a", 10, 5);
    Mage m("a", 10, 10, 20, 2);
    Archer a("a", 15, [] { return false; });
    vector<Character*> t{&w, &m, &a};
    assert(battle(t, 50) == 1 && battle(t, 51) == 2 && battle(t, 0) == 0);

    bool e1 = 0, e2 = 0;
    try { battle({}, 100); } catch (const invalid_argument&) { e1 = 1; }
    try { Archer b("a", 20,[]{ return true; });battle({&b}, 10);}catch (const logic_error&){ e2=1;}
    assert(e1 && e2 && !Character::doc().empty() && !Warrior::doc().empty() 
    && !Mage::doc().empty() && !Archer::doc().empty() && !battle_doc().empty());
    vector<unique_ptr<Character>> p;
    p.push_back(make_unique<Warrior>("a", 12, 6));
    p.push_back(make_unique<Mage>("a", 20, 10, 30, 5));int c = 0;
    p.push_back(make_unique<Archer>("a", 14, [&] { return ++c % 3 == 0; }));
    vector<Character*> f;
    for (auto& u : p) f.push_back(u.get());
    cout << battle(f, 140) << "\n";
}
