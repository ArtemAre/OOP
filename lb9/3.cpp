#include <cassert>
#include <exception>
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
        return "Common base exception class for domain and configuration errors.";
    }
};

class ConfigKeyError : public std::runtime_error {
private:
    std::string key_;

public:
    explicit ConfigKeyError(std::string key)
        : std::runtime_error("Missing configuration key: " + key),
          key_(std::move(key)) {}

    const std::string& key() const {
        return key_;
    }

    static std::string doc() {
        return "Exception representing a missing key in configuration data (analogous to KeyError).";
    }
};

class ConfigParseError : public std::runtime_error {
private:
    std::string raw_value_;

public:
    explicit ConfigParseError(std::string raw_value)
        : std::runtime_error("Cannot parse integer value from: '" + raw_value + "'"),
          raw_value_(std::move(raw_value)) {}

    const std::string& raw_value() const {
        return raw_value_;
    }

    static std::string doc() {
        return "Exception representing an invalid numeric representation in configuration data (analogous to ValueError).";
    }
};

class ConfigError : public DomainError {
private:
    std::string key_;
    int port_;
    std::exception_ptr cause_;

    static std::string format_message(const std::string& key, int port, const std::string& reason) {
        return "Configuration error for key '" + key + "' (port=" + std::to_string(port) + "): " + reason;
    }

public:
    ConfigError(std::string key, int port, const std::string& reason, std::exception_ptr cause = nullptr)
        : DomainError(format_message(key, port, reason)),
          key_(std::move(key)),
          port_(port),
          cause_(cause) {}

    const std::string& key() const {
        return key_;
    }

    int port() const {
        return port_;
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
        return "Exception derived from DomainError storing key, port, and cause exception_ptr (equivalent to __cause__ via raise ... from).";
    }
};

static std::string parse_strict_port_doc() {
    return "Parses a strict base-10 integer string or throws ConfigParseError (ValueError equivalent).";
}

static int parse_strict_port(const std::string& raw) {
    if (raw.empty()) {
        throw ConfigParseError(raw);
    }
    std::size_t idx = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        idx = 1;
    } else if (raw[0] == '+') {
        idx = 1;
    }
    if (idx >= raw.size()) {
        throw ConfigParseError(raw);
    }
    for (std::size_t i = idx; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            throw ConfigParseError(raw);
        }
    }
    int parsed = 0;
    try {
        parsed = std::stoi(raw);
    } catch (const std::exception&) {
        throw ConfigParseError(raw);
    }
    (void)negative;
    return parsed;
}

static std::string load_port_doc() {
    return "Loads 'port' from config map, wrapping missing key (ConfigKeyError) or parse error (ConfigParseError) in ConfigError with cause, or rejecting ports outside 1..65535.";
}

static int load_port(const std::map<std::string, std::string>& config) {
    std::string raw_port;
    try {
        const auto it = config.find("port");
        if (it == config.end()) {
            throw ConfigKeyError("port");
        }
        raw_port = it->second;
    } catch (const ConfigKeyError&) {
        throw ConfigError("port", -1, "missing required key", std::current_exception());
    }

    int port = 0;
    try {
        port = parse_strict_port(raw_port);
    } catch (const ConfigParseError&) {
        throw ConfigError("port", -1, "invalid integer format '" + raw_port + "'", std::current_exception());
    }

    if (port < 1 || port > 65535) {
        throw ConfigError("port", port, "port out of valid range 1..65535", nullptr);
    }

    return port;
}

static void test_valid_port_and_docstrings() {
    assert(!DomainError::doc().empty());
    assert(!ConfigKeyError::doc().empty());
    assert(!ConfigParseError::doc().empty());
    assert(!ConfigError::doc().empty());
    assert(!parse_strict_port_doc().empty());
    assert(!load_port_doc().empty());

    const std::map<std::string, std::string> cfg{{"host", "127.0.0.1"}, {"port", "8080"}};
    assert(load_port(cfg) == 8080);
}

static void test_missing_key_and_parse_error_set_cause() {
    const std::map<std::string, std::string> missing_cfg{{"host", "localhost"}};
    bool missing_threw = false;
    bool has_cause_key = false;
    std::string cause_key_what;

    try {
        (void)load_port(missing_cfg);
    } catch (const ConfigError& err) {
        missing_threw = true;
        has_cause_key = err.has_cause();
        cause_key_what = err.cause_message();
        assert(err.key() == "port");
        assert(err.port() == -1);
    }
    assert(missing_threw);
    assert(has_cause_key);
    assert(cause_key_what.find("Missing configuration key: port") != std::string::npos);

    const std::map<std::string, std::string> bad_int_cfg{{"port", "not_a_number"}};
    bool parse_threw = false;
    bool has_cause_val = false;
    std::string cause_val_what;

    try {
        (void)load_port(bad_int_cfg);
    } catch (const ConfigError& err) {
        parse_threw = true;
        has_cause_val = err.has_cause();
        cause_val_what = err.cause_message();
        assert(err.key() == "port");
        assert(err.port() == -1);
    }
    assert(parse_threw);
    assert(has_cause_val);
    assert(cause_val_what.find("not_a_number") != std::string::npos);
}

static void test_out_of_range_port_and_base_catch() {
    const std::map<std::string, std::string> zero_cfg{{"port", "0"}};
    bool zero_threw = false;
    try {
        (void)load_port(zero_cfg);
    } catch (const ConfigError& err) {
        zero_threw = true;
        assert(err.port() == 0);
        assert(!err.has_cause());
    }
    assert(zero_threw);

    const std::map<std::string, std::string> high_cfg{{"port", "70000"}};
    bool high_threw = false;
    try {
        (void)load_port(high_cfg);
    } catch (const DomainError& base_err) {
        high_threw = true;
        const auto* cfg_err = dynamic_cast<const ConfigError*>(&base_err);
        assert(cfg_err != nullptr);
        assert(cfg_err->port() == 70000);
        assert(!cfg_err->has_cause());
    }
    assert(high_threw);
}

int main() {
    test_valid_port_and_docstrings();
    test_missing_key_and_parse_error_set_cause();
    test_out_of_range_port_and_base_catch();

    const std::map<std::string, std::string> sample_bad{{"port", "abc"}};
    try {
        (void)load_port(sample_bad);
    } catch (const ConfigError& err) {
        std::cout << "ConfigError: " << err.what() << "\n";
        std::cout << "has_cause (__cause__): " << err.has_cause()
                  << ", cause: " << err.cause_message() << "\n";
    }

    const std::map<std::string, std::string> sample_range{{"port", "65536"}};
    try {
        (void)load_port(sample_range);
    } catch (const ConfigError& err) {
        std::cout << "ConfigError (range): " << err.what()
                  << ", port=" << err.port()
                  << ", has_cause=" << err.has_cause() << "\n";
    }

    return 0;
}