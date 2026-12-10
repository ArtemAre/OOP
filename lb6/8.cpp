#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

/**
 * Returns the docstring for largest().
 */
static std::string largest_doc() {
    return "Returns the largest element from a non-empty range using an optional key projection.";
}

/**
 * Returns the element with the largest key (or value when key is identity).
 */
template <typename T, typename Key>
static T largest_with_key(const std::vector<T>& items, Key key) {
    if (items.empty()) {
        throw std::invalid_argument("largest() requires a non-empty collection");
    }

    T best = items.front();
    auto best_key = key(best);

    for (std::size_t i = 1; i < items.size(); ++i) {
        auto current_key = key(items[i]);
        if (best_key < current_key) {
            best = items[i];
            best_key = std::move(current_key);
        }
    }

    return best;
}

/**
 * Returns the largest element from a non-empty vector using operator<.
 */
template <typename T>
static T largest(const std::vector<T>& items) {
    return largest_with_key(items, [](const T& x) -> const T& { return x; });
}

/**
 * Type-checked list container accepting only elements of type T.
 */
template <typename T>
class TypedList {
private:
    std::vector<T> items_;

public:
    /**
     * Constructs an empty TypedList for type T.
     */
    TypedList() = default;

    /**
     * Constructs a TypedList from initial elements of type T.
     */
    explicit TypedList(const std::vector<T>& initial) : items_(initial) {}

    /**
     * Appends an element if its type matches T; throws std::invalid_argument on mismatch.
     */
    template <typename U>
    void append(const U& value) {
        if constexpr (!std::is_same_v<std::decay_t<U>, T>) {
            throw std::invalid_argument(
                std::string("TypedList type mismatch: expected ") + typeid(T).name()
            );
        } else {
            items_.push_back(value);
        }
    }

    /**
     * Returns element at index.
     */
    const T& operator[](std::size_t index) const {
        return items_.at(index);
    }

    /**
     * Returns number of stored elements.
     */
    std::size_t size() const {
        return items_.size();
    }

    /**
     * Returns true if the list has no elements.
     */
    bool empty() const {
        return items_.empty();
    }

    /**
     * Returns underlying vector view.
     */
    const std::vector<T>& data() const {
        return items_;
    }

    /**
     * Returns the docstring for TypedList.
     */
    static std::string doc() {
        return "Generic list wrapper that enforces type T and throws on mismatched types.";
    }
};

/**
 * Custom comparable task item ordered by priority via operator<.
 */
class TaskItem {
private:
    std::string title_;
    int priority_;

public:
    /**
     * Constructs a TaskItem with title and priority.
     */
    TaskItem(std::string title, int priority)
        : title_(std::move(title)), priority_(priority) {
        if (title_.empty()) {
            throw std::invalid_argument("Task title cannot be empty");
        }
    }

    /**
     * Returns task title.
     */
    const std::string& title() const {
        return title_;
    }

    /**
     * Returns task priority.
     */
    int priority() const {
        return priority_;
    }

    /**
     * Strict less-than comparison based on task priority.
     */
    bool operator<(const TaskItem& other) const {
        return priority_ < other.priority_;
    }

    /**
     * Returns the docstring for TaskItem.
     */
    static std::string doc() {
        return "Custom item ordered by priority with operator<.";
    }
};

/**
 * Non-comparable note item used to demonstrate distinct types.
 */
class NoteItem {
private:
    std::string text_;

public:
    /**
     * Constructs a NoteItem with text.
     */
    explicit NoteItem(std::string text) : text_(std::move(text)) {
        if (text_.empty()) {
            throw std::invalid_argument("Note text cannot be empty");
        }
    }

    /**
     * Returns note text.
     */
    const std::string& text() const {
        return text_;
    }

    /**
     * Returns the docstring for NoteItem.
     */
    static std::string doc() {
        return "Note item class without operator<.";
    }
};

static void test_largest_types_and_key() {
    const std::vector<int> nums{4, 19, -2, 8};
    assert(largest(nums) == 19);

    const std::vector<std::string> words{"alpha", "omega", "beta"};
    assert(largest(words) == "omega");

    const std::vector<TaskItem> tasks{
        TaskItem("Parse AST", 2),
        TaskItem("Write tests", 5),
        TaskItem("Optimize loop", 3)
    };
    assert(largest(tasks).title() == "Write tests");
    assert(largest_with_key(tasks, [](const TaskItem& t) {
        return t.title().size();
    }).title() == "Optimize loop");
}

static void test_typed_list_validation() {
    TypedList<int> ints({10, 20});
    ints.append(30);
    assert(ints.size() == 3);
    assert(ints[2] == 30);

    bool wrong_type_threw = false;
    try {
        ints.append(std::string("not_an_int"));
    } catch (const std::invalid_argument&) {
        wrong_type_threw = true;
    }
    assert(wrong_type_threw);
}

static void test_empty_and_docstrings() {
    bool empty_threw = false;
    try {
        const std::vector<int> empty_vec;
        (void)largest(empty_vec);
    } catch (const std::invalid_argument&) {
        empty_threw = true;
    }
    assert(empty_threw);

    assert(!largest_doc().empty());
    assert(!TypedList<int>::doc().empty());
    assert(!TaskItem::doc().empty());
    assert(!NoteItem::doc().empty());
}

int main() {
    test_largest_types_and_key();
    test_typed_list_validation();
    test_empty_and_docstrings();

    TypedList<std::string> strings;
    strings.append(std::string("systems"));
    strings.append(std::string("kernel"));

    TypedList<TaskItem> tasks;
    tasks.append(TaskItem("Build module", 4));
    tasks.append(TaskItem("Benchmarks", 9));

    TypedList<NoteItem> notes;
    notes.append(NoteItem("Check edge cases"));

    std::cout << "Largest string: " << largest(strings.data()) << "\n";
    std::cout << "Top task: " << largest(tasks.data()).title()
              << " (priority=" << largest(tasks.data()).priority() << ")\n";
    std::cout << "Notes count: " << notes.size() << "\n";

    return 0;
}