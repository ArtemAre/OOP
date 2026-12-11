#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Vehicle {
protected:
    Vehicle() = default;

public:
    virtual ~Vehicle() = default;

    virtual double max_speed() const = 0;

    virtual double travel_time(double km) const {
        if (!std::isfinite(km) || km < 0.0) {
            throw std::invalid_argument("Distance km must be non-negative and finite");
        }
        const double speed = max_speed();
        if (!std::isfinite(speed) || speed <= 0.0) {
            throw std::logic_error("Vehicle max_speed must be positive");
        }
        return km / speed;
    }

    static std::string doc() {
        return "Abstract base class for vehicles defining max_speed() and travel_time(km).";
    }
};

class Car : public Vehicle {
private:
    double speed_kmh_;

public:
    explicit Car(double speed_kmh = 120.0) : speed_kmh_(speed_kmh) {
        if (!std::isfinite(speed_kmh_) || speed_kmh_ <= 0.0) {
            throw std::invalid_argument("Car max_speed must be positive and finite");
        }
    }

    double max_speed() const override {
        return speed_kmh_;
    }

    static std::string doc() {
        return "Road car implementation of Vehicle.";
    }
};

class Bicycle : public Vehicle {
private:
    double speed_kmh_;

public:
    explicit Bicycle(double speed_kmh = 25.0) : speed_kmh_(speed_kmh) {
        if (!std::isfinite(speed_kmh_) || speed_kmh_ <= 0.0) {
            throw std::invalid_argument("Bicycle max_speed must be positive and finite");
        }
    }

    double max_speed() const override {
        return speed_kmh_;
    }

    static std::string doc() {
        return "Human-powered bicycle implementation of Vehicle.";
    }
};

class Plane : public Vehicle {
private:
    double speed_kmh_;

public:
    explicit Plane(double speed_kmh = 850.0) : speed_kmh_(speed_kmh) {
        if (!std::isfinite(speed_kmh_) || speed_kmh_ <= 0.0) {
            throw std::invalid_argument("Plane max_speed must be positive and finite");
        }
    }

    double max_speed() const override {
        return speed_kmh_;
    }

    static std::string doc() {
        return "Aircraft implementation of Vehicle.";
    }
};

static void test_vehicle_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<Vehicle>);
    static_assert(!std::is_constructible_v<Vehicle>);
    assert(!Vehicle::doc().empty());
    assert(!Car::doc().empty());
    assert(!Bicycle::doc().empty());
    assert(!Plane::doc().empty());
}

static void test_travel_time_calculations() {
    const Car car(100.0);
    const Bicycle bike(20.0);
    const Plane plane(800.0);

    assert(std::abs(car.max_speed() - 100.0) < 1e-9);
    assert(std::abs(bike.max_speed() - 20.0) < 1e-9);
    assert(std::abs(plane.max_speed() - 800.0) < 1e-9);

    assert(std::abs(car.travel_time(150.0) - 1.5) < 1e-9);
    assert(std::abs(bike.travel_time(50.0) - 2.5) < 1e-9);
    assert(std::abs(plane.travel_time(400.0) - 0.5) < 1e-9);
    assert(std::abs(car.travel_time(0.0) - 0.0) < 1e-9);
}

static void test_invalid_inputs() {
    const Car car(120.0);
    bool threw = false;
    try {
        (void)car.travel_time(-10.0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    bool bad_speed_threw = false;
    try {
        Bicycle bad_bike(0.0);
        (void)bad_bike;
    } catch (const std::invalid_argument&) {
        bad_speed_threw = true;
    }
    assert(bad_speed_threw);
}

int main() {
    test_vehicle_abstract_and_docstrings();
    test_travel_time_calculations();
    test_invalid_inputs();

    std::vector<std::unique_ptr<Vehicle>> fleet;
    fleet.push_back(std::make_unique<Car>(130.0));
    fleet.push_back(std::make_unique<Bicycle>(28.0));
    fleet.push_back(std::make_unique<Plane>(900.0));

    const double distance = 360.0;
    for (const auto& v : fleet) {
        std::cout << "max_speed=" << v->max_speed()
                  << " km/h, time for " << distance << " km = "
                  << v->travel_time(distance) << " h\n";
    }

    return 0;
}