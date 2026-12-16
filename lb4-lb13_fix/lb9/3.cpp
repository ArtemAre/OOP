#include <cassert>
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
class ConfigKeyError : public std::runtime_error {
    std::string k_;public:
    explicit ConfigKeyError(std::string k)
        : std::runtime_error("Missing key: " + k), k_(std::move(k)) {}
    const std::string& key() const { return k_; }
    static std::string doc() { return "ConfigKeyError."; }
};
class ConfigParseError : public std::runtime_error {
    std::string raw_;public:
    explicit ConfigParseError(std::string r)
        : std::runtime_error("Bad int: '" + r + "'"), raw_(std::move(r)) {}
    const std::string& raw() const { return raw_; }
    static std::string doc() { return "ConfigParseError."; }};
class ConfigError : public DomainError {
    std::string k_; int p_; std::exception_ptr c_;
public:
    ConfigError(std::string k, int p, const std::string& r,
                std::exception_ptr c = nullptr)
        : DomainError("Key '" + k + "' (" + std::to_string(p) + "): " + r),
          k_(std::move(k)), p_(p), c_(c) {}
    const std::string& key() const { return k_; }
    int port() const { return p_; }
    bool has_cause() const { return c_ != nullptr; }
    std::string cause_msg() const {
        if (!c_) return "";try{ std::rethrow_exception(c_); }
        catch (const std::exception& e) { return e.what(); }
        catch (...) { return "Unknown cause"; }}
    static std::string doc() { return "ConfigError with cause.";}};
static int parse_port(const std::string& raw) {
    if (raw.empty()) throw ConfigParseError(raw);
    std::size_t i = (raw[0] == '-' || raw[0] == '+') ? 1 : 0;
    if (i >= raw.size()) throw ConfigParseError(raw);
    for (std::size_t k = i; k < raw.size(); ++k)
        if (raw[k] < '0' || raw[k] > '9') throw ConfigParseError(raw);
    try { return std::stoi(raw); }
    catch (const std::exception&) { throw ConfigParseError(raw);}}
static int load_port(const std::map<std::string, std::string>& cfg) {
    using EP = std::exception_ptr;std::string raw;try {
        auto it = cfg.find("port");
        if (it == cfg.end()) throw ConfigKeyError("port");
        raw = it->second;
    } catch (const ConfigKeyError&) {
        throw ConfigError("port", -1, "missing key", std::current_exception());
    }int port = 0;
    try { port = parse_port(raw); }
    catch (const ConfigParseError&) {
        throw ConfigError("port", -1, "bad format", std::current_exception());
    }
    if (port < 1 || port > 65535)
        throw ConfigError("port", port, "range 1..65535", EP{});
    return port;}
static void test_valid() {
    using M = std::map<std::string, std::string>;
    assert(!DomainError::doc().empty() && !ConfigKeyError::doc().empty());
    assert(!ConfigParseError::doc().empty() && !ConfigError::doc().empty());
    assert(load_port(M{{"host", "127.0.0.1"}, {"port", "8080"}}) == 8080);
}
static void test_causes() {
    using M = std::map<std::string, std::string>;
    bool mk = false, hk = false; std::string km;
    try { (void)load_port(M{{"host", "localhost"}}); }
    catch (const ConfigError& e) {
        mk = true; hk = e.has_cause(); km = e.cause_msg();
        assert(e.key() == "port" && e.port() == -1);}
    assert(mk && hk && km.find("Missing key: port") != std::string::npos);
    bool pe = false, hp = false;
    try { (void)load_port(M{{"port", "abc"}}); }
    catch (const ConfigError& e) { pe = true; hp = e.has_cause(); }
    assert(pe && hp);}
static void test_range() {
    using M = std::map<std::string, std::string>;
    bool z = false;
    try { (void)load_port(M{{"port", "0"}}); }
    catch (const ConfigError& e) { z = (e.port() == 0 && !e.has_cause()); }
    assert(z);bool h = false;
    try { (void)load_port(M{{"port", "70000"}}); }
    catch (const DomainError& b) {
        auto* ce = dynamic_cast<const ConfigError*>(&b);
        h = (ce && ce->port() == 70000 && !ce->has_cause());
}assert(h);}
int main() {
    using M = std::map<std::string, std::string>;
    test_valid(); test_causes(); test_range();
    try { (void)load_port(M{{"port", "abc"}}); }
    catch (const ConfigError& e) {
        std::cout << e.what() << " | " << e.cause_msg() << "\n";}
    try { (void)load_port(M{{"port", "65536"}}); }
    catch (const ConfigError& e) {
        std::cout << e.what() << " | cause=" << e.has_cause();}}