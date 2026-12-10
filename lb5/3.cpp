#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Employee {
private:
    std::string name_;
    double base_rate_;

public:
    Employee(std::string name, double base_rate)
        : name_(std::move(name)), base_rate_(base_rate) {
        if (name_.empty()) {
            throw std::invalid_argument("Employee name cannot be empty");
        }
        if (!std::isfinite(base_rate_) || base_rate_ < 0.0) {
            throw std::invalid_argument("Base rate must be a finite non-negative number");
        }
    }

    virtual ~Employee() = default;

    const std::string& name() const {
        return name_;
    }

    double base_rate() const {
        return base_rate_;
    }

    virtual double pay() const {
        return base_rate_;
    }

    static std::string doc() {
        return "Base class representing an employee with a name, base pay rate, and pay() method.";
    }
};

class Manager : public Employee {
private:
    double bonus_;

public:
    Manager(std::string name, double base_rate, double bonus)
        : Employee(std::move(name), base_rate), bonus_(bonus) {
        if (!std::isfinite(bonus_) || bonus_ < 0.0) {
            throw std::invalid_argument("Bonus must be a finite non-negative number");
        }
    }

    double bonus() const {
        return bonus_;
    }

    double pay() const override {
        return Employee::pay() + bonus_;
    }

    static std::string doc() {
        return "Manager subclass of Employee that adds a bonus to base pay.";
    }
};

class Developer : public Employee {
private:
    int level_;
    double level_allowance_;

public:
    Developer(std::string name, double base_rate, int level, double level_allowance = 250.0)
        : Employee(std::move(name), base_rate), level_(level), level_allowance_(level_allowance) {
        if (level_ < 1) {
            throw std::invalid_argument("Developer level must be at least 1");
        }
        if (!std::isfinite(level_allowance_) || level_allowance_ < 0.0) {
            throw std::invalid_argument("Level allowance must be a finite non-negative number");
        }
    }

    int level() const {
        return level_;
    }

    double level_allowance() const {
        return level_allowance_;
    }

    double pay() const override {
        return Employee::pay() + static_cast<double>(level_) * level_allowance_;
    }

    static std::string doc() {
        return "Developer subclass of Employee that adds an allowance per experience level.";
    }
};

static double total_payroll(const std::vector<const Employee*>& employees) {
    double total = 0.0;
    for (const Employee* emp : employees) {
        if (emp != nullptr) {
            total += emp->pay();
        }
    }
    return total;
}

static void test_pay_and_total_payroll() {
    const Employee base("Alex", 1000.0);
    const Manager mgr("Elena", 2000.0, 500.0);
    const Developer dev("Max", 1500.0, 3, 200.0);

    assert(std::abs(base.pay() - 1000.0) < 1e-9);
    assert(std::abs(mgr.pay() - 2500.0) < 1e-9);
    assert(std::abs(dev.pay() - 2100.0) < 1e-9);

    const std::vector<const Employee*> staff{&base, &mgr, &dev};
    assert(std::abs(total_payroll(staff) - 5600.0) < 1e-9);
}

static void test_dynamic_cast_and_polymorphism() {
    std::unique_ptr<Employee> e1 = std::make_unique<Manager>("Olga", 2200.0, 400.0);
    std::unique_ptr<Employee> e2 = std::make_unique<Developer>("Dmytro", 1800.0, 2, 300.0);

    assert(dynamic_cast<Manager*>(e1.get()) != nullptr);
    assert(dynamic_cast<Developer*>(e1.get()) == nullptr);
    assert(dynamic_cast<Developer*>(e2.get()) != nullptr);
    assert(dynamic_cast<Manager*>(e2.get()) == nullptr);

    assert(std::abs(e1->pay() - 2600.0) < 1e-9);
    assert(std::abs(e2->pay() - 2400.0) < 1e-9);
}

static void test_validation_and_docs() {
    bool bad_bonus_threw = false;
    try {
        Manager bad("Oleh", 1500.0, -100.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_bonus_threw = true;
    }
    assert(bad_bonus_threw);

    bool bad_level_threw = false;
    try {
        Developer bad("Ira", 1500.0, 0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_level_threw = true;
    }
    assert(bad_level_threw);

    assert(!Employee::doc().empty());
    assert(!Manager::doc().empty());
    assert(!Developer::doc().empty());
}

int main() {
    test_pay_and_total_payroll();
    test_dynamic_cast_and_polymorphism();
    test_validation_and_docs();
    return 0;
}