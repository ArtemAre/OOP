#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

class Engine {
private:
    int horsepower_;
    bool running_ = false;

public:
    explicit Engine(int horsepower) : horsepower_(horsepower) {
        if (horsepower_ <= 0) {
            throw std::invalid_argument("Engine horsepower must be positive");
        }
    }

    int horsepower() const {
        return horsepower_;
    }

    bool is_running() const {
        return running_;
    }

    void start() {
        running_ = true;
    }

    void stop() {
        running_ = false;
    }

    static std::string doc() {
        return "Engine component owned by Car (композиція); tracks horsepower and running state.";
    }
};

class Car {
private:
    std::string model_;
    std::unique_ptr<Engine> engine_;
    double mileage_km_ = 0.0;

public:
    Car(std::string model, int horsepower)
        : model_(std::move(model)),
          engine_(std::make_unique<Engine>(horsepower)) {
        if (model_.empty()) {
            throw std::invalid_argument("Car model cannot be empty");
        }
    }

    const std::string& model() const {
        return model_;
    }

    int engine_horsepower() const {
        return engine_->horsepower();
    }

    bool is_engine_running() const {
        return engine_->is_running();
    }

    double mileage_km() const {
        return mileage_km_;
    }

    void start() {
        engine_->start();
    }

    void stop() {
        engine_->stop();
    }

    void drive(double km) {
        if (!std::isfinite(km) || km < 0.0) {
            throw std::invalid_argument("Distance km must be non-negative and finite");
        }
        if (!engine_->is_running()) {
            throw std::runtime_error("Cannot drive while engine is stopped");
        }
        mileage_km_ += km;
    }

    static std::string doc() {
        return "Car owns its Engine via композиція, delegates start/stop, and tracks mileage when running.";
    }
};

static void test_car_composition_and_docstrings() {
    assert(Car::doc().find("композиція") != std::string::npos);
    assert(Engine::doc().find("композиція") != std::string::npos);

    Car car("Sedan", 150);
    assert(car.engine_horsepower() == 150);
    assert(!car.is_engine_running());
    assert(std::abs(car.mileage_km() - 0.0) < 1e-9);
}

static void test_start_stop_and_drive_mileage() {
    Car car("Hatchback", 110);
    car.start();
    assert(car.is_engine_running());

    car.drive(45.5);
    car.drive(14.5);
    assert(std::abs(car.mileage_km() - 60.0) < 1e-9);

    car.stop();
    assert(!car.is_engine_running());
}

static void test_drive_when_stopped_and_invalid_inputs() {
    Car car("Coupe", 220);
    bool stopped_error = false;
    try {
        car.drive(10.0);
    } catch (const std::runtime_error&) {
        stopped_error = true;
    }
    assert(stopped_error);
    assert(std::abs(car.mileage_km() - 0.0) < 1e-9);

    car.start();
    bool negative_km_error = false;
    try {
        car.drive(-5.0);
    } catch (const std::invalid_argument&) {
        negative_km_error = true;
    }
    assert(negative_km_error);
}

int main() {
    test_car_composition_and_docstrings();
    test_start_stop_and_drive_mileage();
    test_drive_when_stopped_and_invalid_inputs();

    Car vehicle("Touring", 180);
    vehicle.start();
    vehicle.drive(120.0);
    vehicle.stop();

    std::cout << "Model: " << vehicle.model()
              << ", HP: " << vehicle.engine_horsepower()
              << ", Running: " << vehicle.is_engine_running()
              << ", Mileage: " << vehicle.mileage_km() << " km\n";

    return 0;
}