#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Song {
private:
    std::string title_;
    std::string artist_;
    int duration_sec_;

public:
    Song(std::string title, std::string artist, int duration_sec)
        : title_(std::move(title)),
          artist_(std::move(artist)),
          duration_sec_(duration_sec) {
        if (title_.empty()) {
            throw std::invalid_argument("Song title cannot be empty");
        }
        if (artist_.empty()) {
            throw std::invalid_argument("Song artist cannot be empty");
        }
        if (duration_sec_ <= 0) {
            throw std::invalid_argument("Song duration must be positive");
        }
    }

    const std::string& title() const {
        return title_;
    }

    const std::string& artist() const {
        return artist_;
    }

    int duration_sec() const {
        return duration_sec_;
    }

    void set_title(std::string new_title) {
        if (new_title.empty()) {
            throw std::invalid_argument("Song title cannot be empty");
        }
        title_ = std::move(new_title);
    }

    std::shared_ptr<Song> clone() const {
        return std::make_shared<Song>(title_, artist_, duration_sec_);
    }

    static std::string doc() {
        return "Independent Song entity referenced by Playlist via агрегація; supports shallow sharing and deep cloning.";
    }
};

class Playlist {
private:
    std::string name_;
    std::vector<std::shared_ptr<Song>> tracks_;

public:
    explicit Playlist(std::string name) : name_(std::move(name)) {
        if (name_.empty()) {
            throw std::invalid_argument("Playlist name cannot be empty");
        }
    }

    const std::string& name() const {
        return name_;
    }

    std::size_t size() const {
        return tracks_.size();
    }

    void add_song(const std::shared_ptr<Song>& song) {
        if (!song) {
            throw std::invalid_argument("Cannot add null Song to Playlist");
        }
        tracks_.push_back(song);
    }

    std::shared_ptr<Song> track(std::size_t index) const {
        return tracks_.at(index);
    }

    Playlist shallow_copy() const {
        Playlist copy(name_ + " (Shallow)");
        copy.tracks_.reserve(tracks_.size());
        for (const auto& s : tracks_) {
            copy.tracks_.push_back(s);
        }
        return copy;
    }

    Playlist deep_copy() const {
        Playlist copy(name_ + " (Deep)");
        copy.tracks_.reserve(tracks_.size());
        for (const auto& s : tracks_) {
            copy.tracks_.push_back(s->clone());
        }
        return copy;
    }

    static std::string doc() {
        return "Playlist holds Song references via агрегація, providing shallow_copy() and deep_copy() without exposing internal vector mutation.";
    }
};

static void test_playlist_aggregation_and_docstrings() {
    assert(Song::doc().find("агрегація") != std::string::npos);
    assert(Playlist::doc().find("агрегація") != std::string::npos);

    Playlist pl("Evening Mix");
    auto s1 = std::make_shared<Song>("Mirrors (Demo)", "Сектор Газа", 215);
    auto s2 = std::make_shared<Song>("The Winner Takes It All", "ABBA", 295);

    pl.add_song(s1);
    pl.add_song(s2);

    assert(pl.size() == 2);
    assert(pl.track(0)->title() == "Mirrors (Demo)");
    assert(pl.track(1)->artist() == "ABBA");
}

static void test_shallow_copy_mutates_original_song() {
    Playlist original("Original");
    auto song = std::make_shared<Song>("Initial Title", "Artist A", 180);
    original.add_song(song);

    Playlist shallow = original.shallow_copy();
    assert(shallow.size() == 1);
    assert(shallow.track(0).get() == original.track(0).get());

    shallow.track(0)->set_title("Renamed In Shallow");
    assert(original.track(0)->title() == "Renamed In Shallow");
    assert(song->title() == "Renamed In Shallow");
}

static void test_deep_copy_does_not_mutate_original_song() {
    Playlist original("Original");
    original.add_song(std::make_shared<Song>("Steady Title", "Artist B", 240));

    Playlist deep = original.deep_copy();
    assert(deep.size() == 1);
    assert(deep.track(0).get() != original.track(0).get());

    deep.track(0)->set_title("Renamed In Deep");
    assert(deep.track(0)->title() == "Renamed In Deep");
    assert(original.track(0)->title() == "Steady Title");

    bool empty_title_threw = false;
    try {
        deep.track(0)->set_title("");
    } catch (const std::invalid_argument&) {
        empty_title_threw = true;
    }
    assert(empty_title_threw);
}

int main() {
    test_playlist_aggregation_and_docstrings();
    test_shallow_copy_mutates_original_song();
    test_deep_copy_does_not_mutate_original_song();

    Playlist base("Road Session");
    base.add_song(std::make_shared<Song>("Track One", "Synth Band", 200));
    base.add_song(std::make_shared<Song>("Track Two", "Acoustic Duo", 190));

    Playlist shallow_pl = base.shallow_copy();
    shallow_pl.track(0)->set_title("Track One (Shared Edit)");

    Playlist deep_pl = base.deep_copy();
    deep_pl.track(1)->set_title("Track Two (Isolated Edit)");

    std::cout << "Base track 0 after shallow edit: " << base.track(0)->title() << "\n";
    std::cout << "Base track 1 after deep edit:    " << base.track(1)->title() << "\n";
    std::cout << "Deep copy track 1 title:         " << deep_pl.track(1)->title() << "\n";

    return 0;
}