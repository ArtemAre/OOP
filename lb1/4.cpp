#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

class Book {
public:
    Book(const std::string& title, const std::string& author, int pages)
        : title_(title), author_(author), pages_(pages), current_page_(0) {
        if (pages_ <= 0) {
            throw std::invalid_argument("Pages must be positive");
        }
    }

    void read(int n) {
        if (n <= 0) {
            return;
        }
        current_page_ = std::min(pages_, current_page_ + n);
    }

    double progress() const {
        return (static_cast<double>(current_page_) / static_cast<double>(pages_)) * 100.0;
    }

    bool is_finished() const {
        return current_page_ >= pages_;
    }

    const std::string& title() const {
        return title_;
    }

    const std::string& author() const {
        return author_;
    }

    int pages() const {
        return pages_;
    }

    int current_page() const {
        return current_page_;
    }

private:
    std::string title_;
    std::string author_;
    int pages_;
    int current_page_;
};

void demo() {
    Book b1("Clean Code", "Robert C. Martin", 400);
    Book b2("1984", "George Orwell", 300);
    Book b3("The C++ Programming Language", "Bjarne Stroustrup", 1000);

    b1.read(100);
    b2.read(350);
    b3.read(250);

    std::cout << b1.title() << " (" << b1.author() << "): "
              << b1.current_page() << "/" << b1.pages()
              << " progress=" << b1.progress() << "% finished=" << b1.is_finished() << "\n";

    std::cout << b2.title() << " (" << b2.author() << "): "
              << b2.current_page() << "/" << b2.pages()
              << " progress=" << b2.progress() << "% finished=" << b2.is_finished() << "\n";

    std::cout << b3.title() << " (" << b3.author() << "): "
              << b3.current_page() << "/" << b3.pages()
              << " progress=" << b3.progress() << "% finished=" << b3.is_finished() << "\n";
}

void run_tests() {
    Book a("Book A", "Author A", 200);
    assert(a.current_page() == 0);
    assert(std::fabs(a.progress() - 0.0) < 1e-9);
    assert(!a.is_finished());

    a.read(50);
    assert(a.current_page() == 50);
    assert(std::fabs(a.progress() - 25.0) < 1e-9);
    assert(!a.is_finished());

    a.read(500);
    assert(a.current_page() == 200);
    assert(std::fabs(a.progress() - 100.0) < 1e-9);
    assert(a.is_finished());

    Book first("First", "Author", 100);
    Book second("Second", "Author", 100);
    first.read(60);
    assert(first.current_page() == 60);
    assert(second.current_page() == 0);
    assert(!second.is_finished());

    bool threw = false;
    try {
        Book invalid("Bad", "Author", 0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    demo();
    run_tests();
    return 0;
}