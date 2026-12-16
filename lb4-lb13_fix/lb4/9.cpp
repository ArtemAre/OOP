#include <cassert>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
class Money {
    long long cents_;
    std::string cur_;
    static std::string norm_cur(const std::string& raw) {
        if (raw.empty()) throw std::invalid_argument("Empty currency");
        std::string out;
        out.reserve(raw.size());
        for (unsigned char ch : raw) {
            if (std::isspace(ch)) {
                throw std::invalid_argument("Whitespace in currency");
            }
            out.push_back(static_cast<char>(std::toupper(ch)));
}return out;}
public:
    Money(long long cents = 0, const std::string& cur = "UAH")
        : cents_(cents), cur_(norm_cur(cur)) {}

    long long cents() const { return cents_; }
    const std::string& currency() const { return cur_; }
    explicit operator bool() const { return cents_ != 0; }

    std::string str() const {
        bool neg = cents_ < 0;
        long long ac = neg ? -cents_ : cents_;
        std::ostringstream oss;
        if (neg) oss << "-";
        oss << (ac / 100) << ".";
        if (ac % 100 < 10) oss << "0";
        oss << (ac % 100) << " " << cur_;
        return oss.str();}
    std::string repr() const {
        return "Money(" + std::to_string(cents_) + ", \"" + cur_ + "\")";}};
static void check_same_cur(const Money& a, const Money& b) {
    if (a.currency() != b.currency()) {
        throw std::invalid_argument("Currency mismatch");}}
static Money operator+(const Money& a, const Money& b) {
    check_same_cur(a, b);
    return Money(a.cents() + b.cents(), a.currency());}
static Money operator+(long long z, const Money& m) {
    if (z != 0) throw std::invalid_argument("Only 0 can be added");
    return Money(m.cents(), m.currency());}
static Money operator-(const Money& a, const Money& b) {
    check_same_cur(a, b);
    return Money(a.cents() - b.cents(), a.currency());}
static Money operator*(const Money& m, double f) {
    if (!std::isfinite(f)) throw std::invalid_argument("Non-finite factor");
    double prod = static_cast<double>(m.cents()) * f;
    return Money(static_cast<long long>(std::llround(prod)), m.currency());}
static Money operator*(double f, const Money& m) { return m * f; }
static bool operator==(const Money& a, const Money& b) {
    return a.currency() == b.currency() && a.cents() == b.cents();}
static bool operator!=(const Money& a, const Money& b) { return !(a == b); }
static bool operator<(const Money& a, const Money& b) {
    check_same_cur(a, b); return a.cents() < b.cents();}
static bool operator<=(const Money& a, const Money& b) {
    check_same_cur(a, b); return a.cents() <= b.cents();}
static bool operator>(const Money& a, const Money& b) {
    check_same_cur(a, b); return a.cents() > b.cents();}
static bool operator>=(const Money& a, const Money& b) {
    check_same_cur(a, b); return a.cents() >= b.cents();}
template <typename T>
Money sum(const std::vector<T>& items) {
    Money acc(0, "UAH");
    bool init = false;
    for (const auto& item : items) {
        acc = init ? (acc + item) : (0 + item);
        init = true;}
    return acc;}
static void test_ops_and_sum() {
    const Money a(1550, "uah"), b(450, "UAH");
    assert(a.str() == "15.50 UAH" && a.repr() == "Money(1550, \"UAH\")");
    assert(static_cast<bool>(a) && !static_cast<bool>(Money(0, "UAH")));
    assert((a + b) == Money(2000, "UAH") && (a - b) == Money(1100, "UAH"));
    assert(a == Money(1550, "UAH") && b == Money(450, "UAH"));
    assert((a * 2.0) == Money(3100, "UAH") && (0.5 * b) == Money(225, "UAH"));
    const std::vector<Money> v{
        Money(100, "USD"), Money(250, "USD"), Money(150, "USD")};
    assert(sum(v) == Money(500, "USD"));}
static void test_cmp_and_errors() {
    const Money s(100, "EUR"), l(500, "EUR"), eq(100, "eur");
    assert(s < l && s <= l && l > s && l >= s && s == eq && s != l);
    bool e1 = false, e2 = false, e3 = false;
    try { auto r = Money(100, "UAH") + Money(100, "USD"); (void)r; }
    catch (const std::invalid_argument&) { e1 = true; }
    try { Money bad(100, ""); } catch (const std::invalid_argument&) { e2 = true; }
    try { auto r = 1 + Money(100, "UAH"); (void)r; }
    catch (const std::invalid_argument&) { e3 = true; }
    assert(e1 && e2 && e3);}
int main() {
    test_ops_and_sum();
    test_cmp_and_errors();
    return 0;}