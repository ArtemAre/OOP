#include <cassert>
#include <cstddef>
#include <exception>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class DomainError : public std::runtime_error {
public:
    explicit DomainError(const std::string& message)
        : std::runtime_error(message) {}

    static std::string doc() {
        return "Common base exception class for resource and context management domain errors.";
    }
};

class ResourceError : public DomainError {
private:
    std::string resource_name_;
    std::string stage_;

    static std::string format_message(const std::string& resource_name, const std::string& stage) {
        return "Resource error on '" + resource_name + "' during '" + stage + "'";
    }

public:
    ResourceError(std::string resource_name, std::string stage)
        : DomainError(format_message(resource_name, stage)),
          resource_name_(std::move(resource_name)),
          stage_(std::move(stage)) {}

    const std::string& resource_name() const {
        return resource_name_;
    }

    const std::string& stage() const {
        return stage_;
    }

    static std::string doc() {
        return "Exception derived from DomainError carrying resource_name and lifecycle stage attributes.";
    }
};

class Resource {
private:
    std::string name_;
    std::vector<std::string>* log_;
    bool open_ = false;
    bool fail_on_enter_ = false;
    bool fail_on_exit_ = false;

public:
    Resource(
        std::string name,
        std::vector<std::string>* log,
        bool fail_on_enter = false,
        bool fail_on_exit = false
    )
        : name_(std::move(name)),
          log_(log),
          fail_on_enter_(fail_on_enter),
          fail_on_exit_(fail_on_exit) {
        if (name_.empty()) {
            throw std::invalid_argument("Resource name cannot be empty");
        }
    }

    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;

    const std::string& name() const {
        return name_;
    }

    bool is_open() const {
        return open_;
    }

    Resource& enter() {
        if (fail_on_enter_) {
            throw ResourceError(name_, "enter");
        }
        open_ = true;
        if (log_ != nullptr) {
            log_->push_back("enter:" + name_);
        }
        return *this;
    }

    void exit(std::exception_ptr exc = nullptr) {
        (void)exc;
        if (!open_) {
            return;
        }
        open_ = false;
        if (log_ != nullptr) {
            log_->push_back("exit:" + name_);
        }
        if (fail_on_exit_) {
            throw ResourceError(name_, "exit");
        }
    }

    ~Resource() {
        if (open_) {
            open_ = false;
            if (log_ != nullptr) {
                log_->push_back("exit:" + name_);
            }
        }
    }

    static std::string doc() {
        return "Managed resource exposing enter() and exit() context protocol methods and recording lifecycle events.";
    }
};

static std::string opened_context_doc() {
    return "Context manager factory analogous to @contextmanager: opens a Resource, yields it to a block, and ensures exit() runs.";
}

class OpenedContext {
private:
    Resource resource_;
    bool entered_ = false;

public:
    OpenedContext(std::string name, std::vector<std::string>& log)
        : resource_(std::move(name), &log) {}

    OpenedContext(const OpenedContext&) = delete;
    OpenedContext& operator=(const OpenedContext&) = delete;

    Resource& enter() {
        resource_.enter();
        entered_ = true;
        return resource_;
    }

    void exit(std::exception_ptr exc = nullptr) {
        if (entered_) {
            entered_ = false;
            resource_.exit(exc);
        }
    }

    template <typename Fn>
    auto run(Fn&& block) -> decltype(std::forward<Fn>(block)(resource_)) {
        Resource& res = enter();
        try {
            if constexpr (std::is_void_v<decltype(std::forward<Fn>(block)(res))>) {
                std::forward<Fn>(block)(res);
                exit(nullptr);
            } else {
                auto result = std::forward<Fn>(block)(res);
                exit(nullptr);
                return result;
            }
        } catch (...) {
            const std::exception_ptr current_exc = std::current_exception();
            try {
                exit(current_exc);
            } catch (...) {
            }
            std::rethrow_exception(current_exc);
        }
    }

    ~OpenedContext() {
        if (entered_) {
            entered_ = false;
            try {
                resource_.exit(nullptr);
            } catch (...) {
            }
        }
    }

    static std::string doc() {
        return "Scoped context guard created by opened(name, log) that enters a Resource and guarantees exit() on normal or exceptional completion.";
    }
};

static OpenedContext opened(std::string name, std::vector<std::string>& log) {
    return OpenedContext(std::move(name), log);
}

static void test_nested_closing_order_lifo() {
    assert(!DomainError::doc().empty());
    assert(!ResourceError::doc().empty());
    assert(!Resource::doc().empty());
    assert(!opened_context_doc().empty());
    assert(!OpenedContext::doc().empty());

    std::vector<std::string> log;
    auto outer = opened("outer", log);
    auto inner = opened("inner", log);

    outer.run([&](Resource& out_res) {
        assert(out_res.is_open());
        inner.run([&](Resource& in_res) {
            assert(in_res.is_open());
            log.push_back("work:" + out_res.name() + "+" + in_res.name());
        });
        assert(!inner.enter().is_open());
        inner.exit();
    });

    std::vector<std::string> clean_log;
    opened("db", clean_log).run([&](Resource& db) {
        opened("cache", clean_log).run([&](Resource& cache) {
            clean_log.push_back("use:" + db.name() + "/" + cache.name());
        });
    });

    assert(clean_log.size() == 5);
    assert(clean_log[0] == "enter:db");
    assert(clean_log[1] == "enter:cache");
    assert(clean_log[2] == "use:db/cache");
    assert(clean_log[3] == "exit:cache");
    assert(clean_log[4] == "exit:db");
}

static void test_closes_nested_resources_on_error_and_rethrows() {
    std::vector<std::string> log;
    bool caught_expected = false;
    std::string caught_resource;
    std::string caught_stage;

    try {
        opened("conn", log).run([&](Resource&) {
            opened("tx", log).run([&](Resource&) {
                log.push_back("before_error");
                throw ResourceError("tx", "execute");
            });
        });
    } catch (const ResourceError& err) {
        caught_expected = true;
        caught_resource = err.resource_name();
        caught_stage = err.stage();
    }

    assert(caught_expected);
    assert(caught_resource == "tx");
    assert(caught_stage == "execute");

    assert(log.size() == 5);
    assert(log[0] == "enter:conn");
    assert(log[1] == "enter:tx");
    assert(log[2] == "before_error");
    assert(log[3] == "exit:tx");
    assert(log[4] == "exit:conn");
}

static void test_enter_failure_and_base_exception_catch() {
    std::vector<std::string> log;
    Resource failing_open("locked_device", &log, true, false);

    bool threw_on_enter = false;
    try {
        failing_open.enter();
    } catch (const DomainError& base_err) {
        threw_on_enter = true;
        const auto* res_err = dynamic_cast<const ResourceError*>(&base_err);
        assert(res_err != nullptr);
        assert(res_err->resource_name() == "locked_device");
        assert(res_err->stage() == "enter");
    }

    assert(threw_on_enter);
    assert(!failing_open.is_open());
    assert(log.empty());
}

int main() {
    test_nested_closing_order_lifo();
    test_closes_nested_resources_on_error_and_rethrows();
    test_enter_failure_and_base_exception_catch();

    std::vector<std::string> trace;
    try {
        opened("file_handle", trace).run([&](Resource&) {
            opened("parser_stream", trace).run([&](Resource&) {
                trace.push_back("parsing");
                throw ResourceError("parser_stream", "parse");
            });
        });
    } catch (const ResourceError& err) {
        std::cout << "Caught exception: " << err.what() << "\n";
    }

    std::cout << "Trace log:\n";
    for (const std::string& entry : trace) {
        std::cout << "  " << entry << "\n";
    }

    return 0;
}