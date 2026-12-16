from abc import ABC, abstractmethod
from collections.abc import Sequence

class SeqBase(ABC, Sequence):
    """Abstract base sequence extending collections.abc.Sequence."""

    @abstractmethod
    def __len__(self) -> int:
        """Return sequence length."""

    @abstractmethod
    def __getitem__(self, idx: int) -> int:
        """Return item by index."""

class Countdown(SeqBase):
    """Countdown sequence from n down to 0."""

    def __init__(self, n: int) -> None:
        if n < 0:
            raise ValueError("Negative n")
        self.n = n

    def __len__(self) -> int:
        """Return count of items."""
        return self.n + 1

    def __getitem__(self, idx: int) -> int:
        """Return value at index or slice."""
        if isinstance(idx, slice):
            return [self[i] for i in range(*idx.indices(len(self)))]
        if idx < 0:
            idx += len(self)
        if idx < 0 or idx >= len(self):
            raise IndexError("Index out of range")
        return self.n - idx

class StepSeq(SeqBase):
    """Arithmetic progression sequence."""

    def __init__(self, start: int, step: int, count: int) -> None:
        if count < 0:
            raise ValueError("Negative count")
        self.start = start
        self.step = step
        self._count = count

    def __len__(self) -> int:
        """Return item count."""
        return self._count

    def __getitem__(self, idx: int) -> int:
        """Return element at index."""
        if isinstance(idx, slice):
            return [self[i] for i in range(*idx.indices(len(self)))]
        if idx < 0:
            idx += self._count
        if idx < 0 or idx >= self._count:
            raise IndexError("Index out of range")
        return self.start + idx * self.step

def test_abstract_and_docstrings() -> None:
    """Check abstract TypeError and docstrings."""
    try:
        SeqBase()
        raise AssertionError("Expected TypeError")
    except TypeError:
        pass
    assert SeqBase.__doc__ and Countdown.__doc__ and StepSeq.__doc__

def test_countdown_sequence_ops() -> None:
    """Check iteration, in, index, count on Countdown."""
    cd = Countdown(3)
    assert list(cd) == [3, 2, 1, 0]
    assert 2 in cd and 5 not in cd
    assert cd.index(1) == 2
    assert cd.count(0) == 1 and cd.count(9) == 0

def test_step_seq_and_errors() -> None:
    """Check second Sequence class and errors."""
    seq = StepSeq(10, 5, 4)
    assert list(seq) == [10, 15, 20, 25]
    assert 20 in seq and seq.index(25) == 3 and seq.count(15) == 1
    try:
        Countdown(-1)
        raise AssertionError("Expected ValueError")
    except ValueError:
        pass

def main() -> None:
    """Run tests and demo."""
    test_abstract_and_docstrings()
    test_countdown_sequence_ops()
    test_step_seq_and_errors()
    seqs: list[SeqBase] = [Countdown(4), StepSeq(2, 3, 4)]
    for item in seqs:
        print(type(item).__name__, list(item), item.index(item[1]))

if __name__ == "__main__":
    main()