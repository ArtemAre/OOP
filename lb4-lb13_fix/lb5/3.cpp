#include <cassert>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

static void check_rate(double v, const char* msg) {
    if (!std::isfinite(v) || v < 0.0) throw std::invalid_argument(msg);
}

class Employee {
    std::string name_;
    double rate_;

public:
    Employee(std::string name, double rate)
        : name_(std::move(name)), rate_(rate) {
        if (name_.empty()) throw std::invalid_argument("Empty name");
        check_rate(rate_, "Invalid base rate");
    }
    virtual ~Employee() = default;
    const std::string& name() const { return name_; }
    double base_rate() const { return rate_; }
    virtual double pay() const { return rate_; }
    static std::string doc() {
        return "Base employee class with name, base rate, and pay().";
    }
};

class Manager : public Employee {
    double bonus_;
public:
    Manager(std::string name, double rate, double bonus)
        : Employee(std::move(name), rate), bonus_(bonus) {
        check_rate(bonus_, "Invalid bonus");
    }
    double bonus() const { return bonus_; }
    double pay() const override { return Employee::pay() + bonus_; }
    static std::string doc() { return "Manager subclass adding bonus."; }
};
class Developer : public Employee {
    int level_;
    double allowance_ = 250.0;
public:
    Developer(std::string name, double rate, int level)
        : Employee(std::move(name), rate), level_(level) {
        if (level_ < 1) throw std::invalid_argument("Level must be >= 1");
    }
    int level() const { return level_; }
    double level_allowance() const { return allowance_; }
    void set_level_allowance(double v) {
        check_rate(v, "Invalid allowance"); allowance_ = v;
    }
    double pay() const override {
        return Employee::pay() + static_cast<double>(level_) * allowance_;
    }
    static std::string doc() { return "Developer subclass with level pay."; }
};
static double total_payroll(const std::vector<const Employee*>& staff) {
    double sum = 0.0;
    for (const Employee* e : staff) if (e != nullptr) sum += e->pay();
    return sum;
}
static void test_payroll_and_cast() {
    const Employee base("Alex", 1000.0);
    const Manager mgr("Elena", 2000.0, 500.0);
    Developer dev("Max", 1500.0, 3);
    dev.set_level_allowance(200.0);
    assert(std::abs(base.pay() - 1000.0) < 1e-9);
    assert(std::abs(mgr.pay() - 2500.0) < 1e-9 && std::abs(dev.pay() - 2100.0) < 1e-9);
    const std::vector<const Employee*> staff{&base, &mgr, &dev};
    assert(std::abs(total_payroll(staff) - 5600.0) < 1e-9);

    std::unique_ptr<Employee> e1 = std::make_unique<Manager>("Olga", 2200.0, 400.0);
    auto d2 = std::make_unique<Developer>("Dmytro", 1800.0, 2);
    d2->set_level_allowance(300.0);
    std::unique_ptr<Employee> e2 = std::move(d2);
    assert(dynamic_cast<Manager*>(e1.get()) != nullptr);
    assert(dynamic_cast<Developer*>(e1.get()) == nullptr);
    assert(dynamic_cast<Developer*>(e2.get()) != nullptr);
    assert(std::abs(e1->pay() - 2600.0) < 1e-9 && std::abs(e2->pay() - 2400.0) < 1e-9);
}
static void test_emp_errors_and_docs() {
    bool e1 = false, e2 = false;
    try { Manager bad("Oleh", 1500.0, -100.0); (void)bad; }
    catch (const std::invalid_argument&) { e1 = true; }
    try { Developer bad("Ira", 1500.0, 0); (void)bad; }
    catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2);
    assert(!Employee::doc().empty() && !Manager::doc().empty());
    assert(!Developer::doc().empty());
}
int main() {
    test_payroll_and_cast();
    test_emp_errors_and_docs();
    return 0;
}