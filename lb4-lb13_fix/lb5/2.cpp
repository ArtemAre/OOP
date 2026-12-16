#include <cassert>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
class Vehicle {
    std::string brand_;
    double speed_;
public:
    Vehicle(std::string brand, double speed)
        : brand_(std::move(brand)), speed_(speed) {
        if (brand_.empty()) throw std::invalid_argument("Empty brand");
        if (speed_ < 0.0) throw std::invalid_argument("Negative speed");
    }
    virtual ~Vehicle() = default;
    const std::string& brand() const { return brand_; }
    double speed() const { return speed_; }
    virtual int wheels() const = 0;
    virtual std::string describe() const {
        std::ostringstream o;
        o << "Vehicle(" << brand_ << ", speed=" << speed_
          << ", wheels=" << wheels() << ")";
        return o.str();    }
    static std::string doc() {
        return "Base class for vehicle with brand, speed, and wheels.";
}};
class Car : public Vehicle {
public:
    Car(std::string brand, double speed)
        : Vehicle(std::move(brand), speed) {}
    int wheels() const override { return 4; }
    std::string describe() const override {
        return "Car -> " + Vehicle::describe();    }
    static std::string doc() { return "Four-wheeled car subclass."; }
};
class Bike : public Vehicle {
public:
    Bike(std::string brand, double speed)
        : Vehicle(std::move(brand), speed) {}
    int wheels() const override { return 2; }
    std::string describe() const override {
        return "Bike -> " + Vehicle::describe();}
    static std::string doc() { return "Two-wheeled bike subclass."; }};
class Truck : public Vehicle {
    double payload_;
public:
    Truck(std::string brand, double speed, double payload)
        : Vehicle(std::move(brand), speed), payload_(payload) {
        if (payload_ < 0.0) throw std::invalid_argument("Negative payload");}
    double payload_capacity() const { return payload_; }
    int wheels() const override { return 6; }
    std::string describe() const override {
        std::ostringstream o;
        o << "Truck -> " << Vehicle::describe()
          << ", payload=" << payload_ << " kg";
        return o.str();}
    static std::string doc() { return "Six-wheeled truck subclass."; }};
static void test_vehicles() {
    const Car car("Toyota", 120.0);
    const Bike bike("Trek", 35.0);
    const Truck truck("Volvo", 85.0, 12000.0);
    assert(car.wheels() == 4 && bike.wheels() == 2 && truck.wheels() == 6);
    assert(truck.payload_capacity() == 12000.0);
    assert(car.describe() == "Car -> Vehicle(Toyota, speed=120, wheels=4)");
    assert(bike.describe() == "Bike -> Vehicle(Trek, speed=35, wheels=2)");
    assert(truck.describe() ==
           "Truck -> Vehicle(Volvo, speed=85, wheels=6), payload=12000 kg");
    std::unique_ptr<Vehicle> v1 = std::make_unique<Car>("Honda", 140.0);
    std::unique_ptr<Vehicle> v2 = std::make_unique<Bike>("Giant", 28.0);
    std::unique_ptr<Vehicle> v3 = std::make_unique<Truck>("MAN", 80.0, 18000.0);
    assert(dynamic_cast<Car*>(v1.get()) != nullptr);
    assert(dynamic_cast<Truck*>(v1.get()) == nullptr);
    assert(dynamic_cast<Bike*>(v2.get()) != nullptr);
    assert(dynamic_cast<Truck*>(v3.get()) != nullptr);
    assert(dynamic_cast<Truck*>(v3.get())->payload_capacity() == 18000.0);
    assert(v1->wheels() == 4 && v2->wheels() == 2 && v3->wheels() == 6);
}
static void test_vehicle_errors_and_docs() {
    bool e1 = false, e2 = false;
    try { Car bad("BMW", -10.0); (void)bad; }
    catch (const std::invalid_argument&) { e1 = true; }
    try { Truck bad("Scania", 70.0, -500.0); (void)bad; }
    catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2);
    assert(!Vehicle::doc().empty() && !Car::doc().empty());
    assert(!Bike::doc().empty() && !Truck::doc().empty());}
int main() {
    test_vehicles();
    test_vehicle_errors_and_docs();
    return 0;}