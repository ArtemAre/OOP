#include <cassert>
#include <cstddef>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

class DomainError : public std::runtime_error {
public:
    explicit DomainError(const std::string& message)
        : std::runtime_error(message) {}

    static std::string doc() {
        return "Common base exception class for database and transaction domain errors.";
    }
};

class TransactionError : public DomainError {
private:
    std::string operation_;
    std::string key_;

    static std::string format_message(const std::string& operation, const std::string& key) {
        return "Transaction failed during '" + operation + "' on key '" + key + "'";
    }

public:
    TransactionError(std::string operation, std::string key)
        : DomainError(format_message(operation, key)),
          operation_(std::move(operation)),
          key_(std::move(key)) {}

    const std::string& operation() const {
        return operation_;
    }

    const std::string& key() const {
        return key_;
    }

    static std::string doc() {
        return "Exception derived from DomainError storing failed operation name and key.";
    }
};

class Database {
private:
    std::map<std::string, std::string> data_;

    friend class Transaction;

    std::map<std::string, std::string> snapshot() const {
        return data_;
    }

    void restore(std::map<std::string, std::string> saved) {
        data_ = std::move(saved);
    }

public:
    Database() = default;

    explicit Database(std::map<std::string, std::string> initial_data)
        : data_(std::move(initial_data)) {}

    void set(std::string key, std::string value) {
        if (key.empty()) {
            throw std::invalid_argument("Database key cannot be empty");
        }
        data_[std::move(key)] = std::move(value);
    }

    bool remove(const std::string& key) {
        return data_.erase(key) > 0;
    }

    bool contains(const std::string& key) const {
        return data_.find(key) != data_.end();
    }

    std::string get(const std::string& key) const {
        const auto it = data_.find(key);
        if (it == data_.end()) {
            throw std::out_of_range("Key not found in Database: " + key);
        }
        return it->second;
    }

    std::size_t size() const {
        return data_.size();
    }

    static std::string doc() {
        return "In-memory key-value Database encapsulating an internal map and supporting transactional snapshot/rollback.";
    }
};

class Transaction {
private:
    Database& db_;
    std::map<std::string, std::string> backup_;
    bool active_ = true;
    bool rolled_back_ = false;

public:
    explicit Transaction(Database& db)
        : db_(db), backup_(db.snapshot()) {}

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    void rollback() {
        if (active_ && !rolled_back_) {
            db_.restore(backup_);
            rolled_back_ = true;
            active_ = false;
        }
    }

    void commit() {
        if (!active_) {
            throw std::logic_error("Transaction is no longer active");
        }
        active_ = false;
    }

    bool was_rolled_back() const {
        return rolled_back_;
    }

    ~Transaction() {
        if (active_ && std::uncaught_exceptions() > 0) {
            db_.restore(backup_);
            rolled_back_ = true;
            active_ = false;
        }
    }

    static std::string doc() {
        return "RAII context manager for Database that snapshots state on entry and rolls back on uncaught exception without suppressing it.";
    }
};

static std::string with_transaction_doc() {
    return "Executes body within a Transaction(db) scope, rolling back on exception and rethrowing the original exception.";
}

template <typename Fn>
static void with_transaction(Database& db, Fn&& body) {
    Transaction tx(db);
    try {
        std::forward<Fn>(body)(db, tx);
        tx.commit();
    } catch (...) {
        tx.rollback();
        throw;
    }
}

static void test_transaction_commit_and_docstrings() {
    assert(!DomainError::doc().empty());
    assert(!TransactionError::doc().empty());
    assert(!Database::doc().empty());
    assert(!Transaction::doc().empty());
    assert(!with_transaction_doc().empty());

    Database db({{"host", "localhost"}});
    with_transaction(db, [](Database& d, Transaction&) {
        d.set("port", "5432");
        d.set("host", "db.internal");
    });

    assert(db.size() == 2);
    assert(db.get("host") == "db.internal");
    assert(db.get("port") == "5432");
}

static void test_transaction_rollback_and_exception_propagates() {
    Database db({{"balance", "100"}, {"currency", "UAH"}});

    bool threw_tx_error = false;
    std::string failed_op;
    std::string failed_key;

    try {
        with_transaction(db, [](Database& d, Transaction&) {
            d.set("balance", "250");
            d.set("audit", "pending");
            throw TransactionError("write_ledger", "balance");
        });
    } catch (const TransactionError& err) {
        threw_tx_error = true;
        failed_op = err.operation();
        failed_key = err.key();
    }

    assert(threw_tx_error);
    assert(failed_op == "write_ledger");
    assert(failed_key == "balance");
    assert(db.get("balance") == "100");
    assert(!db.contains("audit"));
    assert(db.size() == 2);
}

static void test_rollback_via_base_exception_and_scope_unwinding() {
    Database db({{"state", "clean"}});

    bool caught_via_base = false;
    try {
        with_transaction(db, [](Database& d, Transaction&) {
            d.set("state", "dirty");
            d.remove("state");
            throw TransactionError("sync", "state");
        });
    } catch (const DomainError&) {
        caught_via_base = true;
    }

    assert(caught_via_base);
    assert(db.contains("state"));
    assert(db.get("state") == "clean");

    bool caught_std_runtime = false;
    try {
        Transaction tx(db);
        db.set("temp", "value");
        throw std::runtime_error("unexpected failure");
    } catch (const std::runtime_error&) {
        caught_std_runtime = true;
    }
    assert(caught_std_runtime);
    assert(!db.contains("temp"));
    assert(db.get("state") == "clean");
}

int main() {
    test_transaction_commit_and_docstrings();
    test_transaction_rollback_and_exception_propagates();
    test_rollback_via_base_exception_and_scope_unwinding();

    Database store({{"user", "taras"}, {"role", "admin"}});
    try {
        with_transaction(store, [](Database& d, Transaction&) {
            d.set("role", "guest");
            d.set("flag", "experimental");
            throw TransactionError("update_permissions", "role");
        });
    } catch (const TransactionError& err) {
        std::cout << "Exception propagated: " << err.what()
                  << " (op=" << err.operation() << ", key=" << err.key() << ")\n";
    }
    std::cout << "Database after rollback -> user: " << store.get("user")
              << ", role: " << store.get("role")
              << ", has 'flag': " << store.contains("flag") << "\n";

    return 0;
}