#include <cassert>
#include <cstddef>
#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
class DomainError : public std::runtime_error {
public:
    explicit DomainError(const std::string& m) : std::runtime_error(m) {}
    static std::string doc() { return "DomainError base."; }};
class TransactionError : public DomainError {
    std::string op_, key_;public:
    TransactionError(std::string op, std::string key)
        : DomainError("Tx '" + op + "' on '" + key + "'"),
          op_(std::move(op)), key_(std::move(key)) {}
    const std::string& op() const { return op_; }
    const std::string& key() const { return key_; }
    static std::string doc() { return "TransactionError."; }};
class Database {
    using Map = std::map<std::string, std::string>;
    Map d_; friend class Transaction;
    Map snap() const { return d_; }
    void restore(Map s) { d_ = std::move(s); }
public:Database() = default;
    explicit Database(Map init) : d_(std::move(init)) {}
    void set(std::string k, std::string v) {
        if (k.empty()) throw std::invalid_argument("Empty key");
        d_[std::move(k)] = std::move(v);}
    bool remove(const std::string& k) { return d_.erase(k) > 0; }
    bool has(const std::string& k) const { return d_.find(k) != d_.end(); }
    std::string get(const std::string& k) const {
        auto it = d_.find(k);
        if (it == d_.end()) throw std::out_of_range("No key: " + k);
        return it->second;
    }
    std::size_t size() const { return d_.size(); }
    static std::string doc() { return "Database."; }
};
class Transaction {
    using Map = std::map<std::string, std::string>;
    Database& db_; Map bak_; bool active_ = true, rolled_ = false;
public:
    explicit Transaction(Database& db) : db_(db), bak_(db.snap()) {}
    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;
    void rollback() {
        if (active_ && !rolled_) { db_.restore(bak_); rolled_ = true; active_ = false; }
    }
    void commit() {
        if (!active_) throw std::logic_error("Inactive tx");
        active_ = false;
    }
    ~Transaction() { if (active_ && std::uncaught_exceptions() > 0) rollback(); }
    static std::string doc() { return "Transaction RAII."; }
};
template <typename Fn> static void with_tx(Database& db, Fn&& body) {
    Transaction tx(db);
    try { std::forward<Fn>(body)(db, tx); tx.commit(); }
    catch (...) { tx.rollback(); throw; }
}
static void test_tx() {
    using M = std::map<std::string, std::string>;
    assert(!DomainError::doc().empty() && !Database::doc().empty());
    Database db(M{{"host", "localhost"}, {"bal", "100"}, {"st", "ok"}});
    with_tx(db, [](Database& d, Transaction&) {
        d.set("port", "5432"); d.set("host", "db.local");
    });
    assert(db.size() == 4 && db.get("host") == "db.local");
    bool threw = false;
    try {
        with_tx(db, [](Database& d, Transaction&) {
            d.set("bal", "250"); throw TransactionError("write", "bal");
        });
    } catch (const TransactionError& e) { threw = (e.op() == "write"); }
    assert(threw && db.get("bal") == "100");
}
static void test_unwind() {
    using M = std::map<std::string, std::string>;
    Database db(M{{"st", "ok"}});
    bool base = false;try {
        with_tx(db, [](Database& d, Transaction&) {
            d.set("st", "bad"); d.remove("st"); throw TransactionError("sync", "st");
        });
    } catch (const DomainError&) { base = true; }
    assert(base && db.has("st") && db.get("st") == "ok");
    try { Transaction tx(db); db.set("tmp", "1"); throw std::runtime_error("x"); }
    catch (const std::runtime_error&) {}
    assert(!db.has("tmp"));}
int main() {
    using M = std::map<std::string, std::string>;
    test_tx(); test_unwind();
    Database s(M{{"user", "taras"}, {"role", "admin"}});
    try {
        with_tx(s, [](Database& d, Transaction&) {
            d.set("role", "guest"); throw TransactionError("perms", "role");
        });
    } catch (const TransactionError& e) {
        std::cout << e.what() << " | role=" << s.get("role") << "\n";}}