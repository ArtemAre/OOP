#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class DomainError : public std::logic_error {
public:
    explicit DomainError(const std::string& m) : std::logic_error(m) {}
    static std::string doc() { return "Base DomainError."; }
};
class ValidationError : public DomainError {
    std::string field_, detail_;
public:
    ValidationError(std::string f, std::string m)
        : DomainError("Field '" + f + "': " + m),
          field_(std::move(f)), detail_(std::move(m)) {}
    const std::string& field() const { return field_; }
    const std::string& detail() const { return detail_; }
    static std::string doc() { return "ValidationError."; }
};
struct UserInput {
    std::string name;
    int age = 0;
    std::string email;
    static std::string doc() { return "UserInput record."; }
};
static std::vector<ValidationError> collect_errors(const UserInput& d) {
    std::vector<ValidationError> out;
    if (d.name.empty()) out.emplace_back("name", "Empty name");
    if (d.age < 0 || d.age > 150) out.emplace_back("age", "Age 0..150");
    if (d.email.find('@') == std::string::npos)
        out.emplace_back("email", "Missing '@'");
    return out;
}
static void validate_user(const UserInput& d) {
    auto errs = collect_errors(d);
    if (!errs.empty()) throw errs.front();
}
static void test_valid() {
    assert(!DomainError::doc().empty() && !ValidationError::doc().empty());
    assert(!UserInput::doc().empty());
    UserInput ok{"Olena", 21, "olena@example.org"};
    validate_user(ok);
    assert(collect_errors(ok).empty());
}
static void test_first_err() {
    UserInput bad{"", -5, "no-at"};
    bool got = false; std::string fld;
    try { validate_user(bad); }
    catch (const ValidationError& e) { got = true; fld = e.field(); }
    assert(got && fld == "name");
    bool base_ok = false;
    try { validate_user({"N", 200, "x"}); }
    catch (const DomainError& b) {
        auto* v = dynamic_cast<const ValidationError*>(&b);
        base_ok = (v && v->field() == "age");
    }
    assert(base_ok);
}
static void test_all_errs() {
    auto e2 = collect_errors({"", 25, "bad"});
    assert(e2.size() == 2 && e2[0].field() == "name");
    assert(e2[1].field() == "email");
    auto e3 = collect_errors({"", 151, "bad"});
    assert(e3.size() == 3 && e3[1].field() == "age");
}
int main() {
    test_valid(); test_first_err(); test_all_errs();
    UserInput s{"", 170, "user.domain.com"};
    try { validate_user(s); }
    catch (const ValidationError& e) {
        std::cout << "First: [" << e.field() << "] " << e.detail() << "\n";
    }
    auto all = collect_errors(s);
    std::cout << "Total issues: " << all.size() << "\n";
    return 0;
}