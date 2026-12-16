#include <cassert>
#include <memory>
#include <string>
#include <vector>

class Flyer {
public:
    virtual ~Flyer() = default;
    virtual std::string move() const { return "fly"; }
    static std::string doc() { return "Mixin/base class for flying."; }
};

class Swimmer {
public:
    virtual ~Swimmer() = default;
    virtual std::string move() const { return "swim"; }
    static std::string doc() { return "Mixin/base class for swimming."; }
};

class Walker {
public:
    virtual ~Walker() = default;
    virtual std::string move() const { return "walk"; }
    static std::string doc() { return "Mixin/base class for walking."; }
};

class Duck : public Flyer, public Swimmer, public Walker {
public:
    static std::vector<std::string> mro() {
        return {"Duck", "Flyer", "Swimmer", "Walker"};
    }
    std::string move() const override {
        return Flyer::move() + ", " + Swimmer::move() + ", " + Walker::move();
    }
    static std::string doc() {
        return "Duck combining Flyer, Swimmer, and Walker movement.";
    }
};

static void test_duck_mro_and_cast() {
    const Duck duck;
    assert(duck.move() == "fly, swim, walk");
    const auto order = Duck::mro();
    assert(order.size() == 4 && order[0] == "Duck" && order[1] == "Flyer");
    assert(order[2] == "Swimmer" && order[3] == "Walker");

    std::unique_ptr<Flyer> ptr = std::make_unique<Duck>();
    assert(dynamic_cast<Duck*>(ptr.get()) != nullptr);
    assert(dynamic_cast<Swimmer*>(ptr.get()) != nullptr);
    assert(dynamic_cast<Walker*>(ptr.get()) != nullptr);
    const auto* sw = dynamic_cast<const Swimmer*>(ptr.get());
    const auto* wk = dynamic_cast<const Walker*>(ptr.get());
    assert(sw != nullptr && sw->move() == "swim");
    assert(wk != nullptr && wk->move() == "walk");
}

static void test_bases_and_docs() {
    const Flyer f;
    const Swimmer s;
    const Walker w;
    assert(f.move() == "fly" && s.move() == "swim" && w.move() == "walk");
    assert(!Flyer::doc().empty() && !Swimmer::doc().empty());
    assert(!Walker::doc().empty() && !Duck::doc().empty());
}

int main() {
    test_duck_mro_and_cast();
    test_bases_and_docs();
    return 0;
}