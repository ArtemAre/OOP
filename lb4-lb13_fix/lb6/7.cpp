#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;
static void chk_nonempty(const string& v, const char* m) {
    if (v.empty()) throw invalid_argument(m);}
class Media {
    string title_;int dur_;public:
    Media(string t, int d) : title_(move(t)), dur_(d) {
        chk_nonempty(title_, "Empty title");
        if (dur_ < 0) throw invalid_argument("Negative duration");}
    virtual ~Media() = default;
    const string& title() const { return title_; }
    int duration() const { return dur_; }
    virtual string play() const = 0;
    static string doc() { return "Abstract base media class."; }
};class Song : public Media {
    string artist_;public:
    Song(string t, int d, string a) : Media(move(t), d), artist_(move(a)) {
        chk_nonempty(artist_, "Empty artist");
    }
    const string& artist() const { return artist_; }
    string play() const override {
        return "Playing song: " + title() + " - " + artist_ +
               " (" + to_string(duration()) + "s)";
    }
    static string doc() { return "Song media subclass."; }};
class Podcast : public Media {
    int ep_;public:
    Podcast(string t, int d, int ep) : Media(move(t), d), ep_(ep) {
        if (ep_ <= 0) throw invalid_argument("Non-positive episode");
    }
    int episode() const { return ep_; }
    string play() const override {
        return "Playing podcast: " + title() + " [ep. " + to_string(ep_) +
               "] (" + to_string(duration()) + "s)";}
    static string doc() { return "Podcast media subclass."; }};
class Video : public Media {string res_;
public:
    Video(string t, int d, string r) : Media(move(t), d), res_(move(r)) {
        chk_nonempty(res_, "Empty resolution");}
    const string& resolution() const { return res_; }
    string play() const override {
        return "Playing video: " + title() + " [" + res_ +
               "] (" + to_string(duration()) + "s)";}
    static string doc() { return "Video media subclass."; }};
class MediaQueue {vector<const Media*> items_;
public:MediaQueue() = default;
    void add(const Media* m) {
        if (!m) throw invalid_argument("Null media");
        items_.push_back(m);}
    size_t size() const { return items_.size(); }
    int total_duration() const {
        int sum = 0; for (const Media* m : items_) sum += m->duration();
        return sum;
    }
    vector<string> play_all() const {
        vector<string> out;
        for (const Media* m : items_) out.push_back(m->play());
        return out;}
    static string doc() { return "Queue of Media items."; }};
static void test_media_and_queue() {
    const Song s("Mirrors", 215, "Demo");
    const Podcast p("Science Talk", 1800, 14);
    const Video v("Lecture 01", 2700, "1080p");
    MediaQueue q; q.add(&s); q.add(&p); q.add(&v);
    assert(q.size() == 3 && q.total_duration() == 4715);
    const auto pl = q.play_all();
    assert(pl.size() == 3 && pl[0] == "Playing song: Mirrors - Demo (215s)");
    assert(pl[1] == "Playing podcast: Science Talk [ep. 14] (1800s)");
    assert(pl[2] == "Playing video: Lecture 01 [1080p] (2700s)");
    vector<unique_ptr<Media>> own;
    own.push_back(make_unique<Song>("Track A", 120, "Artist A"));
    own.push_back(make_unique<Video>("Clip B", 60, "4K"));
    MediaQueue q2;
    for (const auto& it : own) q2.add(it.get());
    assert(q2.total_duration() == 180 && q2.play_all().size() == 2);}
static void test_media_err_and_docs() {
    bool e1 = false, e2 = false;
    try { Song b("Bad", -10, "Artist"); (void)b; } catch (...) { e1 = true; }
    try { MediaQueue q; q.add(nullptr); } catch (...) { e2 = true; }
    assert(e1 && e2 && !Media::doc().empty() && !Song::doc().empty());
    assert(!Podcast::doc().empty() && !Video::doc().empty());
    assert(!MediaQueue::doc().empty());
}
int main() {
    test_media_and_queue(); test_media_err_and_docs();
    const Song s("Evening Track", 190, "Composer");
    const Podcast p("History & Biology", 1200, 8);
    const Video v("Systems Demo", 900, "1440p");
    MediaQueue dq; dq.add(&s); dq.add(&p); dq.add(&v);
    cout << "Total duration: " << dq.total_duration() << "s\n";
    for (const auto& line : dq.play_all()) cout << line << "\n";
    return 0;
}