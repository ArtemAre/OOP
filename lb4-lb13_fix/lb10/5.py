from collections import deque
from itertools import islice


def chunks(seq, n: int):
    """Yield successive n-sized chunks lazily from seq."""
    if n <= 0:
        raise ValueError("n must be > 0")
    it = iter(seq)
    for first in it:
        rest = list(islice(it, n - 1))
        yield [first, *rest]


def windows(seq, k: int):
    """Yield sliding windows of size k lazily from seq."""
    if k <= 0:
        raise ValueError("k must be > 0")
    buf: deque = deque()
    for item in seq:
        buf.append(item)
        if len(buf) > k:
            buf.popleft()
        if len(buf) == k:
            yield list(buf)


def take(iterable, n: int):
    """Yield at most n items lazily from iterable."""
    if n < 0:
        raise ValueError("n must be >= 0")
    for item in islice(iterable, n):
        yield item


def primes():
    """Yield prime numbers lazily without upper bound."""
    seen: list[int] = []
    candidate = 2
    while True:
        is_p = True
        for p in seen:
            if p * p > candidate:
                break
            if candidate % p == 0:
                is_p = False
                break
        if is_p:
            seen.append(candidate)
            yield candidate
        candidate += 1


def test_chunks_and_windows() -> None:
    """Verify lazy chunks and sliding windows behavior."""
    assert list(chunks([1, 2, 3, 4, 5], 2)) == [[1, 2], [3, 4], [5]]
    assert list(windows([1, 2, 3, 4], 2)) == [[1, 2], [2, 3], [3, 4]]
    assert list(windows([1, 2], 3)) == []


def test_take_and_primes() -> None:
    """Verify take with infinite primes generator."""
    assert list(take(primes(), 6)) == [2, 3, 5, 7, 11, 13]
    assert list(take(primes(), 0)) == []


def test_laziness_no_work_until_iterated() -> None:
    """Verify generators do not pull items before iteration."""
    pulled: list[int] = []

    def source():
        """Record each item pulled from underlying source."""
        for x in range(10):
            pulled.append(x)
            yield x

    gen = chunks(source(), 3)
    assert pulled == []
    assert next(gen) == [0, 1, 2]
    assert pulled == [0, 1, 2]


if __name__ == "__main__":
    test_chunks_and_windows()
    test_take_and_primes()
    test_laziness_no_work_until_iterated()
    print("First 8 primes:", list(take(primes(), 8)))
    print("Windows:", list(windows([10, 20, 30, 40], 3)))