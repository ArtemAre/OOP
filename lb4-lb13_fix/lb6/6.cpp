#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
using namespace std;

static string describe_doc() { return "Describe int, double, str, containers."; }
static string describe(int v) { return "int(" + to_string(v) + ")"; }
static string describe(double v) {
    ostringstream o; o << "float(" << v << ")"; return o.str();
}
static string describe(const string& v) { return "str('" + v + "')"; }
template <typename T>
static string describe(const vector<T>& vec) {
    return "list(len=" + to_string(vec.size()) + ")";}
template <typename K, typename V>
static string describe(const map<K, V>& mp) {
    return "dict(len=" + to_string(mp.size()) + ")";}
template <typename T>
static string describe_other(const T& v) {
    ostringstream o; o << "other(" << v << ")"; return o.str();}
struct CustomToken {
    int code;
    static string doc() { return "Custom fallback test struct."; }};
static ostream& operator<<(ostream& os, const CustomToken& t) {
    return os << "CustomToken(" << t.code << ")";}
using DescVar = variant<int, double, string, vector<int>, map<string, int>, CustomToken>;
static string describe_variant(const DescVar& item) {
    return visit([](const auto& v) -> string {
        if constexpr (is_same_v<decay_t<decltype(v)>, CustomToken>)
            return describe_other(v);
        else return describe(v);}, item);}
class Calculator {
public:
    static string doc() { return "Calculator with overloaded add()."; }
    int add() const { return 0; }
    template <typename F, typename... R>
    auto add(F first, R... rest) const
        -> enable_if_t<is_arithmetic_v<F> && !is_same_v<decay_t<F>, bool>,
                       common_type_t<F, R...>> {
        static_assert((is_arithmetic_v<R> && ...), "Mix of numeric and non-numeric");
        static_assert((!is_same_v<decay_t<R>, bool> && ...), "Bool disallowed");
        using Res = common_type_t<F, R...>;
        Res sum = static_cast<Res>(first);
        ((sum += static_cast<Res>(rest)), ...);
        return sum;}
    template <typename... A>
    string add(const string& first, const A&... rest) const {
        static_assert((is_convertible_v<A, string_view> && ...), "Non-string arg");
        string out = first; ((out += string_view(rest)), ...); return out;    }
    template <typename... A>
    string add(const char* first, const A&... rest) const {
        if (!first) throw invalid_argument("Null C-string in add()");
        static_assert((is_convertible_v<A, string_view> && ...), "Non-string arg");
        string out(first); ((out += string_view(rest)), ...); return out;
}};
static void test_desc_and_calc() {
    assert(describe(42) == "int(42)" && describe(3.5) == "float(3.5)");
    assert(describe(string("hello")) == "str('hello')");
    assert(describe(vector<int>{1, 2, 3}) == "list(len=3)");
    assert(describe(map<string, int>{{"a", 1}, {"b", 2}}) == "dict(len=2)");
    assert(describe_other(CustomToken{7}) == "other(CustomToken(7))");
    const vector<DescVar> items{
        10, 2.5, string("abc"), vector<int>{4, 5},
        map<string, int>{{"x", 9}}, CustomToken{3}
    };
    assert(describe_variant(items[0]) == "int(10)");
    assert(describe_variant(items[3]) == "list(len=2)");
    assert(describe_variant(items[5]) == "other(CustomToken(3))");
    const Calculator calc;
    assert(calc.add() == 0 && calc.add(2, 3, 5) == 10);
    assert(abs(calc.add(1.5, 2.5) - 4.0) < 1e-9);
    assert(calc.add(string("c"), string("++"), string("20")) == "c++20");
    assert(calc.add("hi ", "there") == "hi there");}
static void test_calc_err_and_docs() {
    const Calculator calc; bool err = false;
    try { (void)calc.add(static_cast<const char*>(nullptr), "ok"); }
    catch (const invalid_argument&) { err = true; }
    assert(err && !describe_doc().empty());
    assert(!Calculator::doc().empty() && !CustomToken::doc().empty());}
int main() {
    test_desc_and_calc(); test_calc_err_and_docs();
    const Calculator calc;
    const vector<DescVar> demo{
        100, 1.25, string("systems"), vector<int>{10, 20, 30, 40},
        map<string, int>{{"k1", 1}, {"k2", 2}}, CustomToken{99}};
    for (const auto& e : demo) cout << describe_variant(e) << "\n";
    cout << "sum=" << calc.add(10, 20, 30) << "\n";
    cout << "concat=" << calc.add(string("Hello, "), string("C++"), string("!")) << "\n";
    return 0;}