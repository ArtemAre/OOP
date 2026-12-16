#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
using namespace std;

static void chk_str(const string& s, const char* m) {
    if (s.empty()) throw invalid_argument(m);
}
class Duck {
    string phrase_;
public:
    explicit Duck(string p = "Quack!") : phrase_(move(p)) {
        chk_str(phrase_, "Empty phrase");
    }
    string quote() const { return "Duck: " + phrase_; }
    static string doc() { return "Duck with quote()."; }
};
class Robot {
    string id_;
public:
    explicit Robot(string id = "R-42") : id_(move(id)) {
        chk_str(id_, "Empty id");
    }
    string quote() const { return "Robot[" + id_ + "]: Affirmative."; }
    static string doc() { return "Robot with quote()."; }
};
class Person {
    string name_, line_;
public:
    Person(string n, string l) : name_(move(n)), line_(move(l)) {
        chk_str(name_, "Empty name"); chk_str(line_, "Empty line");
    }
    string quote() const { return name_ + ": \"" + line_ + "\""; }
    static string doc() { return "Person with quote()."; }
};
class Stone {
    double w_;
public:
    explicit Stone(double w = 1.0) : w_(w) {
        if (w_ <= 0.0) throw invalid_argument("Bad weight");
    }
    double weight() const { return w_; }
    static string doc() { return "Stone without quote()."; }
};
template <typename T, typename = void> struct has_quote : false_type {};
template <typename T>
struct has_quote<T, void_t<decltype(declval<const T&>().quote())>> : true_type {};
template <typename T> inline constexpr bool has_quote_v = has_quote<T>::value;

static string chorus_doc() { return "Collect quotes if quote() exists."; }
template <typename... Ts>
static vector<string> chorus(const vector<variant<Ts...>>& objs) {
    vector<string> out;
    for (const auto& item : objs) {
        visit([&out](const auto& obj) {
            if constexpr (has_quote_v<decay_t<decltype(obj)>>) {
                out.push_back(obj.quote());
            }
        }, item);
    }
    return out;
}
static void test_chorus_and_trait() {
    using Entity = variant<Duck, Robot, Person, Stone>;
    const vector<Entity> grp{
        Duck("Quack quack"), Stone(2.5), Robot("TX-9"),
        Person("Tar", "Keep moving forward."), Stone(0.8)
    };
    const auto res = chorus(grp);
    assert(res.size() == 3 && res[0] == "Duck: Quack quack");
    assert(res[1] == "Robot[TX-9]: Affirmative.");
    assert(res[2] == "Tar: \"Keep moving forward.\"");
    assert(has_quote_v<Duck> && has_quote_v<Robot> && has_quote_v<Person>);
    assert(!has_quote_v<Stone>);
}
static void test_chorus_err_and_docs() {
    using Entity = variant<Duck, Robot, Person, Stone>;
    const vector<Entity> stones{Stone(1.0), Stone(3.0)};
    assert(chorus(stones).empty());
    bool err = false;
    try { Duck b(""); (void)b; } catch (...) { err = true; }
    assert(err && !Duck::doc().empty() && !Robot::doc().empty());
    assert(!Person::doc().empty() && !Stone::doc().empty() && !chorus_doc().empty());
}
int main() {
    test_chorus_and_trait(); test_chorus_err_and_docs();
    using Entity = variant<Duck, Robot, Person, Stone>;
    const vector<Entity> ens{
        Duck(), Robot("Unit-7"), Stone(4.2), Person("Olena", "Focus.")
    };
    for (const auto& line : chorus(ens)) cout << line << "\n";
    return 0;
}