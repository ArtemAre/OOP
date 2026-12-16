#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;

static void chk_to(const string& to) {
    if (to.empty()) throw invalid_argument("Empty recipient");
}
class Notifier {
public:
    virtual ~Notifier() = default;
    virtual string send(const string& to, const string& text) const = 0;
    static string doc() { return "Base notification channel."; }
};
class EmailNotifier : public Notifier {
    string sender_;
public:
    explicit EmailNotifier(string sender = "noreply@example.com")
        : sender_(move(sender)) {
        if (sender_.empty()) throw invalid_argument("Empty sender");
    }
    const string& sender() const { return sender_; }
    string send(const string& to, const string& text) const override {
        chk_to(to);
        return "[Email from " + sender_ + " to " + to + "]: " + text;
    }
    static string doc() { return "Email notification channel."; }
};
class SmsNotifier : public Notifier {
    static constexpr size_t kMax = 20;
public:
    string send(const string& to, const string& text) const override {
        chk_to(to);
        const string clip = text.size() > kMax ? text.substr(0, kMax) : text;
        return "[SMS to " + to + "]: " + clip;
    }
    static string doc() { return "SMS channel (max 20 chars)."; }
};
class PushNotifier : public Notifier {
    string app_;
public:
    explicit PushNotifier(string app = "App") : app_(move(app)) {
        if (app_.empty()) throw invalid_argument("Empty app name");
    }
    const string& app_name() const { return app_; }
    string send(const string& to, const string& text) const override {
        chk_to(to);
        return "[Push(" + app_ + ") -> " + to + "]: " + text;
    }
    static string doc() { return "Push notification channel."; }
};
static string broadcast_doc() { return "Broadcast to all notifiers."; }
static vector<string> broadcast(
    const vector<const Notifier*>& ns, const string& to, const string& txt) {
    vector<string> sent;
    for (const Notifier* n : ns) if (n) sent.push_back(n->send(to, txt));
    return sent;
}
static void test_notifiers() {
    const EmailNotifier em("alerts@service.ua");
    const SmsNotifier sm; const PushNotifier ps("CoreClient");
    const string lng = "12345678901234567890_extra_tail";
    assert(em.send("u@m.ua", lng) == "[Email from alerts@service.ua to u@m.ua]: " + lng);
    assert(sm.send("+380501234567", lng) == "[SMS to +380501234567]: 12345678901234567890");
    assert(ps.send("dev_42", "System ready") == "[Push(CoreClient) -> dev_42]: System ready");
    const vector<const Notifier*> ch{&em, &sm, &ps};
    const string msg = "Server maintenance in 5 minutes!";
    const auto res = broadcast(ch, "admin", msg);
    assert(res.size() == 3 && res[0] == "[Email from alerts@service.ua to admin]: " + msg);
    assert(res[1] == "[SMS to admin]: Server maintenance in");
    assert(res[2] == "[Push(CoreClient) -> admin]: " + msg);
}
static void test_notif_err_and_docs() {
    bool err = false;
    try { const SmsNotifier s; (void)s.send("", "Hi"); } catch (...) { err = true; }
    assert(err && !Notifier::doc().empty() && !EmailNotifier::doc().empty());
    assert(!SmsNotifier::doc().empty() && !PushNotifier::doc().empty());
    assert(!broadcast_doc().empty());
}
int main() {
    test_notifiers(); test_notif_err_and_docs();
    vector<unique_ptr<Notifier>> owned;
    owned.push_back(make_unique<EmailNotifier>("bot@domain.org"));
    owned.push_back(make_unique<SmsNotifier>());
    owned.push_back(make_unique<PushNotifier>("NotifierApp"));
    vector<const Notifier*> views;
    for (const auto& it : owned) views.push_back(it.get());
    for (const auto& m : broadcast(views, "user_01", "Build ok.")) cout << m << "\n";
    return 0;
}