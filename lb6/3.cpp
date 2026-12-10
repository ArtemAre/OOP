#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

class Duck {
private:
    std::string phrase_;

public:
    explicit Duck(std::string phrase = "Quack!") : phrase_(std::move(phrase)) {
        if (phrase_.empty()) {
            throw std::invalid_argument("Duck phrase cannot be empty");
        }
    }

    std::string quote() const {
        return "Duck: " + phrase_;
    }

    static std::string doc() {
        return "Duck class with quote() method and no shared base class.";
    }
};

class Robot {
private:
    std::string unit_id_;

public:
    explicit Robot(std::string unit_id = "R-42") : unit_id_(std::move(unit_id)) {
        if (unit_id_.empty()) {
            throw std::invalid_argument("Robot unit_id cannot be empty");
        }
    }

    std::string quote() const {
        return "Robot[" + unit_id_ + "]: Affirmative.";
    }

    static std::string doc() {
        return "Robot class with quote() method and no shared base class.";
    }
};

class Person {
private:
    std::string name_;
    std::string line_;

public:
    Person(std::string name, std::string line)
        : name_(std::move(name)), line_(std::move(line)) {
        if (name_.empty() || line_.empty()) {
            throw std::invalid_argument("Person name and line cannot be empty");
        }
    }

    std::string quote() const {
        return name_ + ": \"" + line_ + "\"";
    }

    static std::string doc() {
        return "Person class with quote() method and no shared base class.";
    }
};

class Stone {
private:
    double weight_;

public:
    explicit Stone(double weight = 1.0) : weight_(weight) {
        if (weight_ <= 0.0) {
            throw std::invalid_argument("Stone weight must be positive");
        }
    }

    double weight() const {
        return weight_;
    }

    static std::string doc() {
        return "Stone class without a quote() method.";
    }
};

template <typename T, typename = void>
struct has_quote : std::false_type {};

template <typename T>
struct has_quote<T, std::void_t<decltype(std::declval<const T&>().quote())>>
    : std::true_type {};

template <typename T>
inline constexpr bool has_quote_v = has_quote<T>::value;

static std::string chorus_doc() {
    return "Collects quote() strings from objects that provide quote(), skipping objects without it.";
}

template <typename... Ts>
static std::vector<std::string> chorus(const std::vector<std::variant<Ts...>>& objs) {
    std::vector<std::string> quotes;
    quotes.reserve(objs.size());
    for (const auto& item : objs) {
        std::visit([&quotes](const auto& obj) {
            using ObjType = std::decay_t<decltype(obj)>;
            if constexpr (has_quote_v<ObjType>) {
                quotes.push_back(obj.quote());
            }
        }, item);
    }
    return quotes;
}

static void test_quotes_and_chorus_filtering() {
    using Entity = std::variant<Duck, Robot, Person, Stone>;
    const std::vector<Entity> group{
        Duck("Quack quack"),
        Stone(2.5),
        Robot("TX-9"),
        Person("Tar", "Keep moving forward."),
        Stone(0.8)
    };

    const std::vector<std::string> result = chorus(group);
    assert(result.size() == 3);
    assert(result[0] == "Duck: Quack quack");
    assert(result[1] == "Robot[TX-9]: Affirmative.");
    assert(result[2] == "Tar: \"Keep moving forward.\"");
}

static void test_has_quote_trait() {
    assert(has_quote_v<Duck>);
    assert(has_quote_v<Robot>);
    assert(has_quote_v<Person>);
    assert(!has_quote_v<Stone>);
}

static void test_empty_and_validation_and_docs() {
    using Entity = std::variant<Duck, Robot, Person, Stone>;
    const std::vector<Entity> only_stones{Stone(1.0), Stone(3.0)};
    assert(chorus(only_stones).empty());

    bool threw = false;
    try {
        Duck bad("");
        (void)bad;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    assert(!Duck::doc().empty());
    assert(!Robot::doc().empty());
    assert(!Person::doc().empty());
    assert(!Stone::doc().empty());
    assert(!chorus_doc().empty());
}

int main() {
    test_quotes_and_chorus_filtering();
    test_has_quote_trait();
    test_empty_and_validation_and_docs();

    using Entity = std::variant<Duck, Robot, Person, Stone>;
    const std::vector<Entity> ensemble{
        Duck(),
        Robot("Unit-7"),
        Stone(4.2),
        Person("Olena", "Focus on first principles.")
    };

    for (const std::string& line : chorus(ensemble)) {
        std::cout << line << "\n";
    }

    return 0;
}