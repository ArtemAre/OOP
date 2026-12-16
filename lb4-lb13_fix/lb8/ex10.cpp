#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class Song {
    std::string t_, a_; int sec_;
public:
    Song(std::string t, std::string a, int s)
        : t_(std::move(t)), a_(std::move(a)), sec_(s) {
        if (t_.empty() || a_.empty() || sec_ <= 0)
            throw std::invalid_argument("Bad song");
    }
    const std::string& title() const { return t_; }
    const std::string& artist() const { return a_; }
    int sec() const { return sec_; }
    void set_title(std::string t) {
        if (t.empty()) throw std::invalid_argument("Empty title");
        t_ = std::move(t);
    }
    auto clone() const { return std::make_shared<Song>(t_, a_, sec_); }
    static std::string doc() { return "Song via агрегація."; }
};
class Playlist {
    std::string n_;
    std::vector<std::shared_ptr<Song>> tr_;
public:
    explicit Playlist(std::string n) : n_(std::move(n)) {
        if (n_.empty()) throw std::invalid_argument("Empty list");
    }
    const std::string& name() const { return n_; }
    std::size_t size() const { return tr_.size(); }
    void add(const std::shared_ptr<Song>& s) {
        if (!s) throw std::invalid_argument("Null song");
        tr_.push_back(s);
    }
    auto track(std::size_t i) const { return tr_.at(i); }
    Playlist shallow_copy() const {
        Playlist cp(n_ + " (Shallow)");
        cp.tr_ = tr_;
        return cp;
    }
    Playlist deep_copy() const {
        Playlist cp(n_ + " (Deep)");
        cp.tr_.reserve(tr_.size());
        for (const auto& s : tr_) cp.tr_.push_back(s->clone());
        return cp;
    }
    static std::string doc() { return "Playlist via агрегація."; }
};
static void test_agg() {
    assert(Song::doc().find("агрегація") != std::string::npos);
    assert(Playlist::doc().find("агрегація") != std::string::npos);
    Playlist pl("Mix");
    pl.add(std::make_shared<Song>("Mirrors", "Artist", 215));
    pl.add(std::make_shared<Song>("Song 2", "ABBA", 295));
    assert(pl.size() == 2 && pl.track(1)->artist() == "ABBA");
}
static void test_shallow() {
    Playlist orig("Orig");
    auto s = std::make_shared<Song>("Old", "A", 180);
    orig.add(s);
    auto sh = orig.shallow_copy();
    assert(sh.track(0).get() == orig.track(0).get());
    sh.track(0)->set_title("New");
    assert(orig.track(0)->title() == "New" && s->title() == "New");
}
static void test_deep_err() {
    Playlist orig("Orig");
    orig.add(std::make_shared<Song>("Steady", "B", 240));
    auto dp = orig.deep_copy();
    assert(dp.track(0).get() != orig.track(0).get());
    dp.track(0)->set_title("Edited");
    assert(orig.track(0)->title() == "Steady");
    bool err = false;
    try { dp.track(0)->set_title(""); }
    catch (const std::invalid_argument&) { err = true; }
    assert(err);
}
int main() {
    test_agg(); test_shallow(); test_deep_err();
    Playlist base("Road");
    base.add(std::make_shared<Song>("One", "Band", 200));
    base.add(std::make_shared<Song>("Two", "Duo", 190));
    auto sh = base.shallow_copy(); sh.track(0)->set_title("One Edit");
    auto dp = base.deep_copy(); dp.track(1)->set_title("Two Edit");
    std::cout << base.track(0)->title() << " | "
              << base.track(1)->title() << " | "
              << dp.track(1)->title() << "\n";
    return 0;
}