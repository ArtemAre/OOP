#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Media {
private:
    std::string title_;
    int duration_sec_;

public:
    Media(std::string title, int duration_sec)
        : title_(std::move(title)), duration_sec_(duration_sec) {
        if (title_.empty()) {
            throw std::invalid_argument("Media title cannot be empty");
        }
        if (duration_sec_ < 0) {
            throw std::invalid_argument("Media duration cannot be negative");
        }
    }

    virtual ~Media() = default;

    const std::string& title() const {
        return title_;
    }

    int duration() const {
        return duration_sec_;
    }

    virtual std::string play() const = 0;

    static std::string doc() {
        return "Abstract base class for media items with title, duration(), and play().";
    }
};

class Song : public Media {
private:
    std::string artist_;

public:
    Song(std::string title, int duration_sec, std::string artist)
        : Media(std::move(title), duration_sec), artist_(std::move(artist)) {
        if (artist_.empty()) {
            throw std::invalid_argument("Artist cannot be empty");
        }
    }

    const std::string& artist() const {
        return artist_;
    }

    std::string play() const override {
        return "Playing song: " + title() + " - " + artist_ +
               " (" + std::to_string(duration()) + "s)";
    }

    static std::string doc() {
        return "Song subclass of Media with artist and playback description.";
    }
};

class Podcast : public Media {
private:
    int episode_;

public:
    Podcast(std::string title, int duration_sec, int episode)
        : Media(std::move(title), duration_sec), episode_(episode) {
        if (episode_ <= 0) {
            throw std::invalid_argument("Episode number must be positive");
        }
    }

    int episode() const {
        return episode_;
    }

    std::string play() const override {
        return "Playing podcast: " + title() + " [ep. " + std::to_string(episode_) +
               "] (" + std::to_string(duration()) + "s)";
    }

    static std::string doc() {
        return "Podcast subclass of Media with episode number and playback description.";
    }
};

class Video : public Media {
private:
    std::string resolution_;

public:
    Video(std::string title, int duration_sec, std::string resolution)
        : Media(std::move(title), duration_sec), resolution_(std::move(resolution)) {
        if (resolution_.empty()) {
            throw std::invalid_argument("Resolution cannot be empty");
        }
    }

    const std::string& resolution() const {
        return resolution_;
    }

    std::string play() const override {
        return "Playing video: " + title() + " [" + resolution_ +
               "] (" + std::to_string(duration()) + "s)";
    }

    static std::string doc() {
        return "Video subclass of Media with resolution and playback description.";
    }
};

class MediaQueue {
private:
    std::vector<const Media*> items_;

public:
    MediaQueue() = default;

    void add(const Media* media) {
        if (media == nullptr) {
            throw std::invalid_argument("Cannot add null media to MediaQueue");
        }
        items_.push_back(media);
    }

    std::size_t size() const {
        return items_.size();
    }

    int total_duration() const {
        int total = 0;
        for (const Media* item : items_) {
            total += item->duration();
        }
        return total;
    }

    std::vector<std::string> play_all() const {
        std::vector<std::string> log;
        log.reserve(items_.size());
        for (const Media* item : items_) {
            log.push_back(item->play());
        }
        return log;
    }

    static std::string doc() {
        return "Queue container for Media items supporting add(), total_duration(), and play_all().";
    }
};

static void test_media_and_queue() {
    const Song song("Mirrors", 215, "Demo");
    const Podcast podcast("Science Talk", 1800, 14);
    const Video video("Lecture 01", 2700, "1080p");

    assert(song.duration() == 215);
    assert(podcast.duration() == 1800);
    assert(video.duration() == 2700);

    MediaQueue queue;
    queue.add(&song);
    queue.add(&podcast);
    queue.add(&video);

    assert(queue.size() == 3);
    assert(queue.total_duration() == 4715);

    const std::vector<std::string> played = queue.play_all();
    assert(played.size() == 3);
    assert(played[0] == "Playing song: Mirrors - Demo (215s)");
    assert(played[1] == "Playing podcast: Science Talk [ep. 14] (1800s)");
    assert(played[2] == "Playing video: Lecture 01 [1080p] (2700s)");
}

static void test_polymorphic_pointers() {
    std::vector<std::unique_ptr<Media>> owned;
    owned.push_back(std::make_unique<Song>("Track A", 120, "Artist A"));
    owned.push_back(std::make_unique<Video>("Clip B", 60, "4K"));

    MediaQueue queue;
    for (const auto& item : owned) {
        queue.add(item.get());
    }

    assert(queue.total_duration() == 180);
    const auto played = queue.play_all();
    assert(played.size() == 2);
    assert(played[0] == "Playing song: Track A - Artist A (120s)");
    assert(played[1] == "Playing video: Clip B [4K] (60s)");
}

static void test_validation_and_docstrings() {
    bool bad_duration_threw = false;
    try {
        Song bad("Bad", -10, "Artist");
        (void)bad;
    } catch (const std::invalid_argument&) {
        bad_duration_threw = true;
    }
    assert(bad_duration_threw);

    bool null_add_threw = false;
    try {
        MediaQueue q;
        q.add(nullptr);
    } catch (const std::invalid_argument&) {
        null_add_threw = true;
    }
    assert(null_add_threw);

    assert(!Media::doc().empty());
    assert(!Song::doc().empty());
    assert(!Podcast::doc().empty());
    assert(!Video::doc().empty());
    assert(!MediaQueue::doc().empty());
}

int main() {
    test_media_and_queue();
    test_polymorphic_pointers();
    test_validation_and_docstrings();

    const Song s("Evening Track", 190, "Composer");
    const Podcast p("History & Biology", 1200, 8);
    const Video v("Systems Demo", 900, "1440p");

    MediaQueue demo_queue;
    demo_queue.add(&s);
    demo_queue.add(&p);
    demo_queue.add(&v);

    std::cout << "Total duration: " << demo_queue.total_duration() << "s\n";
    for (const std::string& line : demo_queue.play_all()) {
        std::cout << line << "\n";
    }

    return 0;
}