#include <cassert>
#include <iostream>
#include <optional>
#include <vector>

class IntStack {
public:
    IntStack() = default;

    void push(int x) {
        data_.push_back(x);
    }

    std::optional<int> pop() {
        if (data_.empty()) {
            return std::nullopt;
        }
        int top = data_.back();
        data_.pop_back();
        return top;
    }

    std::optional<int> peek() const {
        if (data_.empty()) {
            return std::nullopt;
        }
        return data_.back();
    }

    std::size_t size() const {
        return data_.size();
    }

    bool is_empty() const {
        return data_.empty();
    }

private:
    std::vector<int> data_;
};

void demo() {
    IntStack s1;
    IntStack s2;
    IntStack s3;

    s1.push(10);
    s1.push(20);
    s1.push(30);

    s2.push(5);

    s3.push(100);
    s3.push(200);
    auto popped_s3 = s3.pop();

    std::cout << "s1: size=" << s1.size()
              << " empty=" << s1.is_empty()
              << " peek=" << (s1.peek().has_value() ? std::to_string(*s1.peek()) : "None") << "\n";

    std::cout << "s2: size=" << s2.size()
              << " empty=" << s2.is_empty()
              << " peek=" << (s2.peek().has_value() ? std::to_string(*s2.peek()) : "None") << "\n";

    std::cout << "s3: size=" << s3.size()
              << " empty=" << s3.is_empty()
              << " popped=" << (popped_s3.has_value() ? std::to_string(*popped_s3) : "None")
              << " peek=" << (s3.peek().has_value() ? std::to_string(*s3.peek()) : "None") << "\n";
}

void run_tests() {
    IntStack st;
    assert(st.is_empty());
    assert(st.size() == 0);
    assert(!st.peek().has_value());
    assert(!st.pop().has_value());

    st.push(1);
    st.push(2);
    st.push(3);
    assert(!st.is_empty());
    assert(st.size() == 3);
    assert(st.peek().has_value() && *st.peek() == 3);

    auto v1 = st.pop();
    assert(v1.has_value() && *v1 == 3);
    assert(st.size() == 2);
    assert(st.peek().has_value() && *st.peek() == 2);

    st.pop();
    st.pop();
    assert(st.is_empty());
    assert(!st.pop().has_value());

    IntStack first;
    IntStack second;
    first.push(42);
    assert(first.size() == 1);
    assert(second.is_empty());
    assert(!second.peek().has_value());
}

int main() {
    demo();
    run_tests();
    return 0;
}