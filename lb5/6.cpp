#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Person {
private:
    std::string surname_;
    int age_;

public:
    Person(std::string surname, int age)
        : surname_(std::move(surname)), age_(age) {
        if (surname_.empty()) {
            throw std::invalid_argument("Surname cannot be empty");
        }
        if (age_ < 0) {
            throw std::invalid_argument("Age cannot be negative");
        }
    }

    virtual ~Person() = default;

    const std::string& surname() const {
        return surname_;
    }

    int age() const {
        return age_;
    }

    virtual std::string info() const {
        std::ostringstream oss;
        oss << "Surname: " << surname_ << ", Age: " << age_;
        return oss.str();
    }

    static std::string doc() {
        return "Base class representing a person with surname, age, and info().";
    }
};

class Student : public Person {
private:
    std::string group_;

public:
    Student(std::string surname, int age, std::string group)
        : Person(std::move(surname), age), group_(std::move(group)) {
        if (group_.empty()) {
            throw std::invalid_argument("Group cannot be empty");
        }
    }

    const std::string& group() const {
        return group_;
    }

    std::string info() const override {
        return Person::info() + ", Group: " + group_;
    }

    static std::string doc() {
        return "Student subclass of Person with study group and extended info().";
    }
};

class Teacher : public Person {
private:
    std::string department_;

public:
    Teacher(std::string surname, int age, std::string department)
        : Person(std::move(surname), age), department_(std::move(department)) {
        if (department_.empty()) {
            throw std::invalid_argument("Department cannot be empty");
        }
    }

    const std::string& department() const {
        return department_;
    }

    std::string info() const override {
        return Person::info() + ", Department: " + department_;
    }

    static std::string doc() {
        return "Teacher subclass of Person with department and extended info().";
    }
};

template <typename Target>
bool isinstance(const Person* person) {
    return person != nullptr && dynamic_cast<const Target*>(person) != nullptr;
}

static std::vector<const Student*> get_students(const std::vector<const Person*>& people) {
    std::vector<const Student*> students;
    for (const Person* person : people) {
        if (isinstance<Student>(person)) {
            students.push_back(dynamic_cast<const Student*>(person));
        }
    }
    return students;
}

static void test_info_and_filtering() {
    const Person p("Koval", 40);
    const Student s1("Bondar", 19, "CS-21");
    const Teacher t1("Melnyk", 52, "Applied Mathematics");
    const Student s2("Tkachenko", 20, "CS-21");

    assert(p.info() == "Surname: Koval, Age: 40");
    assert(s1.info() == "Surname: Bondar, Age: 19, Group: CS-21");
    assert(t1.info() == "Surname: Melnyk, Age: 52, Department: Applied Mathematics");

    const std::vector<const Person*> people{&p, &s1, &t1, &s2};
    const std::vector<const Student*> students = get_students(people);

    assert(students.size() == 2);
    assert(students[0] == &s1);
    assert(students[1] == &s2);
    assert(students[0]->group() == "CS-21");
}

static void test_dynamic_cast_and_isinstance() {
    std::unique_ptr<Person> ptr = std::make_unique<Student>("Shevchenko", 18, "IT-11");

    assert(isinstance<Student>(ptr.get()));
    assert(!isinstance<Teacher>(ptr.get()));
    assert(dynamic_cast<Student*>(ptr.get()) != nullptr);
    assert(dynamic_cast<Teacher*>(ptr.get()) == nullptr);
}

static void test_validation_and_docs() {
    bool bad_age_threw = false;
    try {
        Person bad("Ivanenko", -1);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_age_threw = true;
    }
    assert(bad_age_threw);

    bool bad_group_threw = false;
    try {
        Student bad("Sydorenko", 18, "");
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_group_threw = true;
    }
    assert(bad_group_threw);

    assert(!Person::doc().empty());
    assert(!Student::doc().empty());
    assert(!Teacher::doc().empty());
}

int main() {
    test_info_and_filtering();
    test_dynamic_cast_and_isinstance();
    test_validation_and_docs();
    return 0;
}