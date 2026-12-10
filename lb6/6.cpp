#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <map>
#include <stdexcept>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>


static std::string describe_doc() {
    return "Situational polymorphic description function for int, double, string, vector, map, and fallback types.";
}


static std::string describe(int value) {
    return "int(" + std::to_string(value) + ")";
}


static std::string describe(double value) {
    std::ostringstream oss;
    oss << "float(" << value << ")";
    return oss.str();
}

static std::string describe(const std::string& value) {
    return "str('" + value + "')";
}


template <typename T>
static std::string describe(const std::vector<T>& vec) {
    return "list(len=" + std::to_string(vec.size()) + ")";
}


template <typename K, typename V>
static std::string describe(const std::map<K, V>& mp) {
    return "dict(len=" + std::to_string(mp.size()) + ")";
}

template <typename T>
static std::string describe_other(const T& value) {
    std::ostringstream oss;
    oss << "other(" << value << ")";
    return oss.str();
}

struct CustomToken {
    int code;

  
    static std::string doc() {
        return "Custom struct used to test fallback description.";
    }
};

static std::ostream& operator<<(std::ostream& os, const CustomToken& token) {
    return os << "CustomToken(" << token.code << ")";
}

using DescribeVariant = std::variant<
    int,
    double,
    std::string,
    std::vector<int>,
    std::map<std::string, int>,
    CustomToken
>;


static std::string describe_variant(const DescribeVariant& item) {
    return std::visit([](const auto& val) -> std::string {
        using T = std::decay_t<decltype(val)>;
        if constexpr (std::is_same_v<T, CustomToken>) {
            return describe_other(val);
        } else {
            return describe(val);
        }
    }, item);
}


class Calculator {
public:
    
    static std::string doc() {
        return "Calculator with overloaded add() for summing numbers and concatenating strings.";
    }

    
    int add() const {
        return 0;
    }

   
    template <typename First, typename... Rest>
    auto add(First first, Rest... rest) const
        -> std::enable_if_t<
            std::is_arithmetic_v<First> && !std::is_same_v<std::decay_t<First>, bool>,
            std::common_type_t<First, Rest...>
        > {
        static_assert(
            (std::is_arithmetic_v<Rest> && ...),
            "Cannot mix numeric and non-numeric arguments in Calculator::add()"
        );
        static_assert(
            (!std::is_same_v<std::decay_t<Rest>, bool> && ...),
            "Bool arguments are not allowed in numeric Calculator::add()"
        );
        using Result = std::common_type_t<First, Rest...>;
        Result sum = static_cast<Result>(first);
        ((sum += static_cast<Result>(rest)), ...);
        return sum;
    }

    
    template <typename... Args>
    std::string add(const std::string& first, const Args&... rest) const {
        static_assert(
            (std::is_convertible_v<Args, std::string_view> && ...),
            "Cannot mix string and non-string arguments in Calculator::add()"
        );
        std::string result = first;
        ((result += std::string_view(rest)), ...);
        return result;
    }

   
    template <typename... Args>
    std::string add(const char* first, const Args&... rest) const {
        if (first == nullptr) {
            throw std::invalid_argument("Null C-string passed to Calculator::add()");
        }
        static_assert(
            (std::is_convertible_v<Args, std::string_view> && ...),
            "Cannot mix string and non-string arguments in Calculator::add()"
        );
        std::string result(first);
        ((result += std::string_view(rest)), ...);
        return result;
    }
};

static void test_describe_overloads_and_variant() {
    assert(describe(42) == "int(42)");
    assert(describe(3.5) == "float(3.5)");
    assert(describe(std::string("hello")) == "str('hello')");
    assert(describe(std::vector<int>{1, 2, 3}) == "list(len=3)");
    assert(describe(std::map<std::string, int>{{"a", 1}, {"b", 2}}) == "dict(len=2)");
    assert(describe_other(CustomToken{7}) == "other(CustomToken(7))");

    const std::vector<DescribeVariant> items{
        10,
        2.5,
        std::string("abc"),
        std::vector<int>{4, 5},
        std::map<std::string, int>{{"x", 9}},
        CustomToken{3}
    };
    assert(describe_variant(items[0]) == "int(10)");
    assert(describe_variant(items[3]) == "list(len=2)");
    assert(describe_variant(items[5]) == "other(CustomToken(3))");
}

static void test_calculator_addition() {
    const Calculator calc;
    assert(calc.add() == 0);
    assert(calc.add(2, 3, 5) == 10);
    assert(std::abs(calc.add(1.5, 2.5) - 4.0) < 1e-9);
    assert(calc.add(std::string("c"), std::string("++"), std::string("20")) == "c++20");
    assert(calc.add("hi ", "there") == "hi there");
}

static void test_calculator_errors_and_docstrings() {
    const Calculator calc;
    bool null_threw = false;
    try {
        (void)calc.add(static_cast<const char*>(nullptr), "ok");
    } catch (const std::invalid_argument&) {
        null_threw = true;
    }
    assert(null_threw);

    assert(!describe_doc().empty());
    assert(!Calculator::doc().empty());
    assert(!CustomToken::doc().empty());
}

int main() {
    test_describe_overloads_and_variant();
    test_calculator_addition();
    test_calculator_errors_and_docstrings();

    const Calculator calc;
    const std::vector<DescribeVariant> demo{
        100,
        1.25,
        std::string("systems"),
        std::vector<int>{10, 20, 30, 40},
        std::map<std::string, int>{{"k1", 1}, {"k2", 2}},
        CustomToken{99}
    };

    for (const auto& entry : demo) {
        std::cout << describe_variant(entry) << "\n";
    }

    std::cout << "sum=" << calc.add(10, 20, 30) << "\n";
    std::cout << "concat=" << calc.add(std::string("Hello, "), std::string("C++"), std::string("!")) << "\n";

    return 0;
}