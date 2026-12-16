#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
class Transport {
protected:
    Transport() = default;
public:
    virtual ~Transport() = default;
    virtual void send(const std::string& to, const std::string& msg) = 0;
    static std::string doc() { return "Transport via агрегація."; }
};
class SmtpTransport : public Transport {
    std::string host_; int port_; std::vector<std::string> log_;
public:
    SmtpTransport(std::string h, int p) : host_(std::move(h)), port_(p) {
        if (host_.empty() || p <= 0 || p > 65535)
            throw std::invalid_argument("Bad SMTP");
    }
    void send(const std::string& to, const std::string& msg) override {
        if (to.empty() || msg.empty())
            throw std::invalid_argument("Bad payload");
        log_.push_back(host_ + ":" + std::to_string(port_) + " " + to);
    }
    std::size_t count() const { return log_.size(); }
    static std::string doc() { return "SMTP via агрегація."; }
};
class FakeTransport : public Transport {
public:
    struct Msg { std::string to, body; };
private:
    std::vector<Msg> items_;
public:
    void send(const std::string& to, const std::string& msg) override {
        if (to.empty() || msg.empty())
            throw std::invalid_argument("Bad payload");
        items_.push_back(Msg{to, msg});
    }
    std::size_t count() const { return items_.size(); }
    const Msg& at(std::size_t i) const { return items_.at(i); }
    auto messages() const { return items_; }
    static std::string doc() { return "Fake via агрегація."; }
};
class Notifier {
    std::shared_ptr<Transport> tr_;
public:
    explicit Notifier(std::shared_ptr<Transport> t) : tr_(std::move(t)) {
        if (!tr_) throw std::invalid_argument("Null transport");
    }
    void notify(const std::string& to, const std::string& msg) {
        tr_->send(to, msg);
    }
    static std::string doc() { return "Notifier via агрегація."; }
};
static void test_iface() {
    static_assert(std::is_abstract_v<Transport>);
    assert(Transport::doc().find("агрегація") != std::string::npos);
    assert(SmtpTransport::doc().find("агрегація") != std::string::npos);
    assert(FakeTransport::doc().find("агрегація") != std::string::npos);
    assert(Notifier::doc().find("агрегація") != std::string::npos);
}
static void test_fake() {
    auto f = std::make_shared<FakeTransport>();
    Notifier n(f);
    n.notify("a@b.c", "OK");
    assert(f->count() == 1 && f->at(0).body == "OK");
    auto cp = f->messages(); cp[0].body = "X";
    assert(f->at(0).body == "OK");
}
static void test_smtp_err() {
    auto s = std::make_shared<SmtpTransport>("mail.local", 587);
    Notifier sn(s); sn.notify("ops@local", "Up");
    assert(s->count() == 1);
    bool e1 = false, e2 = false;
    try { Notifier bad(nullptr); (void)bad; }
    catch (const std::invalid_argument&) { e1 = true; }
    auto f = std::make_shared<FakeTransport>(); Notifier fn(f);
    try { fn.notify("x@y.z", ""); }
    catch (const std::invalid_argument&) { e2 = true; }
    assert(e1 && e2 && f->count() == 0);
}
int main() {
    test_iface(); test_fake(); test_smtp_err();
    auto out = std::make_shared<FakeTransport>();
    Notifier svc(out); svc.notify("user@uni.edu", "Lab 8.7 ready");
    std::cout << out->count() << " " << out->at(0).to << "\n";
    return 0;
}