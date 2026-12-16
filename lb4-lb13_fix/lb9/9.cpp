#include <cassert>
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
class BaseError : public std::runtime_error {
public:
    explicit BaseError(const std::string& m) : std::runtime_error(m) {}
    static std::string doc() { return "Base Result error."; }
};
class UnwrapError : public BaseError {
    std::string detail_;
public:
    explicit UnwrapError(std::string d)
        : BaseError("Unwrap err: " + d), detail_(std::move(d)) {}
    const std::string& detail() const { return detail_; }
    static std::string doc() { return "Err unwrap exception."; }
};
template <typename T, typename E> class Result {
    bool ok_;
    union { T val_; E err_; };
    explicit Result(bool ok) : ok_(ok) {}
public:
    static Result ok(T v) {
        Result r(true); new (&r.val_) T(std::move(v)); return r;
    }
    static Result err(E e) {
        Result r(false); new (&r.err_) E(std::move(e)); return r;
    }
    Result(const Result& o) : ok_(o.ok_) {
        if (ok_) new (&val_) T(o.val_); else new (&err_) E(o.err_);
    }
    Result& operator=(const Result& o) {
        if (this == &o) return *this;
        this->~Result(); ok_ = o.ok_;
        if (ok_) new (&val_) T(o.val_); else new (&err_) E(o.err_);
        return *this;
    }
    ~Result() { if (ok_) val_.~T(); else err_.~E(); }
    bool is_ok() const { return ok_; }
    template <typename Fn> auto map(Fn&& fn) const {
        using U = std::decay_t<decltype(fn(val_))>;
        if (ok_) return Result<U, E>::ok(fn(val_));
        return Result<U, E>::err(err_);
    }
    T unwrap() const {
        if (!ok_) throw UnwrapError(err_);
        return val_;
    }
    T unwrap_or(T def) const { return ok_ ? val_ : std::move(def); }
    static std::string doc() { return "Result<T, E> monad."; }
};
static Result<int, std::string> safe_div(int a, int b) {
    if (b == 0) return Result<int, std::string>::err("zero div");
    return Result<int, std::string>::ok(a / b);
}
static Result<int, std::string> parse_int(std::string_view s) {
    int out = 0; const auto* end = s.data() + s.size();
    auto [ptr, ec] = std::from_chars(s.data(), end, out);
    if (ec != std::errc{} || ptr != end)
        return Result<int, std::string>::err("bad int: " + std::string(s));
    return Result<int, std::string>::ok(out);
}
static std::string helpers_doc() { return "safe_div & parse_int."; }
static void test_div_and_docs() {
    using R = Result<int, std::string>;
    assert(!BaseError::doc().empty() && !UnwrapError::doc().empty());
    assert(!R::doc().empty() && !helpers_doc().empty());
    auto r1 = safe_div(20, 4).map([](int x) { return x * 2; });
    assert(r1.is_ok() && r1.unwrap() == 10);
    auto r2 = safe_div(10, 0);
    assert(!r2.is_ok() && r2.unwrap_or(-1) == -1);
}
static void test_parse_and_map() {
    auto p1 = parse_int("15").map([](int x) { return x + 5; });
    assert(p1.is_ok() && p1.unwrap() == 20);
    auto p2 = parse_int("abc").map([](int x) { return x + 5; });
    assert(!p2.is_ok() && p2.unwrap_or(0) == 0);
}
static void test_unwrap_throws() {
    bool threw = false;
    auto bad = safe_div(5, 0);
    try { (void)bad.unwrap(); }
    catch (const UnwrapError& e) { threw = (e.detail() == "zero div"); }
    assert(threw);
}
int main() {
    test_div_and_docs(); test_parse_and_map(); test_unwrap_throws();
    auto v = parse_int("42").map([](int x) { return x / 2; });
    std::cout << "val=" << v.unwrap()
              << ", def=" << safe_div(1, 0).unwrap_or(99) << "\n";
    return 0;
}