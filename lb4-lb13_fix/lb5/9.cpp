#include <cassert>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>

class ReprMixin {
public:
    virtual ~ReprMixin() = default;
    virtual std::string repr() const = 0;
    static std::string doc() { return "Mixin interface for repr()."; }
};

template <typename Derived>
class EqMixin {
public:
    virtual ~EqMixin() = default;
    bool operator==(const Derived& other) const {
        const auto& self = static_cast<const Derived&>(*this);
        return self.fields_tuple() == other.fields_tuple();
    }
    bool operator!=(const Derived& other) const { return !(*this == other); }
    static std::string doc() { return "Mixin template for equality."; }
};

class Point : public ReprMixin, public EqMixin<Point> {
    double x_, y_;

public:
    Point(double x, double y) : x_(x), y_(y) {
        if (!std::isfinite(x_) || !std::isfinite(y_)) {
            throw std::invalid_argument("Non-finite coordinates");
        }
    }
    double x() const { return x_; }
    double y() const { return y_; }
    auto fields_tuple() const { return std::tie(x_, y_); }
    std::string repr() const override {
        return "Point(x=" + std::to_string(x_) + ", y=" + std::to_string(y_) + ")";
    }
    static std::string doc() { return "2D point using mixins."; }
};

class Book : public ReprMixin, public EqMixin<Book> {
    std::string title_, author_;
    int year_;

public:
    Book(std::string title, std::string author, int year)
        : title_(std::move(title)), author_(std::move(author)), year_(year) {
        if (title_.empty() || author_.empty() || year_ <= 0) {
            throw std::invalid_argument("Invalid book fields");
        }
    }
    const std::string& title() const { return title_; }
    const std::string& author() const { return author_; }
    int year() const { return year_; }
    auto fields_tuple() const { return std::tie(title_, author_, year_); }
    std::string repr() const override {
        return "Book(title=\"" + title_ + "\", author=\"" + author_ +
               "\", year=" + std::to_string(year_) + ")";
    }
    static std::string doc() { return "Book class using mixins."; }
};

static void test_mixins_and_cast() {
    const Point p1(1.5, -2.0), p2(1.5, -2.0), p3(3.0, 4.0);
    assert(p1 == p2 && p1 != p3);
    assert(p1.repr() == "Point(x=1.500000, y=-2.000000)");
    const Book b1("1984", "George Orwell", 1949), b2(b1);
    const Book b3("Animal Farm", "George Orwell", 1945);
    assert(b1 == b2 && b1 != b3);
    assert(b1.repr() == "Book(title=\"1984\", author=\"George Orwell\", year=1949)");

    std::unique_ptr<ReprMixin> rp = std::make_unique<Point>(0.0, 0.0);
    std::unique_ptr<ReprMixin> rb = std::make_unique<Book>("Dune", "Frank Herbert", 1965);
    assert(dynamic_cast<Point*>(rp.get()) != nullptr && dynamic_cast<Book*>(rp.get()) == nullptr);
    assert(dynamic_cast<Book*>(rb.get()) != nullptr && dynamic_cast<Point*>(rb.get()) == nullptr);
    assert(dynamic_cast<EqMixin<Point>*>(rp.get()) != nullptr);
    assert(dynamic_cast<EqMixin<Book>*>(rb.get()) != nullptr);
}
static void test_mixin_errors_and_docs() {
    bool e1 = false, e2 = false;
    try { Point bad(std::numeric_limits<double>::quiet_NaN(), 1.0); (void)bad; }
    catch (const std::invalid_argument&) { e1 = true; }
    try { Book bad("", "Author", 2020); (void)bad; }
    catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2);
    assert(!ReprMixin::doc().empty() && !EqMixin<Point>::doc().empty());
    assert(!Point::doc().empty() && !Book::doc().empty());
}
int main() {
    test_mixins_and_cast();
    test_mixin_errors_and_docs();
    return 0;
}