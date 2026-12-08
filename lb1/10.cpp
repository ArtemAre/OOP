#include <algorithm>
#include <cassert>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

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

class Library {
public:
    Library() = default;

    void add(const Book& book) {
        books_.push_back(book);
    }

    std::vector<Book> find(const std::string& author) const {
        std::vector<Book> result;
        for (const auto& book : books_) {
            if (book.author() == author) {
                result.push_back(book);
            }
        }
        return result;
    }

    int total_pages() const {
        int sum = 0;
        for (const auto& book : books_) {
            sum += book.pages();
        }
        return sum;
    }

    std::optional<Book> longest() const {
        if (books_.empty()) {
            return std::nullopt;
        }
        auto best_it = books_.begin();
        for (auto it = std::next(books_.begin()); it != books_.end(); ++it) {
            if (it->pages() > best_it->pages()) {
                best_it = it;
            }
        }
        return *best_it;
    }

    std::size_t size() const {
        return books_.size();
    }

private:
    std::vector<Book> books_;
};

void demo() {
    Library lib1;
    Library lib2;
    Library lib3;

    lib1.add(Book("Clean Code", "Robert C. Martin", 464));
    lib1.add(Book("Clean Architecture", "Robert C. Martin", 432));
    lib1.add(Book("1984", "George Orwell", 328));

    lib2.add(Book("Animal Farm", "George Orwell", 112));

    lib3.add(Book("The C++ Programming Language", "Bjarne Stroustrup", 1368));
    lib3.add(Book("A Tour of C++", "Bjarne Stroustrup", 240));

    auto orwell_books = lib1.find("George Orwell");
    auto longest1 = lib1.longest();
    auto longest2 = lib2.longest();
    auto longest3 = lib3.longest();

    std::cout << "lib1: books=" << lib1.size()
              << " total_pages=" << lib1.total_pages()
              << " orwell_count=" << orwell_books.size()
              << " longest=" << (longest1.has_value() ? longest1->title() : "none") << "\n";

    std::cout << "lib2: books=" << lib2.size()
              << " total_pages=" << lib2.total_pages()
              << " longest=" << (longest2.has_value() ? longest2->title() : "none") << "\n";

    std::cout << "lib3: books=" << lib3.size()
              << " total_pages=" << lib3.total_pages()
              << " longest=" << (longest3.has_value() ? longest3->title() : "none") << "\n";
}

void run_tests() {
    Library empty_lib;
    assert(empty_lib.total_pages() == 0);
    assert(empty_lib.find("Author").empty());
    assert(!empty_lib.longest().has_value());

    Library lib;
    lib.add(Book("Book 1", "Author A", 150));
    lib.add(Book("Book 2", "Author B", 500));
    lib.add(Book("Book 3", "Author A", 250));

    assert(lib.total_pages() == 900);

    auto found_a = lib.find("Author A");
    assert(found_a.size() == 2);
    assert(found_a[0].title() == "Book 1");
    assert(found_a[1].title() == "Book 3");

    auto found_none = lib.find("Unknown");
    assert(found_none.empty());

    auto max_book = lib.longest();
    assert(max_book.has_value());
    assert(max_book->title() == "Book 2");
    assert(max_book->pages() == 500);

    Library first;
    Library second;
    first.add(Book("Only First", "Writer", 300));
    assert(first.total_pages() == 300);
    assert(second.total_pages() == 0);
    assert(second.size() == 0);
}

int main() {
    demo();
    run_tests();
    return 0;
}