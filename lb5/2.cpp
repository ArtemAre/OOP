#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

class Vehicle {
private:
    std::string brand_;
    double speed_;

public:
    Vehicle(std::string brand, double speed)
        : brand_(std::move(brand)), speed_(speed) {
        if (brand_.empty()) {
            throw std::invalid_argument("Brand cannot be empty");
        }
        if (speed_ < 0.0) {
            throw std::invalid_argument("Speed cannot be negative");
        }
    }

    virtual ~Vehicle() = default;

    const std::string& brand() const {
        return brand_;
    }

    double speed() const {
        return speed_;
    }

    virtual int wheels() const = 0;

    virtual std::string describe() const {
        std::ostringstream oss;
        oss << "Vehicle(" << brand_ << ", speed=" << speed_
            << ", wheels=" << wheels() << ")";
        return oss.str();
    }

    static std::string doc() {
        return "Base class representing a vehicle with brand, speed, and wheel count.";
    }
};

class Car : public Vehicle {
public:
    Car(std::string brand, double speed)
        : Vehicle(std::move(brand), speed) {}

    int wheels() const override {
        return 4;
    }

    std::string describe() const override {
        return "Car -> " + Vehicle::describe();
    }

    static std::string doc() {
        return "Four-wheeled passenger car subclass of Vehicle.";
    }
};

class Bike : public Vehicle {
public:
    Bike(std::string brand, double speed)
        : Vehicle(std::move(brand), speed) {}

    int wheels() const override {
        return 2;
    }

    std::string describe() const override {
        return "Bike -> " + Vehicle::describe();
    }

    static std::string doc() {
        return "Two-wheeled bicycle or motorcycle subclass of Vehicle.";
    }
};

class Truck : public Vehicle {
private:
    double payload_capacity_;

public:
    Truck(std::string brand, double speed, double payload_capacity)
        : Vehicle(std::move(brand), speed), payload_capacity_(payload_capacity) {
        if (payload_capacity_ < 0.0) {
            throw std::invalid_argument("Payload capacity cannot be negative");
        }
    }

    double payload_capacity() const {
        return payload_capacity_;
    }

    int wheels() const override {
        return 6;
    }

    std::string describe() const override {
        std::ostringstream oss;
        oss << "Truck -> " << Vehicle::describe()
            << ", payload=" << payload_capacity_ << " kg";
        return oss.str();
    }

    static std::string doc() {
        return "Six-wheeled truck subclass of Vehicle with payload capacity.";
    }
};

static void test_wheels_and_describe() {
    const Car car("Toyota", 120.0);
    const Bike bike("Trek", 35.0);
    const Truck truck("Volvo", 85.0, 12000.0);

    assert(car.wheels() == 4);
    assert(bike.wheels() == 2);
    assert(truck.wheels() == 6);
    assert(truck.payload_capacity() == 12000.0);

    assert(car.describe() == "Car -> Vehicle(Toyota, speed=120, wheels=4)");
    assert(bike.describe() == "Bike -> Vehicle(Trek, speed=35, wheels=2)");
    assert(truck.describe() == "Truck -> Vehicle(Volvo, speed=85, wheels=6), payload=12000 kg");
}

static void test_dynamic_cast_polymorphism() {
    std::unique_ptr<Vehicle> v1 = std::make_unique<Car>("Honda", 140.0);
    std::unique_ptr<Vehicle> v2 = std::make_unique<Bike>("Giant", 28.0);
    std::unique_ptr<Vehicle> v3 = std::make_unique<Truck>("MAN", 80.0, 18000.0);

    assert(dynamic_cast<Car*>(v1.get()) != nullptr);
    assert(dynamic_cast<Truck*>(v1.get()) == nullptr);
    assert(dynamic_cast<Bike*>(v2.get()) != nullptr);
    assert(dynamic_cast<Truck*>(v3.get()) != nullptr);
    assert(dynamic_cast<Truck*>(v3.get())->payload_capacity() == 18000.0);

    assert(v1->wheels() == 4);
    assert(v2->wheels() == 2);
    assert(v3->wheels() == 6);
}

static void test_validation_and_docs() {
    bool bad_speed_threw = false;
    try {
        Car bad("BMW", -10.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_speed_threw = true;
    }
    assert(bad_speed_threw);

    bool bad_payload_threw = false;
    try {
        Truck bad("Scania", 70.0, -500.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_payload_threw = true;
    }
    assert(bad_payload_threw);

    assert(!Vehicle::doc().empty());
    assert(!Car::doc().empty());
    assert(!Bike::doc().empty());
    assert(!Truck::doc().empty());
}

int main() {
    test_wheels_and_describe();
    test_dynamic_cast_polymorphism();
    test_validation_and_docs();
    return 0;
}