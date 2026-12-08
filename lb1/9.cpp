#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

class Car {
public:
    Car(const std::string& brand,
        double tank_capacity,
        double fuel_level,
        double consumption_per_100km)
        : brand_(brand),
          tank_capacity_(tank_capacity),
          fuel_level_(0.0),
          consumption_per_100km_(consumption_per_100km) {
        if (tank_capacity_ <= 0.0) {
            throw std::invalid_argument("Tank capacity must be positive");
        }
        if (consumption_per_100km_ <= 0.0) {
            throw std::invalid_argument("Consumption must be positive");
        }
        if (fuel_level < 0.0) {
            throw std::invalid_argument("Fuel level cannot be negative");
        }
        fuel_level_ = std::min(tank_capacity_, fuel_level);
    }

    void refuel(double liters) {
        if (liters < 0.0) {
            throw std::invalid_argument("Refuel amount cannot be negative");
        }
        fuel_level_ = std::min(tank_capacity_, fuel_level_ + liters);
    }

    double drive(double km) {
        if (km < 0.0) {
            throw std::invalid_argument("Distance cannot be negative");
        }
        double max_distance = range_left();
        double actual_km = std::min(km, max_distance);
        double used_fuel = (actual_km / 100.0) * consumption_per_100km_;
        fuel_level_ = std::max(0.0, fuel_level_ - used_fuel);
        return actual_km;
    }

    double range_left() const {
        return (fuel_level_ / consumption_per_100km_) * 100.0;
    }

    const std::string& brand() const {
        return brand_;
    }

    double tank_capacity() const {
        return tank_capacity_;
    }

    double fuel_level() const {
        return fuel_level_;
    }

    double consumption_per_100km() const {
        return consumption_per_100km_;
    }

private:
    std::string brand_;
    double tank_capacity_;
    double fuel_level_;
    double consumption_per_100km_;
};

void demo() {
    Car c1("Toyota", 50.0, 20.0, 8.0);
    Car c2("Volkswagen", 60.0, 10.0, 5.0);
    Car c3("BMW", 65.0, 40.0, 10.0);

    c1.refuel(15.0);
    double d1 = c1.drive(200.0);

    double d2 = c2.drive(300.0);

    c3.refuel(50.0);
    double d3 = c3.drive(150.0);

    std::cout << c1.brand() << ": driven=" << d1
              << " fuel=" << c1.fuel_level()
              << " range=" << c1.range_left() << "\n";

    std::cout << c2.brand() << ": driven=" << d2
              << " fuel=" << c2.fuel_level()
              << " range=" << c2.range_left() << "\n";

    std::cout << c3.brand() << ": driven=" << d3
              << " fuel=" << c3.fuel_level()
              << " range=" << c3.range_left() << "\n";
}

void run_tests() {
    Car car("Skoda", 50.0, 25.0, 10.0);
    assert(std::fabs(car.range_left() - 250.0) < 1e-9);

    double driven_partial = car.drive(120.0);
    assert(std::fabs(driven_partial - 120.0) < 1e-9);
    assert(std::fabs(car.fuel_level() - 13.0) < 1e-9);
    assert(std::fabs(car.range_left() - 130.0) < 1e-9);

    double driven_limit = car.drive(500.0);
    assert(std::fabs(driven_limit - 130.0) < 1e-9);
    assert(std::fabs(car.fuel_level() - 0.0) < 1e-9);
    assert(std::fabs(car.range_left() - 0.0) < 1e-9);

    car.refuel(100.0);
    assert(std::fabs(car.fuel_level() - 50.0) < 1e-9);
    assert(std::fabs(car.range_left() - 500.0) < 1e-9);

    Car first("A", 40.0, 20.0, 8.0);
    Car second("B", 40.0, 20.0, 8.0);
    first.drive(100.0);
    assert(std::fabs(first.fuel_level() - 12.0) < 1e-9);
    assert(std::fabs(second.fuel_level() - 20.0) < 1e-9);

    bool threw = false;
    try {
        car.refuel(-5.0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    demo();
    run_tests();
    return 0;
}