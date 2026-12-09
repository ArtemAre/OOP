#include <cassert>
#include <iostream>
#include <string>

using namespace std;

class Ticket {
public:
    inline static int next_id = 1;
    inline static int total_created = 0;

    Ticket(const string& event = "General", double price = 100.0)
        : id(next_id++), event(event), price(price) {
        ++total_created;
    }

    static int created() {
        return total_created;
    }

    int id;
    string event;
    double price;
};

void demo() {
    Ticket t1("Concert", 500.0);
    Ticket t2("Cinema", 150.0);
    Ticket t3;

    cout << "Ticket #" << t1.id << " (" << t1.event << "): " << t1.price << "\n";
    cout << "Ticket #" << t2.id << " (" << t2.event << "): " << t2.price << "\n";
    cout << "Ticket #" << t3.id << " (" << t3.event << "): " << t3.price << "\n";
    cout << "Total created: " << Ticket::created() << "\n";
}

void run_tests() {
    int before_count = Ticket::created();
    int before_id = Ticket::next_id;

    Ticket first("Event A", 200.0);
    Ticket second("Event B", 300.0);

    assert(first.id == before_id);
    assert(second.id == before_id + 1);
    assert(second.id > first.id);
    assert(Ticket::created() == before_count + 2);

    Ticket third;
    assert(third.id == second.id + 1);
    assert(Ticket::created() == before_count + 3);
}

int main() {
    demo();
    run_tests();
    return 0;
}