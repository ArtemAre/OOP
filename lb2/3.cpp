#include <cassert>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class Date {
public:
    Date(int year = 2000, int month = 1, int day = 1)
        : year(year), month(month), day(day) {
        if (!is_valid_date(year, month, day)) {
            throw invalid_argument("Invalid date");
        }
    }

    static bool is_leap(int year) {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int days_in_month() const {
        if (month == 2) {
            return is_leap(year) ? 29 : 28;
        }
        if (month == 4 || month == 6 || month == 9 || month == 11) {
            return 30;
        }
        return 31;
    }

    static Date from_string(const string& s) {
        if (s.size() != 10 || s[4] != '-' || s[7] != '-') {
            throw invalid_argument("Expected YYYY-MM-DD");
        }
        int y = 0, m = 0, d = 0;
        if (sscanf(s.c_str(), "%d-%d-%d", &y, &m, &d) != 3) {
            throw invalid_argument("Failed to parse date");
        }
        return Date(y, m, d);
    }

    string str() const {
        char buf[16];
        snprintf(buf, sizeof(buf), "%04d-%02d-%02d", year, month, day);
        return string(buf);
    }

    int year;
    int month;
    int day;

private:
    static bool is_valid_date(int y, int m, int d) {
        if (m < 1 || m > 12) {
            return false;
        }
        int max_d = 31;
        if (m == 2) {
            max_d = is_leap(y) ? 29 : 28;
        } else if (m == 4 || m == 6 || m == 9 || m == 11) {
            max_d = 30;
        }
        return d >= 1 && d <= max_d;
    }
};

void demo() {
    Date d1;
    Date d2 = Date::from_string("2024-02-29");
    Date d3(2025, 7, 15);

    cout << d1.str() << " -> days in month: " << d1.days_in_month() << "\n";
    cout << d2.str() << " -> days in month: " << d2.days_in_month() << "\n";
    cout << d3.str() << " -> days in month: " << d3.days_in_month() << "\n";
}

void run_tests() {
    assert(Date::is_leap(2024));
    assert(!Date::is_leap(2023));
    assert(!Date::is_leap(1900));
    assert(Date::is_leap(2000));

    Date leap_feb(2024, 2, 10);
    Date normal_feb(2023, 2, 10);
    assert(leap_feb.days_in_month() == 29);
    assert(normal_feb.days_in_month() == 28);
    assert(leap_feb.str() != normal_feb.str());

    Date parsed = Date::from_string("2026-12-08");
    assert(parsed.year == 2026);
    assert(parsed.month == 12);
    assert(parsed.day == 8);
    assert(parsed.days_in_month() == 31);

    bool threw = false;
    try {
        Date::from_string("2023-02-29");
    } catch (const invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    demo();
    run_tests();
    return 0;
}