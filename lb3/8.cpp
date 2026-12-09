#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

class Student {
public:
    Student(int id, const string& name) : _id(id), _name("") {
        if (_id <= 0) {
            throw invalid_argument("Student ID must be positive");
        }
        set_name(name);
    }

    int id() const {
        return _id;
    }

    const string name() const {
        return _name;
    }

    void set_name(const string& value) {
        if (value.empty()) {
            throw invalid_argument("Student name cannot be empty");
        }
        _name = value;
    }

    void add_grade(int grade) {
        if (grade < 0 || grade > 100) {
            throw invalid_argument("Grade must be between 0 and 100");
        }
        _grades.push_back(grade);
    }

    auto grades() const {
        return tuple<vector<int>>(_grades);
    }

private:
    const int _id;
    string _name;
    vector<int> _grades;
};

void demo() {
    Student s(101, "Mykola");
    s.add_grade(88);
    s.add_grade(95);

    cout << "ID: " << s.id() << ", Name: " << s.name() << "\n";
    const auto& g_tuple = s.grades();
    cout << "Grades:";
    for (int g : get<0>(g_tuple)) {
        cout << " " << g;
    }
    cout << "\n";
}

void run_tests() {
    Student s(1, "Anna");
    assert(s.id() == 1);
    assert(s.name() == "Anna");
    assert(get<0>(s.grades()).empty());

    s.add_grade(75);
    s.add_grade(90);
    assert(get<0>(s.grades()).size() == 2);
    assert(get<0>(s.grades())[0] == 75);
    assert(get<0>(s.grades())[1] == 90);

    auto snapshot = s.grades();
    get<0>(snapshot).push_back(100);
    assert(get<0>(s.grades()).size() == 2);

    s.set_name("Anna K.");
    assert(s.name() == "Anna K.");

    bool bad_id = false;
    try {
        Student invalid(0, "Test");
    } catch (const invalid_argument&) {
        bad_id = true;
    }
    assert(bad_id);

    bool bad_name = false;
    try {
        s.set_name("");
    } catch (const invalid_argument&) {
        bad_name = true;
    }
    assert(bad_name);

    bool bad_grade = false;
    try {
        s.add_grade(105);
    } catch (const invalid_argument&) {
        bad_grade = true;
    }
    assert(bad_grade);
}

int main() {
    demo();
    run_tests();
    return 0;
}