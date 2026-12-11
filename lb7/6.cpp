#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

template <typename Entity>
class Repository {
protected:
    Repository() = default;

public:
    virtual ~Repository() = default;

    virtual void add(const Entity& entity) = 0;

    virtual Entity get(int id) const = 0;

    virtual std::vector<Entity> all() const = 0;

    virtual void remove(int id) = 0;

    static std::string doc() {
        return "Abstract repository interface defining add(), get(), all(), and remove() by id.";
    }
};

class Student {
private:
    int id_;
    std::string name_;

public:
    Student(int id, std::string name) : id_(id), name_(std::move(name)) {
        if (id_ <= 0) {
            throw std::invalid_argument("Student id must be positive");
        }
        if (name_.empty()) {
            throw std::invalid_argument("Student name cannot be empty");
        }
    }

    int id() const {
        return id_;
    }

    const std::string& name() const {
        return name_;
    }

    bool operator==(const Student& other) const {
        return id_ == other.id_ && name_ == other.name_;
    }

    static std::string doc() {
        return "Entity class representing a student with a positive id and non-empty name.";
    }
};

class InMemoryRepository : public Repository<Student> {
private:
    std::unordered_map<int, Student> items_;
    std::vector<int> order_;

public:
    InMemoryRepository() = default;

    void add(const Student& entity) override {
        if (items_.find(entity.id()) != items_.end()) {
            throw std::invalid_argument("Duplicate student id: " + std::to_string(entity.id()));
        }
        items_.emplace(entity.id(), entity);
        order_.push_back(entity.id());
    }

    Student get(int id) const override {
        const auto it = items_.find(id);
        if (it == items_.end()) {
            throw std::out_of_range("Student not found with id: " + std::to_string(id));
        }
        return it->second;
    }

    std::vector<Student> all() const override {
        std::vector<Student> result;
        result.reserve(order_.size());
        for (int id : order_) {
            result.push_back(items_.at(id));
        }
        return result;
    }

    void remove(int id) override {
        const auto it = items_.find(id);
        if (it == items_.end()) {
            throw std::out_of_range("Cannot remove missing student with id: " + std::to_string(id));
        }
        items_.erase(it);
        for (auto pos = order_.begin(); pos != order_.end(); ++pos) {
            if (*pos == id) {
                order_.erase(pos);
                break;
            }
        }
    }

    static std::string doc() {
        return "In-memory implementation of Repository<Student> rejecting duplicate ids.";
    }
};

static void test_repository_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<Repository<Student>>);
    static_assert(!std::is_constructible_v<Repository<Student>>);
    assert(!Repository<Student>::doc().empty());
    assert(!Student::doc().empty());
    assert(!InMemoryRepository::doc().empty());
}

static void test_crud_and_all_order() {
    InMemoryRepository repo;
    repo.add(Student(1, "Anna"));
    repo.add(Student(2, "Bohdan"));
    repo.add(Student(3, "Olena"));

    assert(repo.get(2).name() == "Bohdan");

    const std::vector<Student> list = repo.all();
    assert(list.size() == 3);
    assert(list[0].id() == 1);
    assert(list[1].id() == 2);
    assert(list[2].id() == 3);

    repo.remove(2);
    assert(repo.all().size() == 2);
    assert(repo.all()[0].id() == 1);
    assert(repo.all()[1].id() == 3);
}

static void test_duplicate_id_and_missing_id() {
    InMemoryRepository repo;
    repo.add(Student(10, "Tarasa"));

    bool duplicate_threw = false;
    try {
        repo.add(Student(10, "Other"));
    } catch (const std::invalid_argument&) {
        duplicate_threw = true;
    }
    assert(duplicate_threw);

    bool missing_get_threw = false;
    try {
        (void)repo.get(999);
    } catch (const std::out_of_range&) {
        missing_get_threw = true;
    }
    assert(missing_get_threw);

    bool missing_remove_threw = false;
    try {
        repo.remove(999);
    } catch (const std::out_of_range&) {
        missing_remove_threw = true;
    }
    assert(missing_remove_threw);
}

int main() {
    test_repository_abstract_and_docstrings();
    test_crud_and_all_order();
    test_duplicate_id_and_missing_id();

    std::unique_ptr<Repository<Student>> repo = std::make_unique<InMemoryRepository>();
    repo->add(Student(101, "Ivan"));
    repo->add(Student(102, "Maria"));
    repo->add(Student(103, "Denys"));
    repo->remove(102);

    std::cout << "Fetched #103: " << repo->get(103).name() << "\n";
    for (const Student& s : repo->all()) {
        std::cout << "Student(" << s.id() << ", " << s.name() << ")\n";
    }

    return 0;
}