#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class Resource {
    std::string n_;
    std::vector<std::string>* log_;
    bool open_ = false;
public:
    Resource(std::string n, std::vector<std::string>* l)
        : n_(std::move(n)), log_(l) {}
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    void enter() {
        open_ = true;
        if (log_) log_->push_back("in:" + n_);
    }
    void exit() {
        if (!open_) return;
        open_ = false;
        if (log_) log_->push_back("out:" + n_);
    }
    ~Resource() { exit(); }
};
class CtxGuard {
    Resource r_;
public:
    CtxGuard(std::string n, std::vector<std::string>& l)
        : r_(std::move(n), &l) { r_.enter(); }
    CtxGuard(const CtxGuard&) = delete;
    CtxGuard& operator=(const CtxGuard&) = delete;
    template <typename Fn> void use(Fn&& fn) { fn(r_); r_.exit(); }
};
static CtxGuard opened(std::string n, std::vector<std::string>& l) {
    return CtxGuard(std::move(n), l);
}
static void test_nested_order() {
    std::vector<std::string> log;
    {
        auto a = opened("outer", log);
        a.use([&](Resource&) {
            auto b = opened("inner", log);
            b.use([&](Resource&) { log.push_back("work"); });
        });
    }
    assert(log.size() == 5 && log[0] == "in:outer");
    assert(log[1] == "in:inner" && log[2] == "work");
    assert(log[3] == "out:inner" && log[4] == "out:outer");
}
static void test_error_closes() {
    std::vector<std::string> log;
    bool caught = false;
    try {
        auto r1 = opened("db", log);
        r1.use([&](Resource&) {
            auto r2 = opened("tx", log);
            r2.use([&](Resource&) { throw std::runtime_error("boom"); });
        });
    } catch (const std::runtime_error&) { caught = true; }
    assert(caught && log.size() == 4);
    assert(log[2] == "out:tx" && log[3] == "out:db");
}
int main() {
    test_nested_order();
    test_error_closes();
    std::vector<std::string> trace;
    try {
        auto g1 = opened("file", trace);
        g1.use([&](Resource&) {
            auto g2 = opened("buf", trace);
            g2.use([&](Resource&) { throw std::runtime_error("io_err"); });
        });
    } catch (const std::runtime_error& e) {
        std::cout << "Err: " << e.what() << "\n";
    }
    for (const auto& s : trace) std::cout << s << " ";
    std::cout << "\n";
    return 0;
}