#include <cassert>
#include <cstddef>
#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class DomainError : public std::runtime_error {
public:
    explicit DomainError(const std::string& message)
        : std::runtime_error(message) {}

    static std::string doc() {
        return "Common base exception class across repository, service, and batch processing layers.";
    }
};

class NotFoundError : public DomainError {
private:
    std::string entity_id_;

    static std::string format_message(const std::string& entity_id) {
        return "Entity not found: '" + entity_id + "'";
    }

public:
    explicit NotFoundError(std::string entity_id)
        : DomainError(format_message(entity_id)),
          entity_id_(std::move(entity_id)) {}

    const std::string& entity_id() const {
        return entity_id_;
    }

    static std::string doc() {
        return "Repository-layer exception derived from DomainError storing missing entity_id.";
    }
};

class UserNotFoundError : public DomainError {
private:
    std::string user_id_;
    std::exception_ptr cause_;

    static std::string format_message(const std::string& user_id) {
        return "User not found in service layer: '" + user_id + "'";
    }

public:
    UserNotFoundError(std::string user_id, std::exception_ptr cause = nullptr)
        : DomainError(format_message(user_id)),
          user_id_(std::move(user_id)),
          cause_(std::move(cause)) {}

    const std::string& user_id() const {
        return user_id_;
    }

    std::exception_ptr cause() const {
        return cause_;
    }

    bool has_cause() const {
        return cause_ != nullptr;
    }

    std::string cause_message() const {
        if (!cause_) {
            return "";
        }
        try {
            std::rethrow_exception(cause_);
        } catch (const std::exception& ex) {
            return ex.what();
        } catch (...) {
            return "Unknown non-standard cause exception";
        }
    }

    static std::string doc() {
        return "Service-layer exception derived from DomainError storing user_id and chained cause exception_ptr.";
    }
};

class BatchError : public DomainError {
private:
    std::vector<std::exception_ptr> errors_;
    std::vector<std::string> error_messages_;

    static std::string format_message(const std::vector<std::string>& messages) {
        std::string out = "Batch processing completed with " + std::to_string(messages.size()) + " error(s): ";
        for (std::size_t i = 0; i < messages.size(); ++i) {
            if (i > 0) {
                out += "; ";
            }
            out += "[" + std::to_string(i + 1) + "] " + messages[i];
        }
        return out;
    }

public:
    BatchError(std::vector<std::exception_ptr> errors, std::vector<std::string> error_messages)
        : DomainError(format_message(error_messages)),
          errors_(std::move(errors)),
          error_messages_(std::move(error_messages)) {}

    const std::vector<std::exception_ptr>& errors() const {
        return errors_;
    }

    const std::vector<std::string>& error_messages() const {
        return error_messages_;
    }

    std::size_t error_count() const {
        return errors_.size();
    }

    static std::string doc() {
        return "Exception derived from DomainError containing all exception_ptr and message entries collected during batch execution.";
    }
};

struct User {
    std::string id;
    std::string username;

    static std::string doc() {
        return "Domain entity representing a user record with id and username.";
    }
};

class Repository {
private:
    std::map<std::string, User> storage_;

public:
    explicit Repository(std::vector<User> initial_users = {}) {
        for (auto& u : initial_users) {
            storage_.emplace(u.id, std::move(u));
        }
    }

    void add(User user) {
        if (user.id.empty()) {
            throw std::invalid_argument("User id cannot be empty");
        }
        storage_[user.id] = std::move(user);
    }

    User get(const std::string& id) const {
        const auto it = storage_.find(id);
        if (it == storage_.end()) {
            throw NotFoundError(id);
        }
        return it->second;
    }

    std::size_t size() const {
        return storage_.size();
    }

    static std::string doc() {
        return "Data access layer storing User records and throwing NotFoundError when an id is missing.";
    }
};

class UserService {
private:
    const Repository& repo_;

public:
    explicit UserService(const Repository& repo) : repo_(repo) {}

    User get_user(const std::string& user_id) const {
        try {
            return repo_.get(user_id);
        } catch (const NotFoundError&) {
            throw UserNotFoundError(user_id, std::current_exception());
        }
    }

    static std::string doc() {
        return "Service layer wrapping Repository::get(id) and chaining NotFoundError into UserNotFoundError(user_id).";
    }
};

static std::string process_all_doc() {
    return "Applies fn to every item in items without aborting on failure; if any item raises an exception, throws BatchError with all collected errors.";
}

template <typename Item, typename Fn>
static std::vector<std::invoke_result_t<Fn, const Item&>> process_all(
    const std::vector<Item>& items,
    Fn&& fn
) {
    using ResultT = std::invoke_result_t<Fn, const Item&>;
    std::vector<ResultT> successes;
    std::vector<std::exception_ptr> caught_errors;
    std::vector<std::string> caught_messages;

    for (const auto& item : items) {
        try {
            successes.push_back(std::forward<Fn>(fn)(item));
        } catch (const std::exception& ex) {
            caught_errors.push_back(std::current_exception());
            caught_messages.push_back(ex.what());
        } catch (...) {
            caught_errors.push_back(std::current_exception());
            caught_messages.push_back("Unknown non-standard error");
        }
    }

    if (!caught_errors.empty()) {
        throw BatchError(std::move(caught_errors), std::move(caught_messages));
    }

    return successes;
}

static void test_repository_and_service_exception_chaining() {
    assert(!DomainError::doc().empty());
    assert(!NotFoundError::doc().empty());
    assert(!UserNotFoundError::doc().empty());
    assert(!BatchError::doc().empty());
    assert(!User::doc().empty());
    assert(!Repository::doc().empty());
    assert(!UserService::doc().empty());
    assert(!process_all_doc().empty());

    Repository repo({User{"u1", "alice"}, User{"u2", "bob"}});
    UserService service(repo);

    const User found = service.get_user("u1");
    assert(found.username == "alice");

    bool threw_user_not_found = false;
    std::string captured_user_id;
    bool chained = false;
    std::string cause_what;

    try {
        (void)service.get_user("missing_42");
    } catch (const UserNotFoundError& err) {
        threw_user_not_found = true;
        captured_user_id = err.user_id();
        chained = err.has_cause();
        cause_what = err.cause_message();
    }

    assert(threw_user_not_found);
    assert(captured_user_id == "missing_42");
    assert(chained);
    assert(cause_what.find("missing_42") != std::string::npos);

    bool caught_via_domain = false;
    try {
        (void)service.get_user("u999");
    } catch (const DomainError&) {
        caught_via_domain = true;
    }
    assert(caught_via_domain);
}

static void test_process_all_success_and_batch_error_collection() {
    Repository repo({User{"1", "neo"}, User{"3", "trinity"}});
    UserService service(repo);

    const std::vector<std::string> ok_ids{"1", "3"};
    const std::vector<User> ok_users = process_all(ok_ids, [&service](const std::string& id) {
        return service.get_user(id);
    });
    assert(ok_users.size() == 2);
    assert(ok_users[0].username == "neo");
    assert(ok_users[1].username == "trinity");

    const std::vector<std::string> mixed_ids{"1", "bad_a", "3", "bad_b"};
    int visited = 0;
    bool threw_batch = false;
    std::size_t err_cnt = 0;
    std::vector<std::string> err_msgs;

    try {
        (void)process_all(mixed_ids, [&service, &visited](const std::string& id) {
            ++visited;
            return service.get_user(id);
        });
    } catch (const BatchError& berr) {
        threw_batch = true;
        err_cnt = berr.error_count();
        err_msgs = berr.error_messages();
        assert(berr.errors().size() == 2);
    }

    assert(visited == 4);
    assert(threw_batch);
    assert(err_cnt == 2);
    assert(err_msgs.size() == 2);
    assert(err_msgs[0].find("bad_a") != std::string::npos);
    assert(err_msgs[1].find("bad_b") != std::string::npos);
}

static void test_batch_error_caught_via_domain_base() {
    const std::vector<int> nums{10, 0, 5, -1};
    bool caught_base = false;
    std::size_t total_errs = 0;

    try {
        (void)process_all(nums, [](int x) {
            if (x <= 0) {
                throw NotFoundError("num:" + std::to_string(x));
            }
            return x * 10;
        });
    } catch (const DomainError& base_err) {
        caught_base = true;
        const auto* be = dynamic_cast<const BatchError*>(&base_err);
        assert(be != nullptr);
        total_errs = be->error_count();
    }

    assert(caught_base);
    assert(total_errs == 2);
}

int main() {
    test_repository_and_service_exception_chaining();
    test_process_all_success_and_batch_error_collection();
    test_batch_error_caught_via_domain_base();

    Repository repo({User{"101", "olena"}, User{"102", "dmytro"}});
    UserService service(repo);

    const std::vector<std::string> batch_ids{"101", "404_user", "102", "500_user"};
    try {
        (void)process_all(batch_ids, [&service](const std::string& uid) {
            return service.get_user(uid);
        });
    } catch (const BatchError& berr) {
        std::cout << "BatchError caught: " << berr.what() << "\n";
        for (std::size_t i = 0; i < berr.error_count(); ++i) {
            std::cout << "  Error " << (i + 1) << ": " << berr.error_messages()[i] << "\n";
            try {
                std::rethrow_exception(berr.errors()[i]);
            } catch (const UserNotFoundError& unfe) {
                std::cout << "    user_id=" << unfe.user_id()
                          << ", has_cause=" << unfe.has_cause()
                          << ", cause=" << unfe.cause_message() << "\n";
            }
        }
    }

    return 0;
}