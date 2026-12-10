#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class TextFormatter {
public:
    virtual ~TextFormatter() = default;

    virtual std::string format(const std::string& s) const = 0;

    static std::string doc() {
        return "Abstract base class for text transformation stages.";
    }
};

class UpperFormatter : public TextFormatter {
public:
    std::string format(const std::string& s) const override {
        std::string result = s;
        for (unsigned char& ch : result) {
            ch = static_cast<unsigned char>(std::toupper(ch));
        }
        return result;
    }

    static std::string doc() {
        return "Converts ASCII characters in text to uppercase.";
    }
};

class ReverseFormatter : public TextFormatter {
public:
    std::string format(const std::string& s) const override {
        std::string result = s;
        std::reverse(result.begin(), result.end());
        return result;
    }

    static std::string doc() {
        return "Reverses the order of characters in text.";
    }
};

class TrimFormatter : public TextFormatter {
public:
    std::string format(const std::string& s) const override {
        std::size_t start = 0;
        while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
            ++start;
        }
        std::size_t end = s.size();
        while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
            --end;
        }
        return s.substr(start, end - start);
    }

    static std::string doc() {
        return "Trims leading and trailing whitespace characters from text.";
    }
};

class CensorFormatter : public TextFormatter {
private:
    std::vector<std::string> forbidden_words_;

public:
    explicit CensorFormatter(std::vector<std::string> words)
        : forbidden_words_(std::move(words)) {}

    std::string format(const std::string& s) const override {
        std::string result = s;
        for (const auto& word : forbidden_words_) {
            if (word.empty()) {
                continue;
            }
            const std::string replacement(word.size(), '*');
            std::size_t pos = 0;
            while ((pos = result.find(word, pos)) != std::string::npos) {
                result.replace(pos, word.size(), replacement);
                pos += replacement.size();
            }
        }
        return result;
    }

    static std::string doc() {
        return "Replaces occurrences of forbidden words with asterisks.";
    }
};

class Pipeline {
private:
    std::vector<const TextFormatter*> steps_;

public:
    explicit Pipeline(std::vector<const TextFormatter*> steps = {})
        : steps_(std::move(steps)) {}

    void add_step(const TextFormatter* step) {
        if (step != nullptr) {
            steps_.push_back(step);
        }
    }

    std::string run(const std::string& text) const {
        std::string current = text;
        for (const TextFormatter* step : steps_) {
            if (step != nullptr) {
                current = step->format(current);
            }
        }
        return current;
    }

    static std::string doc() {
        return "Sequentially applies a list of TextFormatter stages to input text.";
    }
};

static void test_individual_formatters() {
    const UpperFormatter upper;
    const ReverseFormatter reverse;
    const TrimFormatter trim;
    const CensorFormatter censor({"bad", "spam"});

    assert(upper.format("abc12") == "ABC12");
    assert(reverse.format("abcd") == "dcba");
    assert(trim.format("  \t hello world \n ") == "hello world");
    assert(censor.format("this bad spam message") == "this *** **** message");
}

static void test_pipeline_order_and_polymorphism() {
    std::vector<std::unique_ptr<TextFormatter>> owned;
    owned.push_back(std::make_unique<TrimFormatter>());
    owned.push_back(std::make_unique<CensorFormatter>(std::vector<std::string>{"secret", "leak"}));
    owned.push_back(std::make_unique<UpperFormatter>());

    std::vector<const TextFormatter*> stages;
    stages.reserve(owned.size());
    for (const auto& item : owned) {
        stages.push_back(item.get());
    }

    const Pipeline pipeline(stages);
    assert(pipeline.run("   hide secret and leak now   ") == "HIDE ****** AND **** NOW");
}

static void test_empty_pipeline_and_docstrings() {
    const Pipeline empty_pipeline;
    assert(empty_pipeline.run("unchanged") == "unchanged");

    assert(!TextFormatter::doc().empty());
    assert(!UpperFormatter::doc().empty());
    assert(!ReverseFormatter::doc().empty());
    assert(!TrimFormatter::doc().empty());
    assert(!CensorFormatter::doc().empty());
    assert(!Pipeline::doc().empty());
}

int main() {
    test_individual_formatters();
    test_pipeline_order_and_polymorphism();
    test_empty_pipeline_and_docstrings();

    const TrimFormatter trim;
    const CensorFormatter censor({"bug", "error"});
    const UpperFormatter upper;
    const ReverseFormatter reverse;

    std::vector<const TextFormatter*> demo_steps{&trim, &censor, &upper};
    const Pipeline demo_pipeline(demo_steps);
    std::cout << demo_pipeline.run("  fix critical error and bug  ") << "\n";
    std::cout << reverse.format("pipeline") << "\n";

    return 0;
}