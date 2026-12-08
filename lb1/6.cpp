#include <cassert>
#include <iostream>

class LightSwitch {
public:
    LightSwitch(bool initial_on = false) : on_(initial_on), switches_(0) {}

    void toggle() {
        on_ = !on_;
        ++switches_;
    }

    bool is_on() const {
        return on_;
    }

    int switches() const {
        return switches_;
    }

private:
    bool on_;
    int switches_;
};

void demo() {
    LightSwitch s1;
    LightSwitch s2(true);
    LightSwitch s3;

    s1.toggle();
    s2.toggle();
    s2.toggle();
    s3.toggle();
    s3.toggle();
    s3.toggle();

    std::cout << "s1: on=" << s1.is_on() << " switches=" << s1.switches() << "\n";
    std::cout << "s2: on=" << s2.is_on() << " switches=" << s2.switches() << "\n";
    std::cout << "s3: on=" << s3.is_on() << " switches=" << s3.switches() << "\n";
}

void run_tests() {
    LightSwitch sw;
    assert(!sw.is_on());
    assert(sw.switches() == 0);

    sw.toggle();
    assert(sw.is_on());
    assert(sw.switches() == 1);

    sw.toggle();
    assert(!sw.is_on());
    assert(sw.switches() == 2);

    LightSwitch first;
    LightSwitch second;
    first.toggle();
    first.toggle();
    first.toggle();
    assert(first.is_on());
    assert(first.switches() == 3);
    assert(!second.is_on());
    assert(second.switches() == 0);
}

int main() {
    demo();
    run_tests();
    return 0;
}