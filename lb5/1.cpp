#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class Animal {
private:
    std::string name_;

public:
    explicit Animal(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("Animal name cannot be empty");
        }
    }

    virtual ~Animal() = default;

    const std::string& name() const {
        return name_;
    }

    virtual std::string speak() const {
        return "...";
    }

    virtual std::string intro() const {
        return "I am " + name_ + " and I say: " + speak();
    }

    static std::string doc() {
        return "Base class representing an animal with a name and sound behavior.";
    }
};

class Dog : public Animal {
public:
    explicit Dog(std::string name) : Animal(std::move(name)) {}

    std::string speak() const override {
        return "Woof!";
    }

    std::string intro() const override {
        return Animal::intro() + " (good boy)";
    }

    static std::string doc() {
        return "Dog subclass of Animal.";
    }
};

class Cat : public Animal {
public:
    explicit Cat(std::string name) : Animal(std::move(name)) {}

    std::string speak() const override {
        return "Meow!";
    }

    std::string intro() const override {
        return Animal::intro() + " (independent)";
    }

    static std::string doc() {
        return "Cat subclass of Animal.";
    }
};

class Cow : public Animal {
public:
    explicit Cow(std::string name) : Animal(std::move(name)) {}

    std::string speak() const override {
        return "Moo!";
    }

    static std::string doc() {
        return "Cow subclass of Animal.";
    }
};

static void test_polymorphic_intro_and_speak() {
    const Dog dog("Rex");
    const Cat cat("Luna");
    const Cow cow("Bessie");

    assert(dog.speak() == "Woof!");
    assert(cat.speak() == "Meow!");
    assert(cow.speak() == "Moo!");

    assert(dog.intro() == "I am Rex and I say: Woof! (good boy)");
    assert(cat.intro() == "I am Luna and I say: Meow! (independent)");
    assert(cow.intro() == "I am Bessie and I say: Moo!");
}

static void test_dynamic_cast_and_base_pointer() {
    std::unique_ptr<Animal> a1 = std::make_unique<Dog>("Buddy");
    std::unique_ptr<Animal> a2 = std::make_unique<Cat>("Misty");
    std::unique_ptr<Animal> a3 = std::make_unique<Cow>("Daisy");

    assert(dynamic_cast<Dog*>(a1.get()) != nullptr);
    assert(dynamic_cast<Cat*>(a1.get()) == nullptr);
    assert(dynamic_cast<Cat*>(a2.get()) != nullptr);
    assert(dynamic_cast<Cow*>(a3.get()) != nullptr);

    assert(a1->intro() == "I am Buddy and I say: Woof! (good boy)");
    assert(a2->intro() == "I am Misty and I say: Meow! (independent)");
    assert(a3->intro() == "I am Daisy and I say: Moo!");
}

static void test_validation_and_docs() {
    bool threw = false;
    try {
        Dog bad("");
        (void)bad;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    assert(!Animal::doc().empty());
    assert(!Dog::doc().empty());
    assert(!Cat::doc().empty());
    assert(!Cow::doc().empty());
}

int main() {
    test_polymorphic_intro_and_speak();
    test_dynamic_cast_and_base_pointer();
    test_validation_and_docs();
    return 0;
}