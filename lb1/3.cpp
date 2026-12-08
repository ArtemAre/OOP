#include <cassert>
#include <iostream>

class Counter {
public:
    Counter(int initial = 0) : value_(initial > 0 ? initial : 0) {}

    void increment() {
        ++value_;
    }

    void decrement() {
        if (value_ > 0) {
            --value_;
        }
    }

    void reset() {
        value_ = 0;
    }

    int value() const {
        return value_;
    }

private:
    int value_;
};

void demo() {
    Counter c1;
    Counter c2;
    Counter c3;

    c1.increment();
    c1.increment();
    c2.increment();
    c2.decrement();
    c2.decrement();
    c3.increment();
    c3.increment();
    c3.increment();

    std::cout << "c1=" << c1.value()
              << " c2=" << c2.value()
              << " c3=" << c3.value() << "\n";

    c1.reset();
    std::cout << "after reset c1=" << c1.value()
              << " c3=" << c3.value() << "\n";
}

void run_tests() {
    Counter a;
    assert(a.value() == 0);

    a.increment();
    a.increment();
    assert(a.value() == 2);

    a.decrement();
    assert(a.value() == 1);

    a.decrement();
    a.decrement();
    assert(a.value() == 0);

    a.increment();
    a.increment();
    a.reset();
    assert(a.value() == 0);

    Counter first;
    Counter second;
    first.increment();
    first.increment();
    assert(first.value() == 2);
    assert(second.value() == 0);
}

int main() {
    demo();
    run_tests();
    return 0;
}