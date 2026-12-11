#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

class SequenceBase {
protected:
    SequenceBase() = default;

public:
    virtual ~SequenceBase() = default;

    virtual std::size_t size() const = 0;

    virtual int at(std::size_t index) const = 0;

    static std::string doc() {
        return "Abstract sequence interface requiring size() and at(index).";
    }
};

template <typename Derived>
class SequenceMixin : public SequenceBase {
public:
    class Iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = int;
        using difference_type = std::ptrdiff_t;
        using pointer = const int*;
        using reference = int;

    private:
        const Derived* seq_ = nullptr;
        std::size_t pos_ = 0;

    public:
        Iterator() = default;
        Iterator(const Derived* seq, std::size_t pos) : seq_(seq), pos_(pos) {}

        reference operator*() const {
            return (*seq_)[pos_];
        }

        Iterator& operator++() {
            ++pos_;
            return *this;
        }

        Iterator operator++(int) {
            Iterator copy = *this;
            ++pos_;
            return copy;
        }

        Iterator& operator--() {
            --pos_;
            return *this;
        }

        Iterator operator--(int) {
            Iterator copy = *this;
            --pos_;
            return copy;
        }

        Iterator& operator+=(difference_type n) {
            pos_ = static_cast<std::size_t>(static_cast<difference_type>(pos_) + n);
            return *this;
        }

        Iterator& operator-=(difference_type n) {
            pos_ = static_cast<std::size_t>(static_cast<difference_type>(pos_) - n);
            return *this;
        }

        Iterator operator+(difference_type n) const {
            Iterator copy = *this;
            copy += n;
            return copy;
        }

        Iterator operator-(difference_type n) const {
            Iterator copy = *this;
            copy -= n;
            return copy;
        }

        difference_type operator-(const Iterator& other) const {
            return static_cast<difference_type>(pos_) - static_cast<difference_type>(other.pos_);
        }

        reference operator[](difference_type n) const {
            return (*seq_)[static_cast<std::size_t>(static_cast<difference_type>(pos_) + n)];
        }

        bool operator==(const Iterator& other) const {
            return seq_ == other.seq_ && pos_ == other.pos_;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }

        bool operator<(const Iterator& other) const {
            return pos_ < other.pos_;
        }

        bool operator<=(const Iterator& other) const {
            return pos_ <= other.pos_;
        }

        bool operator>(const Iterator& other) const {
            return pos_ > other.pos_;
        }

        bool operator>=(const Iterator& other) const {
            return pos_ >= other.pos_;
        }
    };

    std::size_t len() const {
        return static_cast<const Derived*>(this)->size();
    }

    int operator[](std::size_t index) const {
        return static_cast<const Derived*>(this)->at(index);
    }

    Iterator begin() const {
        return Iterator(static_cast<const Derived*>(this), 0);
    }

    Iterator end() const {
        return Iterator(static_cast<const Derived*>(this), len());
    }

    bool contains(int value) const {
        return std::find(begin(), end(), value) != end();
    }

    std::size_t index(int value) const {
        const auto it = std::find(begin(), end(), value);
        if (it == end()) {
            throw std::out_of_range("Value not found in sequence: " + std::to_string(value));
        }
        return static_cast<std::size_t>(std::distance(begin(), it));
    }

    std::size_t count(int value) const {
        return static_cast<std::size_t>(std::count(begin(), end(), value));
    }

    static std::string doc() {
        return "Sequence mixin providing iteration, contains(), index(), and count() from size() and operator[].";
    }
};

class Countdown : public SequenceMixin<Countdown> {
private:
    int start_;

public:
    explicit Countdown(int start) : start_(start) {
        if (start_ < 0) {
            throw std::invalid_argument("Countdown start must be non-negative");
        }
    }

    std::size_t size() const override {
        return static_cast<std::size_t>(start_) + 1;
    }

    int at(std::size_t idx) const override {
        if (idx >= size()) {
            throw std::out_of_range("Countdown index out of range");
        }
        return start_ - static_cast<int>(idx);
    }

    static std::string doc() {
        return "Sequence yielding values from n down to 0 based solely on size() and at().";
    }
};

class StepSequence : public SequenceMixin<StepSequence> {
private:
    std::vector<int> values_;

public:
    explicit StepSequence(std::vector<int> values) : values_(std::move(values)) {}

    std::size_t size() const override {
        return values_.size();
    }

    int at(std::size_t idx) const override {
        return values_.at(idx);
    }

    static std::string doc() {
        return "Alternative sequence implementation backed by an explicit vector of integers.";
    }
};

static void test_sequence_abstract_and_docstrings() {
    static_assert(std::is_abstract_v<SequenceBase>);
    static_assert(!std::is_constructible_v<SequenceBase>);
    assert(!SequenceBase::doc().empty());
    assert(!SequenceMixin<Countdown>::doc().empty());
    assert(!Countdown::doc().empty());
    assert(!StepSequence::doc().empty());
}

static void test_countdown_iteration_search_and_count() {
    const Countdown cd(4);
    assert(cd.len() == 5);
    assert(cd[0] == 4);
    assert(cd[4] == 0);

    std::vector<int> collected;
    for (int x : cd) {
        collected.push_back(x);
    }
    assert((collected == std::vector<int>{4, 3, 2, 1, 0}));

    assert(cd.contains(2));
    assert(!cd.contains(5));
    assert(cd.index(3) == 1);
    assert(cd.index(0) == 4);
    assert(cd.count(2) == 1);
    assert(cd.count(99) == 0);
}

static void test_errors_and_alternative_sequence() {
    const Countdown cd(3);
    bool missing_idx_threw = false;
    try {
        (void)cd.index(42);
    } catch (const std::out_of_range&) {
        missing_idx_threw = true;
    }
    assert(missing_idx_threw);

    bool range_threw = false;
    try {
        (void)cd[10];
    } catch (const std::out_of_range&) {
        range_threw = true;
    }
    assert(range_threw);

    const StepSequence alt({10, 20, 10, 30});
    assert(alt.contains(20));
    assert(alt.index(30) == 3);
    assert(alt.count(10) == 2);
}

int main() {
    test_sequence_abstract_and_docstrings();
    test_countdown_iteration_search_and_count();
    test_errors_and_alternative_sequence();

    const Countdown launch(5);
    std::cout << "Countdown(5) len=" << launch.len() << ": ";
    for (int v : launch) {
        std::cout << v << " ";
    }
    std::cout << "\n";
    std::cout << "contains(3)=" << launch.contains(3)
              << ", index(1)=" << launch.index(1)
              << ", count(0)=" << launch.count(0) << "\n";

    return 0;
}