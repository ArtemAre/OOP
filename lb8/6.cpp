#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T>
class Stack {
private:
    std::unique_ptr<std::vector<T>> storage_;

    template <typename U, typename = void>
    struct has_append : std::false_type {};

    template <typename U>
    struct has_append<U, std::void_t<decltype(std::declval<U>().append(std::declval<const T&>()))>>
        : std::true_type {};

    template <typename U, typename = void>
    struct has_insert : std::false_type {};

    template <typename U>
    struct has_insert<U, std::void_t<decltype(std::declval<U>().insert(
        std::declval<typename U::const_iterator>(),
        std::declval<const T&>()
    ))>> : std::true_type {};

    template <typename U, typename = void>
    struct has_sort : std::false_type {};

    template <typename U>
    struct has_sort<U, std::void_t<decltype(std::declval<U>().sort())>>
        : std::true_type {};

public:
    Stack() : storage_(std::make_unique<std::vector<T>>()) {
        static_assert(!has_append<Stack<T>>::value, "Stack must not expose append");
        static_assert(!has_insert<Stack<T>>::value, "Stack must not expose insert");
        static_assert(!has_sort<Stack<T>>::value, "Stack must not expose sort");
    }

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

    void push(T&& value) {
        storage_->push_back(std::move(value));
    }

    T pop() {
        if (storage_->empty()) {
            throw std::underflow_error("Cannot pop from an empty Stack");
        }
        T top_value = std::move(storage_->back());
        storage_->pop_back();
        return top_value;
    }

    const T& peek() const {
        if (storage_->empty()) {
            throw std::out_of_range("Cannot peek into an empty Stack");
        }
        return storage_->back();
    }

    std::size_t size() const {
        return storage_->size();
    }

    bool empty() const {
        return storage_->empty();
    }

    static std::string doc() {
        return "Stack delegates to an owned internal vector via композиція (not inheritance), exposing only push, pop, peek, and size.";
    }
};

static void test_stack_composition_and_docstrings() {
    assert(Stack<int>::doc().find("композиція") != std::string::npos);
    static_assert(!std::is_base_of_v<std::vector<int>, Stack<int>>);

    Stack<int> s;
    assert(s.size() == 0);
    assert(s.empty());
}

static void test_push_peek_pop_lifo_order() {
    Stack<std::string> s;
    s.push("first");
    s.push("second");
    s.push("third");

    assert(s.size() == 3);
    assert(s.peek() == "third");
    assert(s.size() == 3);

    assert(s.pop() == "third");
    assert(s.pop() == "second");
    assert(s.peek() == "first");
    assert(s.size() == 1);

    assert(s.pop() == "first");
    assert(s.size() == 0);
    assert(s.empty());
}

static void test_empty_stack_errors_and_isolation() {
    Stack<int> s;

    bool pop_threw = false;
    try {
        (void)s.pop();
    } catch (const std::underflow_error&) {
        pop_threw = true;
    }
    assert(pop_threw);

    bool peek_threw = false;
    try {
        (void)s.peek();
    } catch (const std::out_of_range&) {
        peek_threw = true;
    }
    assert(peek_threw);

    s.push(10);
    s.push(20);
    Stack<int> copy = s;
    copy.push(30);
    assert(s.size() == 2);
    assert(s.peek() == 20);
    assert(copy.size() == 3);
    assert(copy.peek() == 30);
}

int main() {
    test_stack_composition_and_docstrings();
    test_push_peek_pop_lifo_order();
    test_empty_stack_errors_and_isolation();

    Stack<int> frames;
    frames.push(100);
    frames.push(200);
    frames.push(300);

    std::cout << "Stack size: " << frames.size() << ", top peek: " << frames.peek() << "\n";
    while (frames.size() > 0) {
        std::cout << "Popped: " << frames.pop() << "\n";
    }

    return 0;
}