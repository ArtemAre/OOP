#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Employee {
public:
    inline static int count{};

    Employee(const string& name = "Unknown", double salary = 10000.0)
        : name(name), salary(salary) {
        ++count;
    }

    void raise_salary(double percent) {
        salary += salary * (percent / 100.0);
    }

    static int get_count() {
        return count;
    }

    static double calc_raise(double base_salary, double percent) {
        return base_salary * (1.0 + percent / 100.0);
    }

    string name;
    double salary;
};

void demo() {
    Employee e1("Oleg", 12000.0);
    Employee e2("Ira");
    Employee e3("Max", 15000.0);

    e1.raise_salary(10.0);
    e2.raise_salary(25.0);

    cout << e1.name << ": " << e1.salary << "\n";
    cout << e2.name << ": " << e2.salary << "\n";
    cout << e3.name << ": " << e3.salary << "\n";
    cout << "Total count: " << Employee::get_count() << "\n";
}

void run_tests() {
    int before = Employee::get_count();

    Employee a("TestA");
    assert(fabs(a.salary - 10000.0) < 1e-9);
    a.raise_salary(15.0);
    assert(fabs(a.salary - 11500.0) < 1e-9);

    Employee b("TestB", 20000.0);
    b.raise_salary(-10.0);
    assert(fabs(b.salary - 18000.0) < 1e-9);
    assert(fabs(a.salary - 11500.0) < 1e-9);

    assert(Employee::get_count() == before + 2);
    assert(fabs(Employee::calc_raise(10000.0, 20.0) - 12000.0) < 1e-9);
}

int main() {
    demo();
    run_tests();
    return 0;
}