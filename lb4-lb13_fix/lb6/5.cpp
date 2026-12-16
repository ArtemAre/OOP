#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
using namespace std;

class TextFormatter {
public:
    virtual ~TextFormatter() = default;
    virtual string format(const string& s) const = 0;
    static string doc() { return "Base text formatter."; }
};
class UpperFormatter : public TextFormatter {
public:
    string format(const string& s) const override {
        string out = s;
        for (auto& ch : out) ch = static_cast<unsigned char>(toupper(ch));
        return out;
    }
    static string doc() { return "Uppercase ASCII formatter."; }
};
class ReverseFormatter : public TextFormatter {
public:
    string format(const string& s) const override {
        string out = s; reverse(out.begin(), out.end()); return out;
    }
    static string doc() { return "Reverse characters formatter."; }
};
class TrimFormatter : public TextFormatter {
public:
    string format(const string& s) const override {
        size_t l = 0, r = s.size();
        while (l < r && isspace(static_cast<unsigned char>(s[l]))) ++l;
        while (r > l && isspace(static_cast<unsigned char>(s[r - 1]))) --r;
        return s.substr(l, r - l);
    }
    static string doc() { return "Trim whitespace formatter."; }
};
class CensorFormatter : public TextFormatter {
    vector<string> words_;
public:
    explicit CensorFormatter(vector<string> words) : words_(move(words)) {}
    string format(const string& s) const override {
        string out = s;
        for (const auto& w : words_) {
            if (w.empty()) continue;
            const string stars(w.size(), '*');
            for (size_t p = 0; (p = out.find(w, p)) != string::npos; p += stars.size())
                out.replace(p, w.size(), stars);
        }
        return out;
    }
    static string doc() { return "Censor forbidden words."; }
};
class Pipeline {
    vector<const TextFormatter*> steps_;
public:
    explicit Pipeline(vector<const TextFormatter*> steps = {})
        : steps_(move(steps)) {}
    void add_step(const TextFormatter* s) { if (s) steps_.push_back(s); }
    string run(const string& text) const {
        string cur = text;
        for (const TextFormatter* s : steps_) if (s) cur = s->format(cur);
        return cur;
    }
    static string doc() { return "Sequential formatter pipeline."; }
};
static void test_fmt_and_pipe() {
    const UpperFormatter up; const ReverseFormatter rv; const TrimFormatter tr;
    const CensorFormatter cn({"bad", "spam"});
    assert(up.format("abc12") == "ABC12" && rv.format("abcd") == "dcba");
    assert(tr.format("  \t hello world \n ") == "hello world");
    assert(cn.format("this bad spam message") == "this *** **** message");
    vector<unique_ptr<TextFormatter>> own;
    own.push_back(make_unique<TrimFormatter>());
    own.push_back(make_unique<CensorFormatter>(vector<string>{"secret", "leak"}));
    own.push_back(make_unique<UpperFormatter>());
    vector<const TextFormatter*> stg;
    for (const auto& it : own) stg.push_back(it.get());
    assert(Pipeline(stg).run("   hide secret and leak now   ") ==
           "HIDE ****** AND **** NOW");
}
static void test_pipe_empty_and_docs() {
    assert(Pipeline().run("unchanged") == "unchanged");
    assert(!TextFormatter::doc().empty() && !UpperFormatter::doc().empty());
    assert(!ReverseFormatter::doc().empty() && !TrimFormatter::doc().empty());
    assert(!CensorFormatter::doc().empty() && !Pipeline::doc().empty());}
int main() {
    test_fmt_and_pipe(); test_pipe_empty_and_docs();
    const TrimFormatter tr; const CensorFormatter cn({"bug", "error"});
    const UpperFormatter up; const ReverseFormatter rv;
    const Pipeline pipe({&tr, &cn, &up});
    cout << pipe.run("  fix critical error and bug  ") << "\n";
    cout << rv.format("pipeline") << "\n";
    return 0;}