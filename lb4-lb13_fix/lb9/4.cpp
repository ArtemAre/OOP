#include <cassert>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class RetryError : public std::runtime_error {
    std::vector<std::string> errs_;
public:
    explicit RetryError(std::vector<std::string> e)
        : std::runtime_error("Retries exhausted"), errs_(std::move(e)) {}
    const std::vector<std::string>& errors() const { return errs_; }
};
template <typename... Ts> struct ExList {};
template <typename... Ts>
bool match_ex(const std::exception_ptr& p, ExList<Ts...>, std::string& w) {
    auto one = [&]<typename E>() {
        try { std::rethrow_exception(p); }
        catch (const E& e) { w = e.what(); return true; }
        catch (...) {}
        return false;
    };
    return (one.template operator()<Ts>() || ...);
}
template <typename Fn, typename... Ts>
auto retry(Fn&& fn, std::size_t attempts, ExList<Ts...> ex)
    -> decltype(std::forward<Fn>(fn)()) {
    if (attempts == 0) throw std::invalid_argument("attempts > 0");
    std::vector<std::string> errs;
    for (std::size_t i = 0; i < attempts; ++i) {
        try { return std::forward<Fn>(fn)(); }
        catch (...) {
            std::string w;
            if (!match_ex(std::current_exception(), ex, w)) throw;
            errs.push_back(w);
        }
    }
    throw RetryError(std::move(errs));
}
static void test_unstable_ok() {
    int n = 0;
    auto fn = [&n]() -> int {
        if (++n < 3) throw std::runtime_error("fail_" + std::to_string(n));
        return 42;
    };
    assert(retry(fn, 4, ExList<std::runtime_error>{}) == 42 && n == 3);
}
static void test_exhausted() {
    int n = 0;
    auto fn = [&n]() -> int {
        throw std::runtime_error("e" + std::to_string(++n));
    };
    bool caught = false;
    try { (void)retry(fn, 2, ExList<std::runtime_error>{}); }
    catch (const RetryError& r) {
        caught = (r.errors().size() == 2 && r.errors()[0] == "e1");
    }
    assert(caught && n == 2);
}
static void test_other_ex() {
    bool caught = false;
    try {
        (void)retry([]() -> int { throw std::logic_error("bad"); },
                    3, ExList<std::runtime_error>{});
    } catch (const std::logic_error&) { caught = true; }
    assert(caught);
}
int main() {
    test_unstable_ok(); test_exhausted(); test_other_ex();
    int step = 0;
    auto unstable = [&step]() -> std::string {
        if (++step < 3)
            throw std::runtime_error("attempt " + std::to_string(step));
        return "ready";
    };
    std::cout << retry(unstable, 5, ExList<std::runtime_error>{}) << "\n";
    return 0;
}