#include <cassert>
#include <cstddef>
#include <exception>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

class DomainError : public std::runtime_error {
public:
    explicit DomainError(const std::string& message)
        : std::runtime_error(message) {}

    static std::string doc() {
        return "Common base exception class for domain and retry execution errors.";
    }
};

class RetryError : public DomainError {
private:
    std::size_t attempts_;
    std::vector<std::string> error_messages_;
    std::vector<std::exception_ptr> errors_;

    static std::string format_message(std::size_t attempts, const std::vector<std::string>& msgs) {
        std::string out = "Operation failed after " + std::to_string(attempts) + " attempt(s): ";
        for (std::size_t i = 0; i < msgs.size(); ++i) {
            if (i > 0) {
                out += "; ";
            }
            out += "[" + std::to_string(i + 1) + "] " + msgs[i];
        }
        return out;
    }

public:
    RetryError(
        std::size_t attempts,
        std::vector<std::string> error_messages,
        std::vector<std::exception_ptr> errors
    )
        : DomainError(format_message(attempts, error_messages)),
          attempts_(attempts),
          error_messages_(std::move(error_messages)),
          errors_(std::move(errors)) {}

    std::size_t attempts() const {
        return attempts_;
    }

    const std::vector<std::string>& error_messages() const {
        return error_messages_;
    }

    const std::vector<std::exception_ptr>& errors() const {
        return errors_;
    }

    static std::string doc() {
        return "Exception derived from DomainError holding attempt count, error message list, and exception_ptr list for all failed attempts.";
    }
};

class TransientNetworkError : public std::runtime_error {
private:
    int code_;

public:
    TransientNetworkError(int code, const std::string& msg)
        : std::runtime_error(msg), code_(code) {}

    int code() const {
        return code_;
    }

    static std::string doc() {
        return "Simulated transient error used to test retryable failure handling.";
    }
};

class FatalConfigError : public std::logic_error {
public:
    explicit FatalConfigError(const std::string& msg)
        : std::logic_error(msg) {}

    static std::string doc() {
        return "Non-retryable error type used to verify unexpected exceptions propagate immediately.";
    }
};

template <typename... ExTypes>
struct ExceptionSet {
    static std::string doc() {
        return "Compile-time tuple of allowed retryable exception types.";
    }

    template <typename Callable>
    static bool matches_current(Callable&& on_match) {
        bool matched = false;
        const std::exception_ptr current = std::current_exception();
        if (!current) {
            return false;
        }
        auto try_one = [&]<typename Ex>() {
            if (matched) {
                return;
            }
            try {
                std::rethrow_exception(current);
            } catch (const Ex& e) {
                matched = true;
                on_match(e.what());
            } catch (...) {
            }
        };
        (try_one.template operator()<ExTypes>(), ...);
        return matched;
    }
};

static std::string retry_doc() {
    return "Calls fn up to attempts times until success, collecting matching exceptions and throwing RetryError with all errors once exhausted.";
}

template <typename Fn, typename... ExTypes>
static auto retry(Fn&& fn, std::size_t attempts, ExceptionSet<ExTypes...>)
    -> decltype(std::forward<Fn>(fn)()) {
    if (attempts == 0) {
        throw std::invalid_argument("attempts must be greater than zero");
    }

    std::vector<std::string> recorded_messages;
    std::vector<std::exception_ptr> recorded_errors;
    recorded_messages.reserve(attempts);
    recorded_errors.reserve(attempts);

    for (std::size_t attempt = 1; attempt <= attempts; ++attempt) {
        try {
            return std::forward<Fn>(fn)();
        } catch (...) {
            std::string msg;
            const bool matched = ExceptionSet<ExTypes...>::matches_current([&](const char* what_str) {
                msg = (what_str != nullptr) ? std::string(what_str) : std::string("unknown error");
            });
            if (!matched) {
                throw;
            }
            recorded_messages.push_back(msg);
            recorded_errors.push_back(std::current_exception());
        }
    }

    throw RetryError(attempts, std::move(recorded_messages), std::move(recorded_errors));
}

static void test_unstable_fn_succeeds_before_limit() {
    assert(!DomainError::doc().empty());
    assert(!RetryError::doc().empty());
    assert(!TransientNetworkError::doc().empty());
    assert(!FatalConfigError::doc().empty());
    assert(!retry_doc().empty());

    int calls = 0;
    auto unstable = [&calls]() -> std::string {
        ++calls;
        if (calls < 3) {
            throw TransientNetworkError(503, "temporary timeout #" + std::to_string(calls));
        }
        return "payload_ok";
    };

    const std::string result = retry(unstable, 5, ExceptionSet<TransientNetworkError>{});
    assert(result == "payload_ok");
    assert(calls == 3);
}

static void test_exhausted_attempts_throws_retry_error_with_all_errors() {
    int calls = 0;
    auto always_failing = [&calls]() -> int {
        ++calls;
        throw TransientNetworkError(502, "gateway failure on call " + std::to_string(calls));
    };

    bool threw_retry = false;
    std::size_t captured_attempts = 0;
    std::vector<std::string> captured_messages;

    try {
        (void)retry(always_failing, 3, ExceptionSet<TransientNetworkError>{});
    } catch (const RetryError& err) {
        threw_retry = true;
        captured_attempts = err.attempts();
        captured_messages = err.error_messages();
        assert(err.errors().size() == 3);
    }

    assert(threw_retry);
    assert(calls == 3);
    assert(captured_attempts == 3);
    assert(captured_messages.size() == 3);
    assert(captured_messages[0] == "gateway failure on call 1");
    assert(captured_messages[1] == "gateway failure on call 2");
    assert(captured_messages[2] == "gateway failure on call 3");

    bool caught_via_base = false;
    calls = 0;
    try {
        (void)retry(always_failing, 2, ExceptionSet<TransientNetworkError>{});
    } catch (const DomainError& base_err) {
        caught_via_base = true;
        const auto* re = dynamic_cast<const RetryError*>(&base_err);
        assert(re != nullptr);
        assert(re->error_messages().size() == 2);
    }
    assert(caught_via_base);
}

static void test_non_matching_exception_and_zero_attempts() {
    auto fatal_fn = []() -> int {
        throw FatalConfigError("bad credentials");
    };

    bool threw_fatal = false;
    bool threw_retry = false;
    try {
        (void)retry(fatal_fn, 3, ExceptionSet<TransientNetworkError>{});
    } catch (const FatalConfigError&) {
        threw_fatal = true;
    } catch (const RetryError&) {
        threw_retry = true;
    }
    assert(threw_fatal);
    assert(!threw_retry);

    bool zero_attempts_threw = false;
    try {
        (void)retry([]() { return 1; }, 0, ExceptionSet<TransientNetworkError>{});
    } catch (const std::invalid_argument&) {
        zero_attempts_threw = true;
    }
    assert(zero_attempts_threw);
}

int main() {
    test_unstable_fn_succeeds_before_limit();
    test_exhausted_attempts_throws_retry_error_with_all_errors();
    test_non_matching_exception_and_zero_attempts();

    int flaky_counter = 0;
    auto flaky_sensor = [&flaky_counter]() -> double {
        ++flaky_counter;
        if (flaky_counter <= 2) {
            throw TransientNetworkError(429, "rate limited on read #" + std::to_string(flaky_counter));
        }
        return 21.5;
    };

    const double reading = retry(flaky_sensor, 4, ExceptionSet<TransientNetworkError>{});
    std::cout << "Flaky sensor succeeded on attempt " << flaky_counter << " with value: " << reading << "\n";

    int doomed_counter = 0;
    auto doomed_op = [&doomed_counter]() -> int {
        ++doomed_counter;
        throw TransientNetworkError(500, "internal error #" + std::to_string(doomed_counter));
    };

    try {
        (void)retry(doomed_op, 3, ExceptionSet<TransientNetworkError>{});
    } catch (const RetryError& err) {
        std::cout << "RetryError caught after " << err.attempts() << " attempts:\n";
        for (std::size_t i = 0; i < err.error_messages().size(); ++i) {
            std::cout << "  - #" << (i + 1) << ": " << err.error_messages()[i] << "\n";
        }
    }

    return 0;
}