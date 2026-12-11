#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Logger {
protected:
    Logger() = default;

public:
    virtual ~Logger() = default;

    virtual void log(const std::string& level, const std::string& msg) = 0;

    static std::string doc() {
        return "Abstract logger interface defining log(level, msg).";
    }
};

class ListLogger : public Logger {
private:
    std::vector<std::string> entries_;

public:
    ListLogger() = default;

    void log(const std::string& level, const std::string& msg) override {
        if (level.empty()) {
            throw std::invalid_argument("Log level cannot be empty");
        }
        entries_.push_back("[" + level + "] " + msg);
    }

    const std::vector<std::string>& entries() const {
        return entries_;
    }

    std::size_t size() const {
        return entries_.size();
    }

    static std::string doc() {
        return "Logger implementation that stores formatted log messages in an in-memory vector.";
    }
};

class StreamLogger : public Logger {
private:
    std::ostream& stream_;

public:
    explicit StreamLogger(std::ostream& stream) : stream_(stream) {}

    void log(const std::string& level, const std::string& msg) override {
        if (level.empty()) {
            throw std::invalid_argument("Log level cannot be empty");
        }
        stream_ << "[" << level << "] " << msg << "\n";
    }

    static std::string doc() {
        return "Logger implementation that writes formatted log messages to an output stream.";
    }
};

class NullLogger : public Logger {
public:
    NullLogger() = default;

    void log(const std::string& level, const std::string& msg) override {
        (void)level;
        (void)msg;
    }

    static std::string doc() {
        return "No-op logger implementation that discards all log messages.";
    }
};

class OrderService {
private:
    std::shared_ptr<Logger> logger_;

public:
    explicit OrderService(std::shared_ptr<Logger> logger)
        : logger_(std::move(logger)) {
        if (!logger_) {
            throw std::invalid_argument("OrderService logger cannot be null");
        }
    }

    bool place_order(const std::string& order_id, int quantity) {
        if (order_id.empty()) {
            logger_->log("ERROR", "Order rejected: empty order_id");
            return false;
        }
        if (quantity <= 0) {
            logger_->log("ERROR", "Order '" + order_id + "' rejected: invalid quantity " + std::to_string(quantity));
            return false;
        }
        logger_->log("INFO", "Order '" + order_id + "' placed with quantity " + std::to_string(quantity));
        return true;
    }

    static std::string doc() {
        return "Order processing service that logs successful and failed orders via a Logger.";
    }
};

static void test_logger_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<Logger>);
    static_assert(!std::is_constructible_v<Logger>);
    assert(!Logger::doc().empty());
    assert(!ListLogger::doc().empty());
    assert(!StreamLogger::doc().empty());
    assert(!NullLogger::doc().empty());
    assert(!OrderService::doc().empty());
}

static void test_list_logger_and_order_service() {
    auto list_logger = std::make_shared<ListLogger>();
    OrderService service(list_logger);

    assert(service.place_order("ORD-101", 3));
    assert(!service.place_order("ORD-102", 0));
    assert(!service.place_order("", 2));

    assert(list_logger->size() == 3);
    assert(list_logger->entries()[0] == "[INFO] Order 'ORD-101' placed with quantity 3");
    assert(list_logger->entries()[1] == "[ERROR] Order 'ORD-102' rejected: invalid quantity 0");
    assert(list_logger->entries()[2] == "[ERROR] Order rejected: empty order_id");
}

static void test_stream_and_null_loggers() {
    std::ostringstream oss;
    auto stream_logger = std::make_shared<StreamLogger>(oss);
    OrderService stream_service(stream_logger);
    assert(stream_service.place_order("ORD-201", 1));
    assert(oss.str() == "[INFO] Order 'ORD-201' placed with quantity 1\n");

    auto null_logger = std::make_shared<NullLogger>();
    OrderService null_service(null_logger);
    assert(null_service.place_order("ORD-301", 5));
    assert(!null_service.place_order("ORD-302", -1));
}

int main() {
    test_logger_abstract_and_docstrings();
    test_list_logger_and_order_service();
    test_stream_and_null_loggers();

    auto mem_log = std::make_shared<ListLogger>();
    auto console_log = std::make_shared<StreamLogger>(std::cout);
    auto silent_log = std::make_shared<NullLogger>();

    OrderService svc_list(mem_log);
    OrderService svc_stream(console_log);
    OrderService svc_null(silent_log);

    svc_list.place_order("A-1", 2);
    svc_list.place_order("A-2", -4);

    svc_stream.place_order("B-1", 10);
    svc_stream.place_order("B-2", 0);

    svc_null.place_order("C-1", 7);

    for (const std::string& line : mem_log->entries()) {
        std::cout << "ListLogger entry -> " << line << "\n";
    }

    return 0;
}