#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Book {
private:
    std::string title_;
    std::string author_;

public:
    Book(std::string title, std::string author)
        : title_(std::move(title)), author_(std::move(author)) {
        if (title_.empty() || author_.empty()) {
            throw std::invalid_argument("Book title and author cannot be empty");
        }
    }

    const std::string& title() const {
        return title_;
    }

    const std::string& author() const {
        return author_;
    }

    static std::string doc() {
        return "Independent Book entity referenced via агрегація by Library and Reader.";
    }
};

class Library;

class Reader {
private:
    std::string name_;
    std::vector<std::shared_ptr<Book>> borrowed_;

    friend class Library;

    void take_book(const std::shared_ptr<Book>& book) {
        borrowed_.push_back(book);
    }

    std::shared_ptr<Book> release_book(const std::string& title) {
        for (auto it = borrowed_.begin(); it != borrowed_.end(); ++it) {
            if ((*it)->title() == title) {
                std::shared_ptr<Book> book = *it;
                borrowed_.erase(it);
                return book;
            }
        }
        throw std::out_of_range("Reader does not have borrowed book: " + title);
    }

public:
    explicit Reader(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("Reader name cannot be empty");
        }
    }

    const std::string& name() const {
        return name_;
    }

    std::size_t borrowed_count() const {
        return borrowed_.size();
    }

    bool has_book(const std::string& title) const {
        return std::any_of(borrowed_.begin(), borrowed_.end(), [&title](const std::shared_ptr<Book>& b) {
            return b->title() == title;
        });
    }

    std::vector<std::string> borrowed_titles() const {
        std::vector<std::string> titles;
        titles.reserve(borrowed_.size());
        for (const auto& b : borrowed_) {
            titles.push_back(b->title());
        }
        return titles;
    }

    void borrow(Library& library, const std::string& title);

    void give_back(Library& library, const std::string& title);

    static std::string doc() {
        return "Reader holds aggregated Book references via агрегація, borrowing from and returning to Library.";
    }
};

class Library {
private:
    std::string name_;
    std::vector<std::shared_ptr<Book>> available_;

public:
    explicit Library(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("Library name cannot be empty");
        }
    }

    const std::string& name() const {
        return name_;
    }

    std::size_t available_count() const {
        return available_.size();
    }

    void add_book(const std::shared_ptr<Book>& book) {
        if (!book) {
            throw std::invalid_argument("Cannot add null Book to Library");
        }
        const bool exists = std::any_of(available_.begin(), available_.end(), [&book](const std::shared_ptr<Book>& b) {
            return b.get() == book.get();
        });
        if (exists) {
            throw std::invalid_argument("Book is already in the library");
        }
        available_.push_back(book);
    }

    bool has_book(const std::string& title) const {
        return std::any_of(available_.begin(), available_.end(), [&title](const std::shared_ptr<Book>& b) {
            return b->title() == title;
        });
    }

    void transfer_to_reader(Reader& reader, const std::string& title) {
        for (auto it = available_.begin(); it != available_.end(); ++it) {
            if ((*it)->title() == title) {
                std::shared_ptr<Book> book = *it;
                available_.erase(it);
                reader.take_book(book);
                return;
            }
        }
        throw std::out_of_range("Book not available in library: " + title);
    }

    void accept_from_reader(Reader& reader, const std::string& title) {
        std::shared_ptr<Book> book = reader.release_book(title);
        available_.push_back(book);
    }

    static std::string doc() {
        return "Library aggregates external Book objects via агрегація without owning their lifetime.";
    }
};

inline void Reader::borrow(Library& library, const std::string& title) {
    library.transfer_to_reader(*this, title);
}

inline void Reader::give_back(Library& library, const std::string& title) {
    library.accept_from_reader(*this, title);
}

static void test_aggregation_and_docstrings() {
    assert(Book::doc().find("агрегація") != std::string::npos);
    assert(Library::doc().find("агрегація") != std::string::npos);
    assert(Reader::doc().find("агрегація") != std::string::npos);

    auto b1 = std::make_shared<Book>("The C++ Programming Language", "Bjarne Stroustrup");
    auto b2 = std::make_shared<Book>("Modern Operating Systems", "Andrew Tanenbaum");

    Library lib("City Tech Library");
    lib.add_book(b1);
    lib.add_book(b2);
    assert(lib.available_count() == 2);
    assert(lib.has_book("Modern Operating Systems"));
}

static void test_borrow_and_give_back() {
    auto b1 = std::make_shared<Book>("Evolution of Man", "Alexander Markov");
    Library lib("Science Hall");
    lib.add_book(b1);

    Reader reader("Olena");
    reader.borrow(lib, "Evolution of Man");
    assert(lib.available_count() == 0);
    assert(!lib.has_book("Evolution of Man"));
    assert(reader.borrowed_count() == 1);
    assert(reader.has_book("Evolution of Man"));

    reader.give_back(lib, "Evolution of Man");
    assert(lib.available_count() == 1);
    assert(lib.has_book("Evolution of Man"));
    assert(reader.borrowed_count() == 0);
}

static void test_books_survive_library_destruction_and_errors() {
    auto b_kept = std::make_shared<Book>("Classical Mechanics", "Leonard Susskind");
    auto b_borrowed = std::make_shared<Book>("Quantum Mechanics", "Leonard Susskind");
    Reader reader("Tarasa");

    {
        Library temp_lib("Temporary Branch");
        temp_lib.add_book(b_kept);
        temp_lib.add_book(b_borrowed);
        reader.borrow(temp_lib, "Quantum Mechanics");
        assert(temp_lib.available_count() == 1);
    }

    assert(b_kept->title() == "Classical Mechanics");
    assert(b_kept.use_count() == 1);
    assert(b_borrowed->title() == "Quantum Mechanics");
    assert(reader.has_book("Quantum Mechanics"));

    bool missing_borrow_threw = false;
    Library check_lib("Main");
    try {
        reader.borrow(check_lib, "Nonexistent");
    } catch (const std::out_of_range&) {
        missing_borrow_threw = true;
    }
    assert(missing_borrow_threw);
}

int main() {
    test_aggregation_and_docstrings();
    test_borrow_and_give_back();
    test_books_survive_library_destruction_and_errors();

    auto book_a = std::make_shared<Book>("UNIX Network Programming", "W. Richard Stevens");
    auto book_b = std::make_shared<Book>("Critique of Pure Reason", "Immanuel Kant");

    Reader student("Mykola");
    {
        Library local_lib("University Library");
        local_lib.add_book(book_a);
        local_lib.add_book(book_b);
        student.borrow(local_lib, "UNIX Network Programming");
        std::cout << "While library exists -> available: " << local_lib.available_count()
                  << ", borrowed by " << student.name() << ": " << student.borrowed_count() << "\n";
    }

    std::cout << "After library destroyed -> book_a still alive: '" << book_a->title()
              << "' by " << book_a->author() << "\n";
    std::cout << "After library destroyed -> book_b still alive: '" << book_b->title()
              << "' by " << book_b->author() << "\n";

    return 0;
}