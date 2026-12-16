#include <cassert>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

static void check_nonempty(const std::string& v, const char* msg) {
    if (v.empty()) throw std::invalid_argument(msg);
}

class Person {
    std::string surname_;
    int age_;
public:
    Person(std::string surname, int age)
        : surname_(std::move(surname)), age_(age) {
        check_nonempty(surname_, "Empty surname");
        if (age_ < 0) throw std::invalid_argument("Negative age");
    }
    virtual ~Person() = default;
    const std::string& surname() const { return surname_; }
    int age() const { return age_; }
    virtual std::string info() const {
        return "Surname: " + surname_ + ", Age: " + std::to_string(age_);
    }
    static std::string doc() { return "Base class for person."; }
};
class Student : public Person {
    std::string group_;
public:
    Student(std::string surname, int age, std::string group)
        : Person(std::move(surname), age), group_(std::move(group)) {
        check_nonempty(group_, "Empty group");
    }
    const std::string& group() const { return group_; }
    std::string info() const override {
        return Person::info() + ", Group: " + group_;
    }
    static std::string doc() { return "Student subclass of Person."; }
};
class Teacher : public Person {
    std::string dept_;
public:
    Teacher(std::string surname, int age, std::string dept)
        : Person(std::move(surname), age), dept_(std::move(dept)) {
        check_nonempty(dept_, "Empty department");
    }
    const std::string& department() const { return dept_; }
    std::string info() const override {
        return Person::info() + ", Department: " + dept_;
    }
    static std::string doc() { return "Teacher subclass of Person."; }
};

template <typename Target>
bool isinstance(const Person* p) {
    return p != nullptr && dynamic_cast<const Target*>(p) != nullptr;
}

static std::vector<const Student*> get_students(
    const std::vector<const Person*>& people) {
    std::vector<const Student*> res;
    for (const Person* p : people) {
        if (isinstance<Student>(p)) {
            res.push_back(dynamic_cast<const Student*>(p));}}
    return res;}
static void test_people_and_filter() {
    const Person p("Koval", 40);
    const Student s1("Bondar", 19, "CS-21");
    const Teacher t1("Melnyk", 52, "Applied Mathematics");
    const Student s2("Tkachenko", 20, "CS-21");
    assert(p.info() == "Surname: Koval, Age: 40");
    assert(s1.info() == "Surname: Bondar, Age: 19, Group: CS-21");
    assert(t1.info() ==
           "Surname: Melnyk, Age: 52, Department: Applied Mathematics");
    const std::vector<const Person*> people{&p, &s1, &t1, &s2};
    const auto studs = get_students(people);
    assert(studs.size() == 2 && studs[0] == &s1 && studs[1] == &s2);
    assert(studs[0]->group() == "CS-21");
    std::unique_ptr<Person> ptr =
        std::make_unique<Student>("Shevchenko", 18, "IT-11");
    assert(isinstance<Student>(ptr.get()) && !isinstance<Teacher>(ptr.get()));
    assert(dynamic_cast<Student*>(ptr.get()) != nullptr);
    assert(dynamic_cast<Teacher*>(ptr.get()) == nullptr);
}
static void test_person_errors_and_docs() {
    bool e1 = false, e2 = false;
    try { Person bad("Ivanenko", -1); (void)bad; }
    catch (const std::invalid_argument&) { e1 = true; }
    try { Student bad("Sydorenko", 18, ""); (void)bad; }
    catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2);
    assert(!Person::doc().empty() && !Student::doc().empty());
    assert(!Teacher::doc().empty());}
int main() {
    test_people_and_filter();
    test_person_errors_and_docs();
    return 0;
}