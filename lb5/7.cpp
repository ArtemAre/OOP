#include <cassert>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Flyer {
public:
    virtual ~Flyer() = default;

    virtual std::string move() const {
        return "fly";
    }

    static std::string doc() {
        return "Mixin/base class representing flying movement.";
    }
};

class Swimmer {
public:
    virtual ~Swimmer() = default;

    virtual std::string move() const {
        return "swim";
    }

    static std::string doc() {
        return "Mixin/base class representing swimming movement.";
    }
};

class Walker {
public:
    virtual ~Walker() = default;

    virtual std::string move() const {
        return "walk";
    }

    static std::string doc() {
        return "Mixin/base class representing walking movement.";
    }
};

class Duck : public Flyer, public Swimmer, public Walker {
public:
    static std::vector<std::string> mro() {
        return {"Duck", "Flyer", "Swimmer", "Walker"};
    }

    std::string move() const override {
        const std::string fly_part = Flyer::move();
        const std::string swim_part = Swimmer::move();
        const std::string walk_part = Walker::move();
        return fly_part + ", " + swim_part + ", " + walk_part;
    }

    static std::string doc() {
        return "Duck inheriting from Flyer, Swimmer, and Walker; combines all movement modes.";
    }
};

static void test_duck_move_and_mro() {
    const Duck duck;
    assert(duck.move() == "fly, swim, walk");

    const std::vector<std::string> order = Duck::mro();
    assert(order.size() == 4);
    assert(order[0] == "Duck");
    assert(order[1] == "Flyer");
    assert(order[2] == "Swimmer");
    assert(order[3] == "Walker");
}

static void test_dynamic_cast_multiple_bases() {
    std::unique_ptr<Flyer> flyer_ptr = std::make_unique<Duck>();

    assert(dynamic_cast<Duck*>(flyer_ptr.get()) != nullptr);
    assert(dynamic_cast<Swimmer*>(flyer_ptr.get()) != nullptr);
    assert(dynamic_cast<Walker*>(flyer_ptr.get()) != nullptr);

    const Swimmer* swimmer_ptr = dynamic_cast<const Swimmer*>(flyer_ptr.get());
    const Walker* walker_ptr = dynamic_cast<const Walker*>(flyer_ptr.get());
    assert(swimmer_ptr != nullptr && swimmer_ptr->move() == "swim");
    assert(walker_ptr != nullptr && walker_ptr->move() == "walk");
}

static void test_individual_bases_and_docs() {
    const Flyer f;
    const Swimmer s;
    const Walker w;

    assert(f.move() == "fly");
    assert(s.move() == "swim");
    assert(w.move() == "walk");

    assert(!Flyer::doc().empty());
    assert(!Swimmer::doc().empty());
    assert(!Walker::doc().empty());
    assert(!Duck::doc().empty());
}

int main() {
    test_duck_move_and_mro();
    test_dynamic_cast_multiple_bases();
    test_individual_bases_and_docs();
    return 0;
}