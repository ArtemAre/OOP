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

    virtual void send(const std::string& recipient, const std::string& message) = 0;

    static std::string doc() {
        return "Abstract transport interface (агрегація / dependency injection) defining send(recipient, message).";
    }
};

class SmtpTransport : public Transport {
private:
    std::string host_;
    int port_;
    std::vector<std::string> dispatched_log_;

public:
    SmtpTransport(std::string host, int port) : host_(std::move(host)), port_(port) {
        if (host_.empty()) {
            throw std::invalid_argument("SMTP host cannot be empty");
        }
        if (port_ <= 0 || port_ > 65535) {
            throw std::invalid_argument("SMTP port must be in range 1..65535");
        }
    }

    const std::string& host() const {
        return host_;
    }

    int port() const {
        return port_;
    }

    void send(const std::string& recipient, const std::string& message) override {
        if (recipient.empty()) {
            throw std::invalid_argument("Recipient cannot be empty");
        }
        if (message.empty()) {
            throw std::invalid_argument("Message cannot be empty");
        }
        dispatched_log_.push_back(
            "SMTP[" + host_ + ":" + std::to_string(port_) + "] -> " + recipient + ": " + message
        );
    }

    std::size_t dispatched_count() const {
        return dispatched_log_.size();
    }

    static std::string doc() {
        return "SMTP transport implementation injected via агрегація; records dispatched SMTP envelopes.";
    }
};

class FakeTransport : public Transport {
public:
    struct SentMessage {
        std::string recipient;
        std::string message;
    };

private:
    std::vector<SentMessage> sent_;

public:
    FakeTransport() = default;

    void send(const std::string& recipient, const std::string& message) override {
        if (recipient.empty()) {
            throw std::invalid_argument("Recipient cannot be empty");
        }
        if (message.empty()) {
            throw std::invalid_argument("Message cannot be empty");
        }
        sent_.push_back(SentMessage{recipient, message});
    }

    std::size_t count() const {
        return sent_.size();
    }

    const SentMessage& at(std::size_t index) const {
        return sent_.at(index);
    }

    std::vector<SentMessage> messages() const {
        return sent_;
    }

    static std::string doc() {
        return "Test double transport implementation injected via агрегація; captures sent messages in memory.";
    }
};

class Notifier {
private:
    std::shared_ptr<Transport> transport_;

public:
    explicit Notifier(std::shared_ptr<Transport> transport)
        : transport_(std::move(transport)) {
        if (!transport_) {
            throw std::invalid_argument("Notifier transport cannot be null");
        }
    }

    void notify(const std::string& recipient, const std::string& message) {
        transport_->send(recipient, message);
    }

    static std::string doc() {
        return "Notifier receives an external Transport via агрегація (dependency injection) and delegates delivery to it.";
    }
};

static void test_transport_interface_and_docstrings() {
    static_assert(std::is_abstract_v<Transport>);
    static_assert(!std::is_constructible_v<Transport>);
    static_assert(std::is_base_of_v<Transport, SmtpTransport>);
    static_assert(std::is_base_of_v<Transport, FakeTransport>);

    assert(Transport::doc().find("агрегація") != std::string::npos);
    assert(SmtpTransport::doc().find("агрегація") != std::string::npos);
    assert(FakeTransport::doc().find("агрегація") != std::string::npos);
    assert(Notifier::doc().find("агрегація") != std::string::npos);
}

static void test_notifier_delivers_to_fake_transport() {
    auto fake = std::make_shared<FakeTransport>();
    Notifier notifier(fake);

    notifier.notify("user@example.com", "Build succeeded");
    notifier.notify("admin@example.com", "Disk usage at 72%");

    assert(fake->count() == 2);
    assert(fake->at(0).recipient == "user@example.com");
    assert(fake->at(0).message == "Build succeeded");
    assert(fake->at(1).recipient == "admin@example.com");
    assert(fake->at(1).message == "Disk usage at 72%");

    auto copy_of_messages = fake->messages();
    copy_of_messages[0].message = "Tampered";
    assert(fake->at(0).message == "Build succeeded");
}

static void test_smtp_and_null_transport_validation() {
    auto smtp = std::make_shared<SmtpTransport>("smtp.local", 587);
    Notifier smtp_notifier(smtp);
    smtp_notifier.notify("ops@local", "Service restarted");
    assert(smtp->dispatched_count() == 1);

    bool null_threw = false;
    try {
        Notifier bad(nullptr);
        (void)bad;
    } catch (const std::invalid_argument&) {
        null_threw = true;
    }
    assert(null_threw);

    auto fake = std::make_shared<FakeTransport>();
    Notifier valid_notifier(fake);
    bool empty_msg_threw = false;
    try {
        valid_notifier.notify("dev@local", "");
    } catch (const std::invalid_argument&) {
        empty_msg_threw = true;
    }
    assert(empty_msg_threw);
    assert(fake->count() == 0);
}

int main() {
    test_transport_interface_and_docstrings();
    test_notifier_delivers_to_fake_transport();
    test_smtp_and_null_transport_validation();

    auto fake_out = std::make_shared<FakeTransport>();
    Notifier alert_service(fake_out);
    alert_service.notify("student@uman.edu", "Lab 8.7 ready");

    std::cout << "FakeTransport captured messages: " << fake_out->count() << "\n";
    std::cout << "First message -> to: " << fake_out->at(0).recipient
              << ", body: " << fake_out->at(0).message << "\n";

    return 0;
}