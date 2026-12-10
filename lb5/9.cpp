#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

class ReprMixin {
public:
    virtual ~ReprMixin() = default;

    virtual std::string repr() const = 0;

    static std::string doc() {
        return "Mixin providing an automatic repr() interface based on object attributes.";
    }
};

template <typename Derived>
class EqMixin {
public:
    virtual ~EqMixin() = default;

    bool operator==(const Derived& other) const {
        const auto& self = static_cast<const Derived&>(*this);
        return self.fields_tuple() == other.fields_tuple();
    }

    bool operator!=(const Derived& other) const {
        return !(*this == other);
    }

    static std::string doc() {
        return "Mixin template providing equality operators based on object attributes.";
    }
};

class Point : public ReprMixin, public EqMixin<Point> {
private:
    double x_;
    double y_;

public:
    Point(double x, double y) : x_(x), y_(y) {
        if (!std::isfinite(x_) || !std::isfinite(y_)) {
            throw std::invalid_argument("Point coordinates must be finite");
        }
    }

    double x() const {
        return x_;
    }

    double y() const {
        return y_;
    }

    auto fields_tuple() const {
        return std::tie(x_, y_);
    }

    std::string repr() const override {
        std::ostringstream oss;
        oss << "Point(x=" << x_ << ", y=" << y_ << ")";
        return oss.str();
    }

    static std::string doc() {
        return "2D point class using ReprMixin and EqMixin.";
    }
};

class Book : public ReprMixin, public EqMixin<Book> {
private:
    std::string title_;
    std::string author_;
    int year_;

public:
    Book(std::string title, std::string author, int year)
        : title_(std::move(title)), author_(std::move(author)), year_(year) {
        if (title_.empty() || author_.empty()) {
            throw std::invalid_argument("Book title and author cannot be empty");
        }
        if (year_ <= 0) {
            throw std::invalid_argument("Publication year must be positive");
        }
    }

    const std::string& title() const {
        return title_;
    }

    const std::string& author() const {
        return author_;
    }

    int year() const {
        return year_;
    }

    auto fields_tuple() const {
        return std::tie(title_, author_, year_);
    }

    std::string repr() const override {
        std::ostringstream oss;
        oss << "Book(title=\"" << title_ << "\", author=\"" << author_
            << "\", year=" << year_ << ")";
        return oss.str();
    }

    static std::string doc() {
        return "Book class using ReprMixin and EqMixin.";
    }
};

static void test_repr_and_equality() {
    const Point p1(1.5, -2.0);
    const Point p2(1.5, -2.0);
    const Point p3(3.0, 4.0);

    assert(p1 == p2);
    assert(p1 != p3);
    assert(p1.repr() == "Point(x=1.5, y=-2)");

    const Book b1("1984", "George Orwell", 1949);
    const Book b2("1984", "George Orwell", 1949);
    const Book b3("Animal Farm", "George Orwell", 1945);

    assert(b1 == b2);
    assert(b1 != b3);
    assert(b1.repr() == "Book(title=\"1984\", author=\"George Orwell\", year=1949)");
}

static void test_dynamic_cast_mixins() {
    std::unique_ptr<ReprMixin> r_point = std::make_unique<Point>(0.0, 0.0);
    std::unique_ptr<ReprMixin> r_book = std::make_unique<Book>("Dune", "Frank Herbert", 1965);

    assert(dynamic_cast<Point*>(r_point.get()) != nullptr);
    assert(dynamic_cast<Book*>(r_point.get()) == nullptr);
    assert(dynamic_cast<Book*>(r_book.get()) != nullptr);
    assert(dynamic_cast<Point*>(r_book.get()) == nullptr);

    assert(dynamic_cast<EqMixin<Point>*>(r_point.get()) != nullptr);
    assert(dynamic_cast<EqMixin<Book>*>(r_book.get()) != nullptr);
}

static void test_validation_and_docs() {
    bool bad_point_threw = false;
    try {
        Point bad(std::numeric_limits<double>::quiet_NaN(), 1.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_point_threw = true;
    }
    assert(bad_point_threw);

    bool bad_book_threw = false;
    try {
        Book bad("", "Author", 2020);
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_book_threw = true;
    }
    assert(bad_book_threw);

    assert(!ReprMixin::doc().empty());
    assert(!EqMixin<Point>::doc().empty());
    assert(!Point::doc().empty());
    assert(!Book::doc().empty());
}

int main() {
    test_repr_and_equality();
    test_dynamic_cast_mixins();
    test_validation_and_docs();
    return 0;
}