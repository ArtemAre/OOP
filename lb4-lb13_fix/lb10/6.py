from bisect import bisect_left, insort
from collections.abc import Iterable, Iterator


class SortedList:
    """Maintains items in ascending sorted order with binary lookup."""

    def __init__(self, items: Iterable = ()) -> None:
        """Initialize SortedList from any iterable."""
        self._items: list = []
        for x in items:
            insort(self._items, x)

    def add(self, value) -> None:
        """Insert value while preserving sorted invariant."""
        insort(self._items, value)

    def remove(self, value) -> None:
        """Remove value using binary search or raise ValueError."""
        idx = bisect_left(self._items, value)
        if idx == len(self._items) or self._items[idx] != value:
            raise ValueError("Item not in SortedList")
        del self._items[idx]

    def __contains__(self, value) -> bool:
        """Check membership via binary search."""
        idx = bisect_left(self._items, value)
        return idx < len(self._items) and self._items[idx] == value

    def __len__(self) -> int:
        """Return number of elements."""
        return len(self._items)

    def __getitem__(self, index):
        """Return element or slice from sorted sequence."""
        return self._items[index]

    def __iter__(self) -> Iterator:
        """Yield elements lazily in ascending order."""
        yield from self._items

    def __repr__(self) -> str:
        """Return developer-readable representation."""
        return f"SortedList({self._items!r})"


def test_add_order_and_lookup() -> None:
    """Verify sorted insertion, __contains__, __len__, and __getitem__."""
    sl = SortedList([10, 2, 7, 2])
    sl.add(5)
    assert list(sl) == [2, 2, 5, 7, 10]
    assert len(sl) == 5
    assert 5 in sl and 8 not in sl
    assert sl[1] == 2 and sl[2:] == [5, 7, 10]


def test_remove_and_missing_raises() -> None:
    """Verify remove deletes existing item and raises ValueError if absent."""
    sl = SortedList([4, 1, 9])
    sl.remove(4)
    assert list(sl) == [1, 9]
    try:
        sl.remove(4)
        assert False
    except ValueError:
        pass


def test_repr_and_lazy_iter() -> None:
    """Verify __repr__ format and lazy iteration."""
    sl = SortedList([3, 1])
    assert repr(sl) == "SortedList([1, 3])"
    it = iter(sl)
    assert next(it) == 1
    assert next(it) == 3


if __name__ == "__main__":
    test_add_order_and_lookup()
    test_remove_and_missing_raises()
    test_repr_and_lazy_iter()
    demo = SortedList([30, 10, 20])
    demo.add(15)
    print(repr(demo), "len=", len(demo), "has 15:", 15 in demo)