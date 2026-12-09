#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <string>

using namespace std;

class Config {
public:
    inline static map<string, string> defaults = {
        {"theme", "dark"},
        {"lang", "uk"},
        {"autosave", "true"}
    };

    Config(const map<string, string>& custom_settings = {})
        : settings(custom_settings) {}


    optional<string> get(const string& key) const {
        auto it = settings.find(key);
        if (it != settings.end()) {
            return it->second;
        }
        auto def_it = defaults.find(key);
        if (def_it != defaults.end()) {
            return def_it->second;
        }
        return nullopt;
    }

    void set(const string& key, const string& value) {
        settings[key] = value;
    }

  
    string get_or(const string& key, const string& fallback = "none") const {
        auto val = get(key);
        return val.has_value() ? *val : fallback;
    }

    map<string, string> settings;
};

void demo() {
    Config c1({{"theme", "light"}});
    Config c2;
    Config c3({{"port", "8080"}});

    c1.set("lang", "en");
    c3.set("theme", "solarized");

    cout << "c1 -> theme: " << c1.get_or("theme")
         << ", lang: " << c1.get_or("lang")
         << ", autosave: " << c1.get_or("autosave") << "\n";

    cout << "c2 -> theme: " << c2.get_or("theme")
         << ", lang: " << c2.get_or("lang")
         << ", port: " << c2.get_or("port") << "\n";

    cout << "c3 -> theme: " << c3.get_or("theme")
         << ", port: " << c3.get_or("port")
         << ", autosave: " << c3.get_or("autosave") << "\n";
}

void run_tests() {
    Config first;
    Config second;

    assert(first.get_or("theme") == "dark");
    assert(second.get_or("theme") == "dark");

    first.set("theme", "light");
    first.set("timeout", "30");
    assert(first.get_or("theme") == "light");
    assert(first.get_or("timeout") == "30");
    assert(second.get_or("theme") == "dark");
    assert(!second.get("timeout").has_value());

    second.set("lang", "pl");
    assert(second.get_or("lang") == "pl");
    assert(first.get_or("lang") == "uk");
    assert(!first.get("unknown_key").has_value());
}

int main() {
    demo();
    run_tests();
    return 0;
}