#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

class Person {
public:
    Person(const string& first_name = "Name", const string& last_name = "Surname")
        : first_name(first_name), last_name(last_name) {}

    static Person from_full_name(const string& full) {
        istringstream iss(full);
        string first, last, extra;
        if (!(iss >> first >> last) || (iss >> extra)) {
            throw invalid_argument("Expected 'First Last'");
        }
        return Person(first, last);
    }

    string full_name() const {
        return first_name + " " + last_name;
    }

    string initials() const {
        string result;
        if (!first_name.empty()) {
            result += (char)toupper(first_name[0]);
            result += ".";
        }
        if (!last_name.empty()) {
            result += (char)toupper(last_name[0]);
            result+=".";
        }
        return result;
    }

    string first_name;
    string last_name;

private:
};

void demo() {
    
    Person p1;
    Person p2 = Person::from_full_name("Іван Коваль");
    Person p3("Олена", "Шевченко");

    cout << p1.full_name() << " (" << p1.initials() << ")\n";
    cout << p2.full_name() << " (" << p2.initials() << ")\n";
    cout << p3.full_name() << " (" << p3.initials() << ")\n";
}

void run_tests() {
    Person def;
    assert(def.full_name() == "Name Surname");
    assert(def.initials() == "N.S.");
    Person ivan = Person::from_full_name("Ivan Koval");
    
    assert(ivan.first_name == "Ivan");
    assert(ivan.last_name == "Koval");
    assert(ivan.full_name() == "Ivan Koval");
    assert(ivan.initials() == "I.K.");

    Person anna("Anna", "Koval");
    assert(anna.full_name() == "Anna Koval");
    assert(anna.initials() == "A.K.");
    assert(anna.full_name() != ivan.full_name());

    bool threw = false;
    try {
        Person::from_full_name("OnlyOneWord");
    } catch (const invalid_argument&) {
        threw = true;
    }
    assert(threw);
    
}

int main() {
    demo();
    run_tests();
    return 0;
}