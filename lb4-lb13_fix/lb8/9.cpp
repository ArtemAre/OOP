#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>
class File {
    std::string n_; std::size_t sz_;
public:
    File(std::string n, std::size_t s) : n_(std::move(n)), sz_(s) {
        if (n_.empty()) throw std::invalid_argument("Empty file");
    }
    const std::string& name() const { return n_; }
    std::size_t total_size() const { return sz_; }
    std::size_t count_files() const { return 1; }
    std::optional<std::string> find(const std::string& t) const {
        return (n_ == t) ? std::optional<std::string>(n_) : std::nullopt;
    }
    static std::string doc() { return "File via рекурсивна композиція."; }
};
class Folder {
public:
    using Entry = std::variant<
        std::unique_ptr<File>, std::unique_ptr<Folder>>;
private:
    std::string n_; std::vector<Entry> items_;
    template <typename Fn> auto sum_visit(Fn&& fn) const {
        std::size_t tot = 0;
        for (const auto& e : items_) {
            tot += std::visit([&fn](const auto& p) { return fn(*p); }, e);
        }
        return tot;
    }
public:
    explicit Folder(std::string n) : n_(std::move(n)) {
        if (n_.empty()) throw std::invalid_argument("Empty dir");
    }
    File& add_file(std::string n, std::size_t s) {
        auto p = std::make_unique<File>(std::move(n), s);
        File& r = *p; items_.push_back(std::move(p)); return r;
    }
    Folder& add_folder(std::string n) {
        auto p = std::make_unique<Folder>(std::move(n));
        Folder& r = *p; items_.push_back(std::move(p)); return r;
    }
    std::size_t total_size() const {
        return sum_visit([](const auto& x) { return x.total_size(); });
    }
    std::size_t count_files() const {
        return sum_visit([](const auto& x) { return x.count_files(); });
    }
    std::optional<std::string> find(const std::string& t) const {
        if (n_ == t) return n_;
        for (const auto& e : items_) {
            auto sub = std::visit(
                [&t](const auto& p) { return p->find(t); }, e);
            if (sub) return n_ + "/" + *sub;
        }
        return std::nullopt;
    }
    static std::string doc() { return "Folder via рекурсивна композиція."; }
};
static void test_tree() {
    assert(File::doc().find("рекурсивна композиція") != std::string::npos);
    assert(Folder::doc().find("рекурсивна композиція") != std::string::npos);
    Folder root("root"); root.add_file("a.txt", 120);
    auto& sub = root.add_folder("sub"); sub.add_file("b.cpp", 880);
    assert(root.total_size() == 1000 && root.count_files() == 2);
}
static void test_paths() {
    Folder root("root"); auto& d = root.add_folder("dir");
    d.add_file("f", 250);
    auto f = root.find("f");
    assert(f && *f == "root/dir/f");
    assert(!root.find("nope").has_value());
}
static void test_err() {
    Folder emp("emp");
    assert(emp.total_size() == 0 && emp.count_files() == 0);
    bool e1 = false, e2 = false;
    try { File bad("", 1); }
    catch (const std::invalid_argument&) { e1 = true; }
    try { Folder bad(""); }
    catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2);
}
int main() {
    test_tree(); test_paths(); test_err();
    Folder root("root"); auto& dir = root.add_folder("dir");
    dir.add_file("file", 256);
    auto p = root.find("file");
    std::cout << root.total_size() << " " << (p ? *p : "None") << "\n";
    return 0;
}