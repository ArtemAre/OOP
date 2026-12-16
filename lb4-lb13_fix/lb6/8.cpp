#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>
using namespace std;

static string largest_doc() { return "Largest element with optional key."; }
template <typename T, typename Key>
static T largest_with_key(const vector<T>& items, Key key) {
    if (items.empty()) throw invalid_argument("Empty collection");
    T best = items.front();
    auto best_k = key(best);
    for (size_t i = 1; i < items.size(); ++i) {
        auto cur_k = key(items[i]);
        if (best_k < cur_k) { best = items[i]; best_k = move(cur_k); }
    }
    return best;
}
template <typename T>
static T largest(const vector<T>& items) {
    return largest_with_key(items, [](const T& x) -> const T& { return x; });
}
template <typename T>
class TypedList {
    vector<T> items_;
public:
    TypedList() = default;
    explicit TypedList(const vector<T>& initial) : items_(initial) {}
    template <typename U>
    void append(const U& val) {
        if constexpr (!is_same_v<decay_t<U>, T>) {
            throw invalid_argument(string("Type mismatch: expected ") + typeid(T).name());
        } else items_.push_back(val);
    }
    const T& operator[](size_t idx) const { return items_.at(idx); }
    size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
    const vector<T>& data() const { return items_; }
    static string doc() { return "Type-checked list for T."; }
};
class TaskItem {
    string title_;
    int prio_;
public:
    TaskItem(string title, int prio) : title_(move(title)), prio_(prio) {
        if (title_.empty()) throw invalid_argument("Empty title");
    }
    const string& title() const { return title_; }
    int priority() const { return prio_; }
    bool operator<(const TaskItem& o) const { return prio_ < o.prio_; }
    static string doc() { return "Task ordered by priority."; }
};
class NoteItem {
    string text_;
public:
    explicit NoteItem(string text) : text_(move(text)) {
        if (text_.empty()) throw invalid_argument("Empty text");
    }
    const string& text() const { return text_; }
    static string doc() { return "Note item without operator<."; }
};
static void test_typed_and_largest() {
    const vector<int> nums{4, 19, -2, 8};
    const vector<string> words{"alpha", "omega", "beta"};
    const vector<TaskItem> ts{
        TaskItem("Parse AST", 2), TaskItem("Write tests", 5), TaskItem("Optimize loop", 3)
    };
    assert(largest(nums) == 19 && largest(words) == "omega");
    assert(largest(ts).title() == "Write tests");
    assert(largest_with_key(ts, [](const TaskItem& t) { return t.title().size(); }).title() ==
           "Optimize loop");
    TypedList<int> ints({10, 20}); ints.append(30);
    assert(ints.size() == 3 && ints[2] == 30);
}
static void test_err_and_docs() {
    TypedList<int> ints({1}); bool e1 = false, e2 = false;
    try { ints.append(string("bad")); } catch (...) { e1 = true; }
    try { (void)largest(vector<int>{}); } catch (...) { e2 = true; }
    assert(e1 && e2 && !largest_doc().empty() && !TypedList<int>::doc().empty());
    assert(!TaskItem::doc().empty() && !NoteItem::doc().empty());
}
int main() {
    test_typed_and_largest(); test_err_and_docs();
    TypedList<string> strs; strs.append(string("systems")); strs.append(string("kernel"));
    TypedList<TaskItem> tsk; tsk.append(TaskItem("Build module", 4));
    tsk.append(TaskItem("Benchmarks", 9));
    TypedList<NoteItem> nts; nts.append(NoteItem("Check edge cases"));
    cout << "Largest string: " << largest(strs.data()) << "\n";
    cout << "Top task: " << largest(tsk.data()).title()
         << " (priority=" << largest(tsk.data()).priority() << ")\n";
    cout << "Notes count: " << nts.size() << "\n";
    return 0;
}