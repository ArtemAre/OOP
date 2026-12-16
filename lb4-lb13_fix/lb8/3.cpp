#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class Book {   std::string t_, a_;
public:
    Book(std::string t, std::string a)
        : t_(std::move(t)), a_(std::move(a)) {
        if (t_.empty() || a_.empty()) throw std::invalid_argument("Empty");
    }
    const std::string& title() const { return t_; }
    const std::string& author() const { return a_; }
    static std::string doc() { return "Book in агрегація."; }
};
class Library;
class Reader {
    std::string n_;
    std::vector<std::shared_ptr<Book>> b_;
    friend class Library;
    void take(const std::shared_ptr<Book>& bk) { b_.push_back(bk); }
    std::shared_ptr<Book> drop(const std::string& t) {
        for (auto it = b_.begin(); it != b_.end(); ++it) {
            if ((*it)->title() == t) {
                auto p = *it; b_.erase(it); return p;}}
        throw std::out_of_range("No book");  }
public:
    explicit Reader(std::string n) : n_(std::move(n)) {
        if (n_.empty()) throw std::invalid_argument("Empty name");
    }
    std::size_t count() const { return b_.size(); }
    bool has(const std::string& t) const {
        return std::any_of(b_.begin(), b_.end(),
            [&t](const auto& p) { return p->title() == t; });
    }
    void borrow(Library& l, const std::string& t);
    void give_back(Library& l, const std::string& t);
    static std::string doc() { return "Reader borrows via агрегація."; }
};
class Library {
    std::vector<std::shared_ptr<Book>> av_;
public:
    std::size_t count() const { return av_.size(); }
    void add(const std::shared_ptr<Book>& bk) {
        if (!bk) throw std::invalid_argument("Null book");
        av_.push_back(bk);
    }
    void send_to(Reader& r, const std::string& t) {
        for (auto it = av_.begin(); it != av_.end(); ++it) {
            if ((*it)->title() == t) {
                auto p = *it; av_.erase(it); r.take(p); return;
            }
        }
        throw std::out_of_range("Missing");
    }
    void recv_from(Reader& r, const std::string& t) {
        av_.push_back(r.drop(t));
    }
    static std::string doc() { return "Library aggregates via агрегація."; }
};
inline void Reader::borrow(Library& l, const std::string& t) {
    l.send_to(*this, t);}
inline void Reader::give_back(Library& l, const std::string& t) {
    l.recv_from(*this, t);}
static void test_agg() {
    assert(Book::doc().find("агрегація") != std::string::npos);
    assert(Library::doc().find("агрегація") != std::string::npos);
    assert(Reader::doc().find("агрегація") != std::string::npos);
    auto b1 = std::make_shared<Book>("1984", "Orwell");
    Library l; l.add(b1); assert(l.count() == 1);
}
static void test_flow() {
    auto b = std::make_shared<Book>("Dune", "Herbert");
    Library l; l.add(b); Reader r("Oleg");
    r.borrow(l, "Dune");
    assert(l.count() == 0 && r.count() == 1 && r.has("Dune"));
    r.give_back(l, "Dune");
    assert(l.count() == 1 && r.count() == 0);
}
static void test_survive_err() {
    auto b1 = std::make_shared<Book>("Solaris", "Lem");
    auto b2 = std::make_shared<Book>("Code", "Petzold");
    Reader r("Max");
    { Library tmp; tmp.add(b1); tmp.add(b2); r.borrow(tmp, "Code"); }
    assert(b1->title() == "Solaris" && b1.use_count() == 1 && r.has("Code"));
    bool err = false;
    try { Library empty; r.borrow(empty, "Nope"); }
    catch (const std::out_of_range&) { err = true; }
    assert(err);}
int main() {
    test_agg(); test_flow(); test_survive_err();
    auto bk = std::make_shared<Book>("SICP", "Abelson");
    { Library lib; lib.add(bk); }
    std::cout << bk->title() << " - " << bk->author() << "\n";
    return 0;}