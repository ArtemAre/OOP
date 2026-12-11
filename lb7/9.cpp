#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class Plugin {
protected:
    Plugin() = default;

public:
    virtual ~Plugin() = default;

    virtual std::string name() const = 0;

    virtual std::string run(const std::string& data) const = 0;

    static std::string doc() {
        return "Abstract base class for plugins defining name() and run(data).";
    }
};

class TrimPlugin : public Plugin {
public:
    std::string name() const override {
        return "trim";
    }

    std::string run(const std::string& data) const override {
        const std::size_t first = data.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            return "";
        }
        const std::size_t last = data.find_last_not_of(" \t\r\n");
        return data.substr(first, last - first + 1);
    }

    static std::string doc() {
        return "Plugin that strips leading and trailing whitespace from text data.";
    }
};

class UpperPlugin : public Plugin {
public:
    std::string name() const override {
        return "upper";
    }

    std::string run(const std::string& data) const override {
        std::string result = data;
        for (char& ch : result) {
            if (ch >= 'a' && ch <= 'z') {
                ch = static_cast<char>(ch - 'a' + 'A');
            }
        }
        return result;
    }

    static std::string doc() {
        return "Plugin that converts ASCII lowercase letters to uppercase.";
    }
};

class PrefixPlugin : public Plugin {
private:
    std::string prefix_;

public:
    explicit PrefixPlugin(std::string prefix) : prefix_(std::move(prefix)) {
        if (prefix_.empty()) {
            throw std::invalid_argument("PrefixPlugin prefix cannot be empty");
        }
    }

    std::string name() const override {
        return "prefix";
    }

    std::string run(const std::string& data) const override {
        return prefix_ + data;
    }

    static std::string doc() {
        return "Plugin that prepends a configured prefix string to incoming data.";
    }
};

class UnrelatedTool {
public:
    std::string name() const {
        return "unrelated";
    }

    std::string run(const std::string& data) const {
        return data;
    }

    static std::string doc() {
        return "Sample class not inheriting from Plugin to test registration rejection.";
    }
};

class PluginManager {
private:
    using Factory = std::function<std::unique_ptr<Plugin>()>;
    std::vector<Factory> factories_;

public:
    PluginManager() = default;

    template <typename PluginClass, typename... Args>
    void register_plugin(Args&&... args) {
        if constexpr (!std::is_base_of_v<Plugin, PluginClass> ||
                      std::is_same_v<std::decay_t<PluginClass>, Plugin> ||
                      std::is_abstract_v<PluginClass>) {
            throw std::invalid_argument("register_plugin requires a concrete subclass of Plugin");
        } else {
            auto bound_args = std::make_tuple(std::forward<Args>(args)...);
            factories_.push_back([bound_args = std::move(bound_args)]() mutable -> std::unique_ptr<Plugin> {
                return std::apply([](auto&... unpacked) -> std::unique_ptr<Plugin> {
                    return std::make_unique<PluginClass>(unpacked...);
                }, bound_args);
            });
        }
    }

    std::size_t count() const {
        return factories_.size();
    }

    std::string run_all(const std::string& data) const {
        std::string current = data;
        for (const auto& make_plugin : factories_) {
            std::unique_ptr<Plugin> plugin = make_plugin();
            current = plugin->run(current);
        }
        return current;
    }

    static std::string doc() {
        return "Manages concrete Plugin subclasses and executes them sequentially on data.";
    }
};

static void test_plugin_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<Plugin>);
    static_assert(!std::is_constructible_v<Plugin>);
    static_assert(!std::is_base_of_v<Plugin, UnrelatedTool>);
    assert(!Plugin::doc().empty());
    assert(!TrimPlugin::doc().empty());
    assert(!UpperPlugin::doc().empty());
    assert(!PrefixPlugin::doc().empty());
    assert(!UnrelatedTool::doc().empty());
    assert(!PluginManager::doc().empty());
}

static void test_plugin_manager_pipeline() {
    PluginManager manager;
    manager.register_plugin<TrimPlugin>();
    manager.register_plugin<UpperPlugin>();
    manager.register_plugin<PrefixPlugin>(std::string("[LOG] "));

    assert(manager.count() == 3);
    const std::string result = manager.run_all("   hello world \n ");
    assert(result == "[LOG] HELLO WORLD");
}

static void test_rejects_non_plugin_and_abstract_plugin() {
    PluginManager manager;

    bool unrelated_threw = false;
    try {
        manager.register_plugin<UnrelatedTool>();
    } catch (const std::invalid_argument&) {
        unrelated_threw = true;
    }
    assert(unrelated_threw);

    bool abstract_threw = false;
    try {
        manager.register_plugin<Plugin>();
    } catch (const std::invalid_argument&) {
        abstract_threw = true;
    }
    assert(abstract_threw);

    assert(manager.count() == 0);
}

int main() {
    test_plugin_abstract_and_docstrings();
    test_plugin_manager_pipeline();
    test_rejects_non_plugin_and_abstract_plugin();

    PluginManager pipeline;
    pipeline.register_plugin<TrimPlugin>();
    pipeline.register_plugin<PrefixPlugin>(std::string("item: "));
    pipeline.register_plugin<UpperPlugin>();

    const std::string raw = "  kernel_module_v2  ";
    std::cout << "Input:  '" << raw << "'\n";
    std::cout << "Output: '" << pipeline.run_all(raw) << "'\n";

    return 0;
}