#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Student {
public:
    Student(const std::string& surname) : surname_(surname) {}

    void add_grade(double g) {
        if (g < 0.0 || g > 100.0) {
            throw std::invalid_argument("Grade must be in range [0, 100]");
        }
        grades_.push_back(g);
    }

    double average() const {
        if (grades_.empty()) {
            return 0.0;
        }
        double sum = 0.0;
        for (double g : grades_) {
            sum += g;
        }
        return sum / static_cast<double>(grades_.size());
    }

    double best() const {
        if (grades_.empty()) {
            return 0.0;
        }
        auto it = std::max_element(grades_.begin(), grades_.end());
        return *it;
    }

    bool has_debt() const {
        for (double g : grades_) {
            if (g < 60.0) {
                return true;
            }
        }
        return false;
    }

    const std::string& surname() const {
        return surname_;
    }

private:
    std::string surname_;
    std::vector<double> grades_;
};

void demo() {
    Student s1("Kovalenko");
    Student s2("Shevchenko");
    Student s3("Tkachenko");

    s1.add_grade(85.0);
    s1.add_grade(92.0);
    s1.add_grade(78.0);

    s2.add_grade(90.0);
    s2.add_grade(54.0);
    s2.add_grade(88.0);

    s3.add_grade(100.0);
    s3.add_grade(95.0);

    std::cout << s1.surname()
              << ": avg=" << s1.average()
              << " best=" << s1.best()
              << " debt=" << s1.has_debt() << "\n";

    std::cout << s2.surname()
              << ": avg=" << s2.average()
              << " best=" << s2.best()
              << " debt=" << s2.has_debt() << "\n";

    std::cout << s3.surname()
              << ": avg=" << s3.average()
              << " best=" << s3.best()
              << " debt=" << s3.has_debt() << "\n";
}

void run_tests() {
    Student empty("Empty");
    assert(std::fabs(empty.average() - 0.0) < 1e-9);
    assert(std::fabs(empty.best() - 0.0) < 1e-9);
    assert(!empty.has_debt());

    Student pass("Pass");
    pass.add_grade(60.0);
    pass.add_grade(80.0);
    pass.add_grade(95.0);
    assert(std::fabs(pass.average() - (235.0 / 3.0)) < 1e-9);
    assert(std::fabs(pass.best() - 95.0) < 1e-9);
    assert(!pass.has_debt());

    Student debt("Debt");
    debt.add_grade(70.0);
    debt.add_grade(59.9);
    assert(debt.has_debt());

    Student a("First");
    Student b("Second");
    a.add_grade(50.0);
    b.add_grade(90.0);
    assert(a.has_debt());
    assert(!b.has_debt());
    assert(std::fabs(b.average() - 90.0) < 1e-9);
}

int main() {
    demo();
    run_tests();
    return 0;
}