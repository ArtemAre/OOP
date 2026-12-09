#include <cassert>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

using namespace std;

class MathUtils {
public:
    static int gcd(int a, int b) {
        a = abs(a);
        b = abs(b);
        while (b != 0) {
            int rem = a % b;
            a = b;
            b = rem;
        }
        return a;
    }

    static bool is_prime(int n) {
        if (n < 2) {
            return false;
        }
        if (n == 2) {
            return true;
        }
        if (n % 2 == 0) {
            return false;
        }
        for (int d = 3; d * d <= n; d += 2) {
            if (n % d == 0) {
                return false;
            }
        }
        return true;
    }

    static long long factorial(int n) {
        if (n < 0) {
            throw invalid_argument("Factorial is not defined for negative numbers");
        }
        long long res = 1;
        for (int i = 2; i <= n; ++i) {
            res *= i;
        }
        return res;
    }

    static long long fibonacci(int n) {
        if (n < 0) {
            throw invalid_argument("Fibonacci index cannot be negative");
        }
        if (n == 0) {
            return 0;
        }
        if (n == 1) {
            return 1;
        }
        long long prev2 = 0;
        long long prev1 = 1;
        for (int i = 2; i <= n; ++i) {
            long long curr = prev1 + prev2;
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1;
    }
};

void demo() {
    cout << "gcd(48, 18) = " << MathUtils::gcd(48, 18) << "\n";
    cout << "is_prime(29) = " << MathUtils::is_prime(29) << "\n";
    cout << "factorial(6) = " << MathUtils::factorial(6) << "\n";
    cout << "fibonacci(10) = " << MathUtils::fibonacci(10) << "\n";
}

void run_tests() {
    assert(MathUtils::gcd(54, 24) == 6);
    assert(MathUtils::gcd(-15, 5) == 5);
    assert(MathUtils::gcd(0, 7) == 7);

    assert(MathUtils::is_prime(2));
    assert(MathUtils::is_prime(17));
    assert(!MathUtils::is_prime(1));
    assert(!MathUtils::is_prime(15));

    assert(MathUtils::factorial(0) == 1);
    assert(MathUtils::factorial(5) == 120);

    assert(MathUtils::fibonacci(0) == 0);
    assert(MathUtils::fibonacci(1) == 1);
    assert(MathUtils::fibonacci(7) == 13);

    bool threw = false;
    try {
        MathUtils::factorial(-1);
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