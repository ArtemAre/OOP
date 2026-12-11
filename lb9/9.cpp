#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>

class DomainError : public std::logic_error {
public:
    explicit DomainError(const std::string& message)
        : std::logic_error(message) {}

    static std::string doc() {
        return "Common base exception class for result and domain errors.";
    }
};

template <typename E>
class UnwrapError : public DomainError {
private:
    E error_value_;

    static std::string format_message(const E& err) {
        if constexpr (std::is_base_of_v<std::exception, E>) {
            return std::string("Attempted to unwrap Err result: ") + err.what();
        } else if constexpr (std::is_convertible_v<E, std::string>) {
            return std::string("Attempted to unwrap Err result: ") + std::string(err);
        } else {
            return "Attempted to unwrap Err result";
        }
    }

public:
    explicit UnwrapError(E error_value)
        : DomainError(format_message(error_value)),
          error_value_(std::move(error_value)) {}

    const E& error_value() const {
        return error_value_;
    }

    static std::string doc() {
        return "Exception derived from DomainError storing the contained error attribute when unwrap() fails.";
    }
};

template <typename T, typename E>
class Result {
private:
    struct OkTag {
        T value;
    };

    struct ErrTag {
        E error;
    };

    std::variant<OkTag, ErrTag> state_;

    explicit Result(OkTag ok_val) : state_(std::move(ok_val)) {}
    explicit Result(ErrTag err_val) : state_(std::move(err_val)) {}

public:
    static Result ok(T value) {
        return Result(OkTag{std::move(value)});
    }

    static Result err(E error) {
        return Result(ErrTag{std::move(error)});
    }

    bool is_ok() const {
        return std::holds_alternative<OkTag>(state_);
    }

    bool is_err() const {
        return std::holds_alternative<ErrTag>(state_);
    }

    const T& unwrap() const {
        if (!is_ok()) {
            throw UnwrapError<E>(std::get<ErrTag>(state_).error);
        }
        return std::get<OkTag>(state_).value;
    }

    T unwrap_or(T default_value) const {
        if (is_ok()) {
            return std::get<OkTag>(state_).value;
        }
        return default_value;
    }

    const E& error() const {
        if (is_ok()) {
            throw std::logic_error("Result is Ok, no error value present");
        }
        return std::get<ErrTag>(state_).error;
    }

    template <typename Fn>
    auto map(Fn&& fn) const -> Result<std::invoke_result_t<Fn, const T&>, E> {
        using MappedT = std::invoke_result_t<Fn, const T&>;
        if (is_ok()) {
            return Result<MappedT, E>::ok(std::forward<Fn>(fn)(std::get<OkTag>(state_).value));
        }
        return Result<MappedT, E>::err(std::get<ErrTag>(state_).error);
    }

    static std::string doc() {
        return "Monadic Result<T, E> encapsulating either an Ok value or an Err value with is_ok(), map(fn), unwrap(), and unwrap_or(default).";
    }
};

static std::string safe_div_doc() {
    return "Divides a by b safely, returning Result<double, std::string>::err on division by zero or non-finite inputs.";
}

static Result<double, std::string> safe_div(double a, double b) {
    if (!std::isfinite(a) || !std::isfinite(b)) {
        return Result<double, std::string>::err("Non-finite floating-point argument");
    }
    if (b == 0.0) {
        return Result<double, std::string>::err("Division by zero");
    }
    return Result<double, std::string>::ok(a / b);
}

static std::string parse_int_doc() {
    return "Parses a strict base-10 integer string into Result<int, std::string>, returning err on invalid or overflowing input.";
}

static Result<int, std::string> parse_int(const std::string& s) {
    if (s.empty()) {
        return Result<int, std::string>::err("Empty string cannot be parsed as int");
    }
    std::size_t idx = 0;
    if (s[0] == '+' || s[0] == '-') {
        idx = 1;
    }
    if (idx >= s.size()) {
        return Result<int, std::string>::err("Missing digits in integer literal: '" + s + "'");
    }
    for (std::size_t i = idx; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9') {
            return Result<int, std::string>::err("Invalid character in integer literal: '" + s + "'");
        }
    }
    try {
        std::size_t parsed_len = 0;
        const int val = std::stoi(s, &parsed_len, 10);
        if (parsed_len != s.size()) {
            return Result<int, std::string>::err("Trailing characters in integer literal: '" + s + "'");
        }
        return Result<int, std::string>::ok(val);
    } catch (const std::exception&) {
        return Result<int, std::string>::err("Integer out of range: '" + s + "'");
    }
}

static void test_ok_map_and_unwrap_variants() {
    assert(!DomainError::doc().empty());
    assert(!(UnwrapError<std::string>::doc().empty()));
    assert(!(Result<int, std::string>::doc().empty()));
    assert(!safe_div_doc().empty());
    assert(!parse_int_doc().empty());

    const auto parsed = parse_int("21");
    assert(parsed.is_ok());
    assert(parsed.unwrap() == 21);

    const auto doubled = parsed.map([](int x) { return x * 2; });
    assert(doubled.is_ok());
    assert(doubled.unwrap() == 42);
    assert(doubled.unwrap_or(-1) == 42);

    const auto div_res = safe_div(10.0, 4.0);
    assert(div_res.is_ok());
    assert(std::fabs(div_res.unwrap() - 2.5) < 1e-9);
}

static void test_err_unwrap_throws_and_unwrap_or_falls_back() {
    const auto bad_div = safe_div(5.0, 0.0);
    assert(!bad_div.is_ok());
    assert(bad_div.is_err());
    assert(std::fabs(bad_div.unwrap_or(99.5) - 99.5) < 1e-9);

    bool threw_unwrap = false;
    std::string captured_err;
    try {
        (void)bad_div.unwrap();
    } catch (const UnwrapError<std::string>& ex) {
        threw_unwrap = true;
        captured_err = ex.error_value();
    }

    assert(threw_unwrap);
    assert(captured_err == "Division by zero");

    bool caught_via_base = false;
    try {
        (void)bad_div.unwrap();
    } catch (const DomainError&) {
        caught_via_base = true;
    }
    assert(caught_via_base);
}

static void test_parse_int_errors_and_map_short_circuits() {
    const auto bad_parse = parse_int("abc123");
    assert(!bad_parse.is_ok());
    assert(bad_parse.unwrap_or(0) == 0);

    bool mapped_called = false;
    const auto mapped_err = bad_parse.map([&mapped_called](int v) {
        mapped_called = true;
        return v + 1;
    });
    assert(!mapped_called);
    assert(!mapped_err.is_ok());
    assert(mapped_err.error().find("abc123") != std::string::npos);

    bool threw_on_bad_parse = false;
    try {
        (void)mapped_err.unwrap();
    } catch (const UnwrapError<std::string>& ex) {
        threw_on_bad_parse = true;
        assert(ex.error_value().find("abc123") != std::string::npos);
    }
    assert(threw_on_bad_parse);
}

int main() {
    test_ok_map_and_unwrap_variants();
    test_err_unwrap_throws_and_unwrap_or_falls_back();
    test_parse_int_errors_and_map_short_circuits();

    const auto r1 = parse_int("15").map([](int n) { return n * 3; });
    std::cout << "Parsed & mapped '15': " << r1.unwrap() << "\n";

    const auto r2 = parse_int("not_a_num");
    std::cout << "Failed parse_int unwrap_or(-1): " << r2.unwrap_or(-1) << "\n";

    const auto r3 = safe_div(12.0, 0.0);
    try {
        (void)r3.unwrap();
    } catch (const UnwrapError<std::string>& err) {
        std::cout << "Caught UnwrapError: " << err.what()
                  << " | error_value=" << err.error_value() << "\n";
    }

    return 0;
}