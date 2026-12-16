#include <cassert>
#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class DomainError : public std::runtime_error {
public:
    explicit DomainError(const std::string& m) : std::runtime_error(m) {}
    static std::string doc() { return "Base domain error."; }
};
class NotFoundError : public DomainError {
    std::string id_;
public:
    explicit NotFoundError(std::string id)
        : DomainError("Not found: " + id), id_(std::move(id)) {}
    const std::string& id() const { return id_; }
    static std::string doc() { return "Missing repository item."; }
};
class UserNotFoundError : public DomainError {
    std::string uid_; std::exception_ptr c_;
public:
    UserNotFoundError(std::string uid, std::exception_ptr c = nullptr)
        : DomainError("No user: " + uid), uid_(std::move(uid)), c_(c) {}
    const std::string& user_id() const { return uid_; }
    std::exception_ptr cause() const { return c_; }
    static std::string doc() { return "User lookup error with cause."; }
};
class BatchError : public DomainError {
    std::vector<std::exception_ptr> errs_;
public:
    explicit BatchError(std::vector<std::exception_ptr> e)
        : DomainError("Batch errors: " + std::to_string(e.size())),
          errs_(std::move(e)) {}
    const std::vector<std::exception_ptr>& errors() const { return errs_; }
    static std::string doc() { return "Aggregated batch errors."; }
};
class Repository {
    std::map<std::string, std::string> d_;
public:
    explicit Repository(std::map<std::string, std::string> d)
        : d_(std::move(d)) {}
    std::string get(const std::string& id) const {
        auto it = d_.find(id);
        if (it == d_.end()) throw NotFoundError(id);
        return it->second;}
    static std::string doc() { return "Repository layer."; }};
class UserService {
    const Repository& repo_;public:
    explicit UserService(const Repository& r) : repo_(r) {}
    std::string find_user(const std::string& uid) const {
        try { return repo_.get("u:" + uid); }
        catch (const NotFoundError&) {
            throw UserNotFoundError(uid, std::current_exception());}}
    static std::string doc() { return "UserService layer."; }};
template <typename Items, typename Fn>
static void process_all(const Items& items, Fn&& fn) {
    std::vector<std::exception_ptr> errs;
    for (const auto& x : items) {
        try { fn(x); }
        catch (...) { errs.push_back(std::current_exception()); }}
    if (!errs.empty()) throw BatchError(std::move(errs));}
static std::string batch_doc() { return "Batch processor over items."; }
static void test_repo_and_docs() {
    using M = std::map<std::string, std::string>;
    assert(!DomainError::doc().empty() && !NotFoundError::doc().empty());
    assert(!UserNotFoundError::doc().empty() && !BatchError::doc().empty());
    assert(!Repository::doc().empty() && !UserService::doc().empty());
    assert(!batch_doc().empty());
    UserService svc(Repository(M{{"u:1", "Olena"}}));
    assert(svc.find_user("1") == "Olena");}
static void test_user_chain() {
    UserService svc(Repository({}));
    bool ok = false;
    try { (void)svc.find_user("42"); }
    catch (const UserNotFoundError& e) {
        ok = (e.user_id() == "42" && e.cause() != nullptr);
    }assert(ok);}
static void test_batch_all() {
    std::vector<int> out, in{1, 2, 3, 4};bool ok = false;
    try {
        process_all(in, [&](int v) {
            if (v % 2 == 0) throw NotFoundError(std::to_string(v));
            out.push_back(v);
        });
    } catch (const BatchError& b) { ok = (b.errors().size() == 2);}
    assert(ok && out.size() == 2);}
int main() {
    using M = std::map<std::string, std::string>;
    test_repo_and_docs(); test_user_chain(); test_batch_all();
    UserService svc(Repository(M{{"u:1", "Taras"}}));
    try {
        process_all(std::vector<std::string>{"1", "2", "3"},
                    [&](const std::string& id) {
            std::cout << id << "->" << svc.find_user(id) << "\n";});
    } catch (const BatchError& b) { std::cout << b.what() << "\n";}}