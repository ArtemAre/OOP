#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class BaseError : public std::logic_error {
public:
    explicit BaseError(const std::string& m) : std::logic_error(m) {}
    static std::string doc() { return "Common contract base error."; }
};
class ContractError : public BaseError {
    std::string rule_, detail_;
public:
    ContractError(std::string rule, std::string detail)
        : BaseError(rule + ": " + detail),
          rule_(std::move(rule)), detail_(std::move(detail)) {}
    const std::string& rule() const { return rule_; }
    const std::string& detail() const { return detail_; }
    static std::string doc() { return "Contract breach with rule/detail."; }
};
template <typename Pred, typename Fn>
auto requires_fn(Pred pred, std::string msg, Fn&& fn) {
    if (!pred()) throw ContractError("requires", std::move(msg));
    return std::forward<Fn>(fn)();
}
template <typename Pred, typename Val>
Val ensures_val(Pred pred, std::string msg, Val&& val) {
    if (!pred(val)) throw ContractError("ensures", std::move(msg));
    return std::forward<Val>(val);
}
static std::string contracts_doc() {
    return "Pre/postcondition helpers for contracts.";
}
static int isqrt_step(int n) {
    int r = 0;
    while ((r + 1) * (r + 1) <= n) ++r;
    return r;
}
static int isqrt_c(int n) {
    requires_fn([&]() { return n >= 0; }, "n >= 0", []() {});
    int r = isqrt_step(n);
    return ensures_val([&](int x) {
        return x * x <= n && n < (x + 1) * (x + 1);
    }, "root bound", std::move(r));
}
class IntStack {
    std::vector<int> s_;
public:
    void push(int v) { s_.push_back(v); }
    bool empty() const { return s_.empty(); }
    int pop() {
        requires_fn([&]() { return !s_.empty(); }, "empty stack", []() {});
        int v = s_.back();
        s_.pop_back();
        return ensures_val([&](int) { return true; }, "popped", std::move(v));
    }
    static std::string doc() { return "Stack with contract-checked pop."; }
};
static void test_docs_and_isqrt() {
    assert(!BaseError::doc().empty() && !ContractError::doc().empty());
    assert(!contracts_doc().empty() && !IntStack::doc().empty());
    assert(isqrt_c(0) == 0 && isqrt_c(24) == 4 && isqrt_c(25) == 5);
}
static void test_isqrt_precondition_throws() {
    bool threw = false;
    try { (void)isqrt_c(-3); }
    catch (const ContractError& e) {
        threw = (e.rule() == "requires" && e.detail() == "n >= 0");
    }
    assert(threw);
}
static void test_stack_pop_and_empty_throws() {
    IntStack st; st.push(7); st.push(9);
    assert(st.pop() == 9 && st.pop() == 7);
    bool threw = false;
    try { (void)st.pop(); }
    catch (const BaseError& b) {
        auto* ce = dynamic_cast<const ContractError*>(&b);
        threw = (ce != nullptr && ce->detail() == "empty stack");
    }
    assert(threw);
}
int main() {
    test_docs_and_isqrt();
    test_isqrt_precondition_throws();
    test_stack_pop_and_empty_throws();
    IntStack demo; demo.push(49);
    std::cout << "isqrt(49)=" << isqrt_c(49)
              << ", pop=" << demo.pop() << "\n";
    return 0;
}