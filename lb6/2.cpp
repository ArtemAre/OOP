#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Notifier {
public:
    virtual ~Notifier() = default;

    virtual std::string send(const std::string& to, const std::string& text) const = 0;

    static std::string doc() {
        return "Abstract base class for notification delivery channels.";
    }
};

class EmailNotifier : public Notifier {
private:
    std::string sender_;

public:
    explicit EmailNotifier(std::string sender = "noreply@example.com")
        : sender_(std::move(sender)) {
        if (sender_.empty()) {
            throw std::invalid_argument("Sender cannot be empty");
        }
    }

    const std::string& sender() const {
        return sender_;
    }

    std::string send(const std::string& to, const std::string& text) const override {
        if (to.empty()) {
            throw std::invalid_argument("Recipient cannot be empty");
        }
        return "[Email from " + sender_ + " to " + to + "]: " + text;
    }

    static std::string doc() {
        return "Email notification channel delivering full message text.";
    }
};

class SmsNotifier : public Notifier {
private:
    static constexpr std::size_t kMaxLength = 20;

public:
    std::string send(const std::string& to, const std::string& text) const override {
        if (to.empty()) {
            throw std::invalid_argument("Recipient cannot be empty");
        }
        const std::string clipped =
            text.size() > kMaxLength ? text.substr(0, kMaxLength) : text;
        return "[SMS to " + to + "]: " + clipped;
    }

    static std::string doc() {
        return "SMS notification channel truncating message text to 20 characters.";
    }
};

class PushNotifier : public Notifier {
private:
    std::string app_name_;

public:
    explicit PushNotifier(std::string app_name = "App")
        : app_name_(std::move(app_name)) {
        if (app_name_.empty()) {
            throw std::invalid_argument("App name cannot be empty");
        }
    }

    const std::string& app_name() const {
        return app_name_;
    }

    std::string send(const std::string& to, const std::string& text) const override {
        if (to.empty()) {
            throw std::invalid_argument("Recipient cannot be empty");
        }
        return "[Push(" + app_name_ + ") -> " + to + "]: " + text;
    }

    static std::string doc() {
        return "Push notification channel delivering alerts via a target application.";
    }
};

static std::string broadcast_doc() {
    return "Sends a notification through all provided Notifier instances and returns delivered messages.";
}

static std::vector<std::string> broadcast(
    const std::vector<const Notifier*>& notifiers,
    const std::string& to,
    const std::string& text
) {
    std::vector<std::string> sent;
    sent.reserve(notifiers.size());
    for (const Notifier* notifier : notifiers) {
        if (notifier != nullptr) {
            sent.push_back(notifier->send(to, text));
        }
    }
    return sent;
}

static void test_sms_truncation_and_channels() {
    const EmailNotifier email("alerts@service.ua");
    const SmsNotifier sms;
    const PushNotifier push("CoreClient");

    const std::string long_text = "12345678901234567890_extra_tail";
    assert(email.send("user@mail.ua", long_text) ==
           "[Email from alerts@service.ua to user@mail.ua]: " + long_text);
    assert(sms.send("+380501234567", long_text) ==
           "[SMS to +380501234567]: 12345678901234567890");
    assert(push.send("device_42", "System ready") ==
           "[Push(CoreClient) -> device_42]: System ready");
}

static void test_broadcast_polymorphism() {
    const EmailNotifier email;
    const SmsNotifier sms;
    const PushNotifier push;

    const std::vector<const Notifier*> channels{&email, &sms, &push};
    const std::string msg = "Server maintenance in 5 minutes!";
    const std::vector<std::string> results = broadcast(channels, "admin", msg);

    assert(results.size() == 3);
    assert(results[0] == "[Email from noreply@example.com to admin]: " + msg);
    assert(results[1] == "[SMS to admin]: Server maintenance in");
    assert(results[2] == "[Push(App) -> admin]: " + msg);
}

static void test_validation_and_docstrings() {
    bool empty_to_threw = false;
    try {
        const SmsNotifier sms;
        (void)sms.send("", "Hello");
    } catch (const std::invalid_argument&) {
        empty_to_threw = true;
    }
    assert(empty_to_threw);

    assert(!Notifier::doc().empty());
    assert(!EmailNotifier::doc().empty());
    assert(!SmsNotifier::doc().empty());
    assert(!PushNotifier::doc().empty());
    assert(!broadcast_doc().empty());
}

int main() {
    test_sms_truncation_and_channels();
    test_broadcast_polymorphism();
    test_validation_and_docstrings();

    std::vector<std::unique_ptr<Notifier>> owned;
    owned.push_back(std::make_unique<EmailNotifier>("bot@domain.org"));
    owned.push_back(std::make_unique<SmsNotifier>());
    owned.push_back(std::make_unique<PushNotifier>("NotifierApp"));

    std::vector<const Notifier*> views;
    views.reserve(owned.size());
    for (const auto& item : owned) {
        views.push_back(item.get());
    }

    const auto sent_messages = broadcast(views, "user_01", "Build succeeded with zero warnings.");
    for (const auto& entry : sent_messages) {
        std::cout << entry << "\n";
    }

    return 0;
}