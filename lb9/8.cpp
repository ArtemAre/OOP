#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

class DomainError : public std::logic_error {
public:
    explicit DomainError(const std::string& message)
        : std::logic_error(message) {}

    static std::string doc() {
        return "Common base exception class for domain and invariant contract errors.";
    }
};

class InvariantError : public DomainError {
private:
    std::string operation_;
    double lo_;
    double hi_;
    double candidate_lo_;
    double candidate_hi_;

    static std::string format_message(
        const std::string& operation,
        double lo,
        double hi,
        double candidate_lo,
        double candidate_hi
    ) {
        return "InvariantError in '" + operation + "' (current=[" + std::to_string(lo) +
               ", " + std::to_string(hi) + "], candidate=[" + std::to_string(candidate_lo) +
               ", " + std::to_string(candidate_hi) + "]): lo <= hi violated";
    }

public:
    InvariantError(
        std::string operation,
        double lo,
        double hi,
        double candidate_lo,
        double candidate_hi
    )
        : DomainError(format_message(operation, lo, hi, candidate_lo, candidate_hi)),
          operation_(std::move(operation)),
          lo_(lo),
          hi_(hi),
          candidate_lo_(candidate_lo),
          candidate_hi_(candidate_hi) {}

    const std::string& operation() const {
        return operation_;
    }

    double lo() const {
        return lo_;
    }

    double hi() const {
        return hi_;
    }

    double candidate_lo() const {
        return candidate_lo_;
    }

    double candidate_hi() const {
        return candidate_hi_;
    }

    static std::string doc() {
        return "Exception derived from DomainError storing failed operation name, current bounds, and candidate bounds when lo <= hi fails.";
    }
};

class Interval {
private:
    double lo_;
    double hi_;

    static bool is_valid_pair(double lo_val, double hi_val) {
        return std::isfinite(lo_val) && std::isfinite(hi_val) && (lo_val <= hi_val);
    }

    void check_and_apply(const std::string& operation, double new_lo, double new_hi) {
        if (!is_valid_pair(new_lo, new_hi)) {
            throw InvariantError(operation, lo_, hi_, new_lo, new_hi);
        }
        lo_ = new_lo;
        hi_ = new_hi;
    }

public:
    Interval(double lo, double hi) : lo_(lo), hi_(hi) {
        if (!is_valid_pair(lo_, hi_)) {
            throw InvariantError("construct", lo, hi, lo, hi);
        }
    }

    double lo() const {
        return lo_;
    }

    double hi() const {
        return hi_;
    }

    double length() const {
        return hi_ - lo_;
    }

    void shift(double d) {
        check_and_apply("shift", lo_ + d, hi_ + d);
    }

    void widen(double k) {
        check_and_apply("widen", lo_ - k, hi_ + k);
    }

    void set_lo(double x) {
        check_and_apply("set_lo", x, hi_);
    }

    static std::string doc() {
        return "Interval [lo, hi] enforcing invariant lo <= hi across construction, shift(d), widen(k), and set_lo(x) without mutating state on failure.";
    }
};

static std::string approx_eq_doc() {
    return "Compares two floating-point numbers within a small tolerance for test assertions.";
}

static bool approx_eq(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

static void test_valid_operations_and_docstrings() {
    assert(!DomainError::doc().empty());
    assert(!InvariantError::doc().empty());
    assert(!Interval::doc().empty());
    assert(!approx_eq_doc().empty());

    Interval iv(2.0, 6.0);
    assert(approx_eq(iv.lo(), 2.0));
    assert(approx_eq(iv.hi(), 6.0));
    assert(approx_eq(iv.length(), 4.0));

    iv.shift(3.5);
    assert(approx_eq(iv.lo(), 5.5));
    assert(approx_eq(iv.hi(), 9.5));

    iv.widen(1.5);
    assert(approx_eq(iv.lo(), 4.0));
    assert(approx_eq(iv.hi(), 11.0));

    iv.set_lo(7.0);
    assert(approx_eq(iv.lo(), 7.0));
    assert(approx_eq(iv.hi(), 11.0));
}

static void test_set_lo_and_widen_invariant_violations_keep_state() {
    Interval iv(3.0, 8.0);

    bool set_lo_threw = false;
    std::string op_name;
    double cur_lo = 0.0;
    double cur_hi = 0.0;
    double cand_lo = 0.0;
    double cand_hi = 0.0;

    try {
        iv.set_lo(10.0);
    } catch (const InvariantError& err) {
        set_lo_threw = true;
        op_name = err.operation();
        cur_lo = err.lo();
        cur_hi = err.hi();
        cand_lo = err.candidate_lo();
        cand_hi = err.candidate_hi();
    }

    assert(set_lo_threw);
    assert(op_name == "set_lo");
    assert(approx_eq(cur_lo, 3.0));
    assert(approx_eq(cur_hi, 8.0));
    assert(approx_eq(cand_lo, 10.0));
    assert(approx_eq(cand_hi, 8.0));
    assert(approx_eq(iv.lo(), 3.0));
    assert(approx_eq(iv.hi(), 8.0));

    bool widen_threw = false;
    try {
        iv.widen(-3.0);
    } catch (const InvariantError& err) {
        widen_threw = true;
        assert(err.operation() == "widen");
        assert(approx_eq(err.candidate_lo(), 6.0));
        assert(approx_eq(err.candidate_hi(), 5.0));
    }

    assert(widen_threw);
    assert(approx_eq(iv.lo(), 3.0));
    assert(approx_eq(iv.hi(), 8.0));
}

static void test_shift_violation_and_base_exception_catch() {
    Interval iv(1.0, 5.0);

    bool caught_via_base = false;
    try {
        iv.shift(std::numeric_limits<double>::infinity());
    } catch (const DomainError& base_err) {
        caught_via_base = true;
        const auto* inv_err = dynamic_cast<const InvariantError*>(&base_err);
        assert(inv_err != nullptr);
        assert(inv_err->operation() == "shift");
    }

    assert(caught_via_base);
    assert(approx_eq(iv.lo(), 1.0));
    assert(approx_eq(iv.hi(), 5.0));
}

int main() {
    test_valid_operations_and_docstrings();
    test_set_lo_and_widen_invariant_violations_keep_state();
    test_shift_violation_and_base_exception_catch();

    Interval seg(0.0, 10.0);
    seg.shift(2.0);
    seg.widen(1.0);
    std::cout << "After valid shift & widen: [" << seg.lo() << ", " << seg.hi() << "]\n";

    try {
        seg.set_lo(20.0);
    } catch (const InvariantError& err) {
        std::cout << "Caught InvariantError: " << err.what() << "\n";
        std::cout << "Object preserved: [" << seg.lo() << ", " << seg.hi() << "]\n";
    }

    try {
        seg.widen(-10.0);
    } catch (const InvariantError& err) {
        std::cout << "Caught InvariantError on negative widen: " << err.what() << "\n";
        std::cout << "Object preserved: [" << seg.lo() << ", " << seg.hi() << "]\n";
    }

    return 0;
}