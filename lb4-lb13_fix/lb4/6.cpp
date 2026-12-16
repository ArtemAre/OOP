#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Polynomial {
    std::vector<double> c_;
    struct TermCtx { std::ostringstream o; bool first = true; };

    void trim() {
        while (c_.size() > 1 && c_.back() == 0.0) c_.pop_back();
        if (c_.empty()) c_.push_back(0.0);
    }

    void add_term(TermCtx& ctx, std::size_t i) const {
        double v = c_[i];
        if (v == 0.0) return;
        double av = (v < 0.0) ? -v : v;
        if (ctx.first) { if (v < 0.0) ctx.o << "-"; }
        else ctx.o << (v < 0.0 ? " - " : " + ");
        if (i == 0 || av != 1.0) ctx.o << av;
        if (i == 1) ctx.o << "x";
        else if (i > 1) ctx.o << "x^" << i;
        ctx.first = false;}
public:
    static void check(double v) {
        if (!std::isfinite(v)) throw std::invalid_argument("Non-finite");
    }
    Polynomial() : c_{0.0} {}
    Polynomial(std::initializer_list<double> init) : c_(init) {
        for (double v : c_) check(v);
        trim();
    }
    explicit Polynomial(const std::vector<double>& coeffs) : c_(coeffs) {
        for (double v : c_) check(v);
        trim();
    }
    const std::vector<double>& coefficients() const { return c_; }
    std::size_t degree() const { return c_.size() - 1; }
    double operator()(double x) const {
        check(x);
        double res = 0.0;
        for (std::size_t i = c_.size(); i > 0; --i) res = res * x + c_[i - 1];
        return res;}
    std::string str() const {
        TermCtx ctx;
        for (std::size_t i = 0; i < c_.size(); ++i) add_term(ctx, i);
        return ctx.first ? "0" : ctx.o.str();}
    std::string repr() const {
        std::ostringstream o;
        o << "Polynomial([";
        for (std::size_t i = 0; i < c_.size(); ++i) {
            if (i > 0) o << ", ";o << c_[i]; }
        return o.str() + "])";}};
static Polynomial operator+(const Polynomial& a, const Polynomial& b) {
    const auto& ca = a.coefficients();
    const auto& cb = b.coefficients();
    std::vector<double> r(std::max(ca.size(), cb.size()), 0.0);
    for (std::size_t i = 0; i < r.size(); ++i)
        r[i] = (i < ca.size() ? ca[i] : 0.0) + (i < cb.size() ? cb[i] : 0.0);
    return Polynomial(r);}
static Polynomial operator*(const Polynomial& a, const Polynomial& b) {
    const auto& ca = a.coefficients();
    const auto& cb = b.coefficients();
    std::vector<double> r(ca.size() + cb.size() - 1, 0.0);
    for (std::size_t i = 0; i < ca.size(); ++i)
        for (std::size_t j = 0; j < cb.size(); ++j) r[i + j] += ca[i] * cb[j];
    return Polynomial(r);}
static bool operator==(const Polynomial& a, const Polynomial& b) {
    return a.coefficients() == b.coefficients();}
static bool operator!=(const Polynomial& a, const Polynomial& b) {
    return !(a == b);}
static void test_ops() {
    const Polynomial p1{1.0, 0.0, 2.0}, p2{3.0, 4.0};
    assert(p1.str() == "1 + 2x^2" && p1.degree() == 2);
    assert(p1.repr() == "Polynomial([1, 0, 2])");
    const Polynomial sum = p1 + p2, prod = p1 * p2;
    assert(sum == Polynomial({4.0, 4.0, 2.0}) && sum.str() == "4 + 4x + 2x^2");
    assert(p1 == Polynomial({1.0, 0.0, 2.0}) && p2 == Polynomial({3.0, 4.0}));
    assert(prod == Polynomial({3.0, 4.0, 6.0, 8.0}) && prod.degree() == 3);
    assert(prod.str() == "3 + 4x + 6x^2 + 8x^3");
}
static void test_eval_and_err() {
    const Polynomial p{2.0, -3.0, 1.0}, z{0.0, 0.0};
    assert(std::abs(p(0.0) - 2.0) < 1e-9 && std::abs(p(3.0) - 2.0) < 1e-9);
    assert(std::abs(p(2.0)) < 1e-9 && z.degree() == 0 && z.str() == "0");
    assert(std::abs(z(10.0)) < 1e-9);
    bool threw = false;
    try { Polynomial bad{1.0, std::numeric_limits<double>::quiet_NaN()}; }
    catch (const std::invalid_argument&) { threw = true; }    assert(threw);
}int main() {test_ops();
    test_eval_and_err();
    return 0;}