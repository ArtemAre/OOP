#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class DomainError : public std::logic_error {
public:
    explicit DomainError(const std::string& message)
        : std::logic_error(message) {}

    static std::string doc() {
        return "Common base exception class for contract and domain logic errors.";
    }
};

class ContractError : public DomainError {
private:
    std::string kind_;
    std::string detail_;

    static std::string format_message(const std::string& kind, const std::string& detail) {
        return "Contract violation (" + kind + "): " + detail;
    }

public:
    ContractError(std::string kind, std::string detail)
        : DomainError(format_message(kind, detail)),
          kind_(std::move(kind)),
          detail_(std::move(detail)) {}

    const std::string& kind() const {
        return kind_;
    }

    const std::string& detail() const {
        return detail_;
    }

    static std::string doc() {
        return "Exception derived from DomainError storing contract kind ('requires' or 'ensures') and failure detail.";
    }
};

template <typename Pred>
class RequiresDecorator {
private:
    Pred pred_;
    std::string message_;

public:
    RequiresDecorator(Pred pred, std::string message)
        : pred_(std::move(pred)), message_(std::move(message)) {
        if (message_.empty()) {
            throw std::invalid_argument("Contract message cannot be empty");
        }
    }

    template <typename Fn>
    auto wrap(Fn&& fn) const {
        return [pred = pred_, msg = message_, func = std::forward<Fn>(fn)](auto&&... args)
            -> decltype(func(std::forward<decltype(args)>(args)...)) {
            if (!pred(args...)) {
                throw ContractError("requires", msg);
            }
            return func(std::forward<decltype(args)>(args)...);
        };
    }

    static std::string doc() {
        return "Precondition decorator verifying predicate(args...) before executing wrapped callable; throws ContractError on failure.";
    }
};

template <typename Pred>
class EnsuresDecorator {
private:
    Pred pred_;
    std::string message_;

public:
    EnsuresDecorator(Pred pred, std::string message)
        : pred_(std::move(pred)), message_(std::move(message)) {
        if (message_.empty()) {
            throw std::invalid_argument("Contract message cannot be empty");
        }
    }

    template <typename Fn>
    auto wrap(Fn&& fn) const {
        return [pred = pred_, msg = message_, func = std::forward<Fn>(fn)](auto&&... args)
            -> decltype(func(std::forward<decltype(args)>(args)...)) {
            auto result = func(std::forward<decltype(args)>(args)...);
            if (!pred(result, args...)) {
                throw ContractError("ensures", msg);
            }
            return result;
        };
    }

    static std::string doc() {
        return "Postcondition decorator verifying predicate(result, args...) after executing wrapped callable; throws ContractError on failure.";
    }
};

static std::string require_that_doc() {
    return "Factory creating a precondition decorator require_that(pred, msg) that checks arguments prior to call.";
}

template <typename Pred>
static RequiresDecorator<std::decay_t<Pred>> require_that(Pred&& pred, std::string msg) {
    return RequiresDecorator<std::decay_t<Pred>>(std::forward<Pred>(pred), std::move(msg));
}

static std::string ensure_that_doc() {
    return "Factory creating a postcondition decorator ensure_that(pred, msg) that checks result and arguments after call.";
}

template <typename Pred>
static EnsuresDecorator<std::decay_t<Pred>> ensure_that(Pred&& pred, std::string msg) {
    return EnsuresDecorator<std::decay_t<Pred>>(std::forward<Pred>(pred), std::move(msg));
}

static std::string raw_isqrt_doc() {
    return "Computes integer square root via binary search for non-negative integers.";
}

static long long raw_isqrt(long long n) {
    if (n == 0) {
        return 0;
    }
    long long low = 1;
    long long high = n;
    long long ans = 0;
    while (low <= high) {
        const long long mid = low + (high - low) / 2;
        if (mid <= n / mid) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

static std::string isqrt_doc() {
    return "Contract-guarded integer square root enforcing n >= 0 and r*r <= n < (r+1)*(r+1) via require_that and ensure_that.";
}

static long long isqrt(long long n) {
    auto guarded = require_that([](long long x) { return x >= 0; }, "n must be >= 0")
                       .wrap(ensure_that(
                           [](long long r, long long x) {
                               return (r * r <= x) && (x < (r + 1) * (r + 1));
                           },
                           "postcondition r^2 <= n < (r+1)^2 violated"
                       )
                                 .wrap(raw_isqrt));
    return guarded(n);
}

template <typename T>
class Stack {
private:
    std::unique_ptr<std::vector<T>> storage_;

    T raw_pop() {
        T top_value = std::move(storage_->back());
        storage_->pop_back();
        return top_value;
    }

public:
    Stack() : storage_(std::make_unique<std::vector<T>>()) {}

    Stack(const Stack& other)
        : storage_(std::make_unique<std::vector<T>>(*other.storage_)) {}

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            *storage_ = *other.storage_;
        }
        return *this;
    }

    Stack(Stack&& other) noexcept = default;
    Stack& operator=(Stack&& other) noexcept = default;
    ~Stack() = default;

    void push(const T& value) {
        storage_->push_back(value);
    }

    T pop() {
        const std::size_t before_size = storage_->size();
        auto guarded_pop = require_that(
                               [this]() { return !storage_->empty(); },
                               "stack must not be empty on pop"
                           )
                               .wrap(ensure_that(
                                   [this, before_size](const T&) {
                                       return storage_->size() + 1 == before_size;
                                   },
                                   "stack size must decrease by 1 on pop"
                               )
                                         .wrap([this]() { return raw_pop(); }));
        return guarded_pop();
    }

    const T& peek() const {
        if (storage_->empty()) {
            throw std::out_of_range("Stack is empty");
        }
        return storage_->back();
    }

    std::size_t size() const {
        return storage_->size();
    }

    static std::string doc() {
        return "Stack delegating to an owned vector via композиція with contract-checked pop() requiring non-empty stack.";
    }
};

static void test_isqrt_contracts_and_docstrings() {
    assert(!DomainError::doc().empty());
    assert(!ContractError::doc().empty());
    assert(!RequiresDecorator<bool (*)(long long)>::doc().empty());
    assert(!EnsuresDecorator<bool (*)(long long, long long)>::doc().empty());
    assert(!require_that_doc().empty());
    assert(!ensure_that_doc().empty());
    assert(!raw_isqrt_doc().empty());
    assert(!isqrt_doc().empty());
    assert(Stack<int>::doc().find("композиція") != std::string::npos);

    assert(isqrt(0) == 0);
    assert(isqrt(1) == 1);
    assert(isqrt(15) == 3);
    assert(isqrt(16) == 4);
    assert(isqrt(99) == 9);

    bool threw_negative = false;
    std::string kind_caught;
    std::string detail_caught;

    try {
        (void)isqrt(-4);
    } catch (const ContractError& err) {
        threw_negative = true;
        kind_caught = err.kind();
        detail_caught = err.detail();
    }

    assert(threw_negative);
    assert(kind_caught == "requires");
    assert(detail_caught.find("n >= 0") != std::string::npos);
}

static void test_stack_pop_precondition_contract() {
    Stack<int> s;
    s.push(10);
    s.push(25);
    assert(s.pop() == 25);
    assert(s.pop() == 10);
    assert(s.size() == 0);

    bool threw_empty_pop = false;
    std::string kind_caught;

    try {
        (void)s.pop();
    } catch (const ContractError& err) {
        threw_empty_pop = true;
        kind_caught = err.kind();
    }

    assert(threw_empty_pop);
    assert(kind_caught == "requires");

    bool caught_via_base = false;
    try {
        (void)s.pop();
    } catch (const DomainError&) {
        caught_via_base = true;
    }
    assert(caught_via_base);
}

static void test_ensures_postcondition_contract_failure() {
    auto broken_isqrt = [](long long x) -> long long {
        return raw_isqrt(x) + 100;
    };

    auto checked = require_that([](long long x) { return x >= 0; }, "n must be >= 0")
                       .wrap(ensure_that(
                           [](long long r, long long x) {
                               return (r * r <= x) && (x < (r + 1) * (r + 1));
                           },
                           "r^2 <= n < (r+1)^2 failed"
                       )
                                 .wrap(broken_isqrt));

    bool threw_post = false;
    std::string kind_caught;
    try {
        (void)checked(16);
    } catch (const ContractError& err) {
        threw_post = true;
        kind_caught = err.kind();
    }

    assert(threw_post);
    assert(kind_caught == "ensures");
}

int main() {
    test_isqrt_contracts_and_docstrings();
    test_stack_pop_precondition_contract();
    test_ensures_postcondition_contract_failure();

    std::cout << "isqrt(49) = " << isqrt(49) << "\n";
    std::cout << "isqrt(50) = " << isqrt(50) << "\n";

    try {
        (void)isqrt(-1);
    } catch (const ContractError& err) {
        std::cout << "Caught ContractError on isqrt(-1): " << err.what() << "\n";
    }

    Stack<std::string> st;
    st.push("alpha");
    st.push("beta");
    std::cout << "Popped from stack: " << st.pop() << "\n";

    st.pop();
    try {
        (void)st.pop();
    } catch (const ContractError& err) {
        std::cout << "Caught ContractError on empty Stack.pop(): " << err.what() << "\n";
    }

    return 0;
}