#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Person {
public:
    Person(const string& name, int age) : _name(""), _age(0) {
        set_name(name);
        set_age(age);
    }

    const string& name() const {
        return _name;
    }

    void set_name(const string& value) {
        string trimmed = trim(value);
        if (trimmed.empty()) {
            throw invalid_argument("Name cannot be empty or whitespace-only");
        }
        _name = trimmed;
    }

    int age() const {
        return _age;
    }

    void set_age(int value) {
        if (value < 0 || value > 150) {
            throw invalid_argument("Age must be between 0 and 150");
        }
        _age = value;
    }

    bool is_adult() const {
        return _age >= 18;
    }

private:
    static string trim(const string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            return "";
        }
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    string _name;
    int _age;
};

void demo() {
    Person p("  Олена Коваль  ", 22);
    cout << "Name: " << p.name() << ", Age: " << p.age()
         << ", Adult: " << (p.is_adult() ? "yes" : "no") << "\n";

    p.set_age(16);
    cout << "Updated age: " << p.age()
         << ", Adult: " << (p.is_adult() ? "yes" : "no") << "\n";
}

void run_tests() {
    Person p("  Іван  ", 18);
    assert(p.name() == "Іван");
    assert(p.age() == 18);
    assert(p.is_adult());

    p.set_age(17);
    assert(p.age() == 17);
    assert(!p.is_adult());

    p.set_age(0);
    assert(p.age() == 0);
    assert(!p.is_adult());

    p.set_age(150);
    assert(p.age() == 150);
    assert(p.is_adult());

    bool bad_name = false;
    try {
        p.set_name("   \t\n  ");
    } catch (const invalid_argument&) {
        bad_name = true;
    }
    assert(bad_name);

    bool bad_age_low = false;
    try {
        p.set_age(-1);
    } catch (const invalid_argument&) {
        bad_age_low = true;
    }
    assert(bad_age_low);

    bool bad_age_high = false;
    try {
        p.set_age(151);
    } catch (const invalid_argument&) {
        bad_age_high = true;
    }
    assert(bad_age_high);
}

int main() {
    demo();
    run_tests();
    return 0;
}