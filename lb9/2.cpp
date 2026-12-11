#include <cassert>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class DomainError : public std::logic_error {
public:
    explicit DomainError(const std::string& message)
        : std::logic_error(message) {}

    static std::string doc() {
        return "Common base exception class for domain and validation errors.";
    }
};

class ValidationError : public DomainError {
private:
    std::string field_;
    std::string detail_message_;

    static std::string format_message(const std::string& field, const std::string& message) {
        return "Validation failed on '" + field + "': " + message;
    }

public:
    ValidationError(std::string field, std::string message)
        : DomainError(format_message(field, message)),
          field_(std::move(field)),
          detail_message_(std::move(message)) {}

    const std::string& field() const {
        return field_;
    }

    const std::string& detail_message() const {
        return detail_message_;
    }

    static std::string doc() {
        return "Exception derived from DomainError storing offending field name and validation message.";
    }
};

struct UserInput {
    std::string name;
    int age = 0;
    std::string email;

    static std::string doc() {
        return "Input record holding user name, age, and email for validation.";
    }
};

static std::string collect_errors_doc() {
    return "Evaluates name, age (0..150), and email (contains '@') and returns a vector of all ValidationError instances.";
}

static std::vector<ValidationError> collect_errors(const UserInput& data) {
    std::vector<ValidationError> errors;

    if (data.name.empty()) {
        errors.emplace_back("name", "Name must not be empty");
    }

    if (data.age < 0 || data.age > 150) {
        errors.emplace_back("age", "Age must be between 0 and 150");
    }

    if (data.email.find('@') == std::string::npos) {
        errors.emplace_back("email", "Email must contain '@'");
    }

    return errors;
}

static std::string validate_user_doc() {
    return "Validates user data and throws ValidationError on the first invalid field in order: name, age, email.";
}

static void validate_user(const UserInput& data) {
    const std::vector<ValidationError> errors = collect_errors(data);
    if (!errors.empty()) {
        throw errors.front();
    }
}

static void test_valid_user_and_docstrings() {
    assert(!DomainError::doc().empty());
    assert(!ValidationError::doc().empty());
    assert(!UserInput::doc().empty());
    assert(!collect_errors_doc().empty());
    assert(!validate_user_doc().empty());

    const UserInput valid{"Olena", 21, "olena@example.org"};
    validate_user(valid);
    assert(collect_errors(valid).empty());
}

static void test_validate_user_throws_first_invalid_field() {
    const UserInput bad_all{"", -5, "invalid-email"};

    bool threw_validation = false;
    std::string first_field;
    std::string first_msg;

    try {
        validate_user(bad_all);
    } catch (const ValidationError& ex) {
        threw_validation = true;
        first_field = ex.field();
        first_msg = ex.detail_message();
    }

    assert(threw_validation);
    assert(first_field == "name");
    assert(!first_msg.empty());

    bool caught_via_base = false;
    try {
        validate_user({"Valid Name", 200, "no-at"});
    } catch (const DomainError& base_ex) {
        caught_via_base = true;
        const auto* ve = dynamic_cast<const ValidationError*>(&base_ex);
        assert(ve != nullptr);
        assert(ve->field() == "age");
    }
    assert(caught_via_base);
}

static void test_collect_errors_returns_all_issues() {
    const UserInput bad_two{"", 25, "bad.email"};
    const std::vector<ValidationError> errs = collect_errors(bad_two);

    assert(errs.size() == 2);
    assert(errs[0].field() == "name");
    assert(errs[1].field() == "email");

    const UserInput bad_three{"", 151, "missing"};
    const std::vector<ValidationError> all_three = collect_errors(bad_three);
    assert(all_three.size() == 3);
    assert(all_three[0].field() == "name");
    assert(all_three[1].field() == "age");
    assert(all_three[2].field() == "email");
}

int main() {
    test_valid_user_and_docstrings();
    test_validate_user_throws_first_invalid_field();
    test_collect_errors_returns_all_issues();

    const UserInput sample{"", 170, "user.domain.com"};
    try {
        validate_user(sample);
    } catch (const ValidationError& first_err) {
        std::cout << "validate_user threw on field '" << first_err.field()
                  << "': " << first_err.detail_message() << "\n";
    }

    const std::vector<ValidationError> all_errs = collect_errors(sample);
    std::cout << "collect_errors found " << all_errs.size() << " issue(s):\n";
    for (const ValidationError& err : all_errs) {
        std::cout << "  [" << err.field() << "] " << err.detail_message() << "\n";
    }

    return 0;
}