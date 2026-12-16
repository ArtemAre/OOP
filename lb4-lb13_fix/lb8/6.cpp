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
    std::unique_ptr<std::vector<T>> d_;
    template <typename U, typename = void>
    struct no_app : std::true_type {};
    template <typename U>
    struct no_app<U, std::void_t<decltype(std::declval<U>().append(
        std::declval<const T&>()))>> : std::false_type {};
    template <typename U, typename = void>
    struct no_ins : std::true_type {};
    template <typename U>
    struct no_ins<U, std::void_t<decltype(std::declval<U>().insert(
        std::declval<typename U::const_iterator>(),
        std::declval<const T&>()))>> : std::false_type {};
    template <typename U, typename = void>
    struct no_srt : std::true_type {};
    template <typename U>
    struct no_srt<U, std::void_t<decltype(std::declval<U>().sort())>>
        : std::false_type {};
public:
    Stack() : d_(std::make_unique<std::vector<T>>()) {
        static_assert(no_app<Stack<T>>::value && no_ins<Stack<T>>::value);
        static_assert(no_srt<Stack<T>>::value);
    }
    Stack(const Stack& o) : d_(std::make_unique<std::vector<T>>(*o.d_)) {}
    Stack& operator=(const Stack& o) {
        if (this != &o) *d_ = *o.d_;
        return *this;
    }
    Stack(Stack&&) noexcept = default;
    Stack& operator=(Stack&&) noexcept = default;
    void push(const T& v) { d_->push_back(v); }
    void push(T&& v) { d_->push_back(std::move(v)); }
    T pop() {
        if (d_->empty()) throw std::underflow_error("Empty stack");
        T v = std::move(d_->back());
        d_->pop_back();
        return v;
    }
    const T& peek() const {
        if (d_->empty()) throw std::out_of_range("Empty stack");
        return d_->back();
    }
    std::size_t size() const { return d_->size(); }
    bool empty() const { return d_->empty(); }
    static std::string doc() { return "Stack via композиція."; }
};
static void test_comp() {
    assert(Stack<int>::doc().find("композиція") != std::string::npos);
    static_assert(!std::is_base_of_v<std::vector<int>, Stack<int>>);
    Stack<int> s;
    assert(s.size() == 0 && s.empty());
}
static void test_lifo() {
    Stack<std::string> s;
    s.push("a"); s.push("b"); s.push("c");
    assert(s.size() == 3 && s.peek() == "c");
    assert(s.pop() == "c" && s.pop() == "b" && s.peek() == "a");
    assert(s.pop() == "a" && s.empty());
}
static void test_err_copy() {
    Stack<int> s;
    bool e1 = false, e2 = false;
    try { (void)s.pop(); } catch (const std::underflow_error&) { e1 = true; }
    try { (void)s.peek(); } catch (const std::out_of_range&) { e2 = true; }
    assert(e1 && e2);
    s.push(10); s.push(20);
    Stack<int> c = s; c.push(30);
    assert(s.size() == 2 && c.size() == 3 && c.peek() == 30);
}
int main() {
    test_comp(); test_lifo(); test_err_copy();
    Stack<int> st;
    st.push(100); st.push(200); st.push(300);
    std::cout << st.size() << " " << st.peek() << "\n";
    while (!st.empty()) std::cout << st.pop() << " ";
    std::cout << "\n";
    return 0;
}