class Fibonacci:
    """Iterator yielding the first n Fibonacci numbers."""

    def __init__(self, n: int) -> None:
        """Initialize Fibonacci iterator for n elements."""
        if n < 0:
            raise ValueError("n must be >= 0")
        self._limit = n
        self._index = 0
        self._a = 0
        self._b = 1

    def __iter__(self) -> "Fibonacci":
        """Return self as iterator."""
        return self

    def __next__(self) -> int:
        """Return next Fibonacci number or raise StopIteration."""
        if self._index >= self._limit:
            raise StopIteration
        val = self._a
        self._a, self._b = self._b, self._a + self._b
        self._index += 1
        return val


class Countdown:
    """Repeatable iterable counting down from n to 1."""

    def __init__(self, n: int) -> None:
        """Initialize countdown starting value n."""
        if n < 0:
            raise ValueError("n must be >= 0")
        self._start = n

    def __iter__(self):
        """Yield values lazily from n down to 1 on each iteration."""
        current = self._start
        while current > 0:
            yield current
            current -= 1


def demo_iterators() -> None:
    """Demonstrate one-shot Fibonacci iterator and repeatable Countdown."""
    fib = Fibonacci(6)
    print("Fib pass 1:", list(fib))
    print("Fib pass 2 (exhausted):", list(fib))
    cd = Countdown(4)
    print("Countdown pass 1:", list(cd))
    print("Countdown pass 2:", list(cd))


def test_fibonacci_exhaustion() -> None:
    """Verify Fibonacci yields first n items and becomes exhausted."""
    fib = Fibonacci(5)
    assert list(fib) == [0, 1, 1, 2, 3]
    assert list(fib) == []
    assert list(Fibonacci(0)) == []


def test_countdown_repeatability() -> None:
    """Verify Countdown supports multiple independent iterations."""
    cd = Countdown(3)
    first = list(cd)
    second = [x * 10 for x in cd]
    assert first == [3, 2, 1]
    assert second == [30, 20, 10]


def test_negative_bounds_raise() -> None:
    """Verify negative n raises ValueError for both classes."""
    for cls in (Fibonacci, Countdown):
        try:
            cls(-1)
            assert False
        except ValueError:
            pass


if __name__ == "__main__":
    test_fibonacci_exhaustion()
    test_countdown_repeatability()
    test_negative_bounds_raise()
    demo_iterators()