#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

class Engine {
private:
    int hp_;
    bool run_ = false;
public:
    explicit Engine(int hp) : hp_(hp) {
        if (hp_ <= 0) throw std::invalid_argument("Bad hp");
    }
    int hp() const { return hp_; }
    bool running() const { return run_; }
    void start() { run_ = true; }
    void stop() { run_ = false; }
    static std::string doc() { return "Engine in Car (композиція)."; }
};

class Car {
private:
    std::string model_;
    std::unique_ptr<Engine> eng_;
    double km_ = 0.0;
public:
    Car(std::string m, int hp)
        : model_(std::move(m)), eng_(std::make_unique<Engine>(hp)) {
        if (model_.empty()) throw std::invalid_argument("Empty model");
    }
    const std::string& model() const { return model_; }
    int hp() const { return eng_->hp(); }
    bool running() const { return eng_->running(); }
    double km() const { return km_; }
    void start() { eng_->start(); }
    void stop() { eng_->stop(); }
    void drive(double d) {
        if (!std::isfinite(d) || d < 0.0) {
            throw std::invalid_argument("Bad d");
        }
        if (!eng_->running()) throw std::runtime_error("Engine stopped");
        km_ += d;
    }
    static std::string doc() { return "Car owns Engine (композиція)."; }
};

static void test_comp() {
    assert(Car::doc().find("композиція") != std::string::npos);
    assert(Engine::doc().find("композиція") != std::string::npos);
    Car c("Sedan", 150);
    assert(c.hp() == 150 && !c.running() && std::abs(c.km()) < 1e-9);
}

static void test_drive_ok() {
    Car c("Hatch", 110);
    c.start();
    assert(c.running());
    c.drive(45.5);
    c.drive(14.5);
    assert(std::abs(c.km() - 60.0) < 1e-9);
    c.stop();
    assert(!c.running());
}

static void test_errors() {
    Car c("Coupe", 220);
    bool r_err = false;
    try { c.drive(10.0); } catch (const std::runtime_error&) { r_err = true; }
    assert(r_err && std::abs(c.km()) < 1e-9);
    c.start();
    bool i_err = false;
    try { c.drive(-5.0); } catch (const std::invalid_argument&) {
        i_err = true;
    }
    assert(i_err);
}

int main() {
    test_comp();
    test_drive_ok();
    test_errors();
    Car v("Touring", 180);
    v.start();
    v.drive(120.0);
    v.stop();
    std::cout << v.model() << " " << v.hp() << " " << v.running()
              << " " << v.km() << "\n";
    return 0;
}