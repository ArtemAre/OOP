from dataclasses import dataclass
from typing import Protocol
class SortStrategy(Protocol):
    """Strategy pattern abstraction for sorting integer lists."""
    def sort(self, items: list[int]) -> list[int]:
        """Return a new sorted list from items."""
@dataclass(frozen=True)
class BubbleSort:
    """Strategy pattern: sorts items using bubble sort."""
    def sort(self, items: list[int]) -> list[int]:
        """Sort list via bubble sort without mutating input."""
        arr = list(items)
        for i in range(len(arr)):
            swapped = False
            for j in range(0, len(arr) - i - 1):
                if arr[j] > arr[j + 1]:
                    arr[j], arr[j + 1] = arr[j + 1], arr[j]
                    swapped = True
            if not swapped:
                break
        return arr
@dataclass(frozen=True)
class InsertionSort:
    """Strategy pattern: sorts items using insertion sort."""
    def sort(self, items: list[int]) -> list[int]:
        """Sort list via insertion sort without mutating input."""
        arr = list(items)
        for i in range(1, len(arr)):
            key, j = arr[i], i - 1
            while j >= 0 and arr[j] > key:
                arr[j + 1] = arr[j]; j -= 1
            arr[j + 1] = key
        return arr
@dataclass(frozen=True)
class MergeSort:
    """Strategy pattern: sorts items using merge sort."""
    def _merge(self, left: list[int], right: list[int]) -> list[int]:
        """Merge two sorted lists."""
        out: list[int] = []; i = j = 0
        while i < len(left) and j < len(right):
            if left[i] <= right[j]:
                out.append(left[i]); i += 1
            else:
                out.append(right[j]); j += 1
        out.extend(left[i:]); out.extend(right[j:])
        return out
    def sort(self, items: list[int]) -> list[int]:
        """Sort list via merge sort without mutating input."""
        if len(items) <= 1:
            return list(items)
        mid = len(items) // 2
        return self._merge(self.sort(items[:mid]), self.sort(items[mid:]))
@dataclass
class ComparisonCountSort:
    """Extension strategy (no edits to existing code): counts comparisons."""
    comparisons: int = 0
    def sort(self, items: list[int]) -> list[int]:
        """Sort items while counting pairwise comparisons."""
        self.comparisons = 0
        arr = list(items)
        for i in range(len(arr)):
            for j in range(i + 1, len(arr)):
                self.comparisons += 1
                if arr[i] > arr[j]:
                    arr[i], arr[j] = arr[j], arr[i]
        return arr
@dataclass
class Sorter:
    """Strategy pattern context: switches SortStrategy at runtime."""
    strategy: SortStrategy
    def sort(self, items: list[int]) -> list[int]:
        """Sort items via active strategy."""
        return self.strategy.sort(items)
def test_runtime_strategy_swap() -> None:
    """Verify runtime strategy switching and input immutability."""
    raw = [5, 1, 4, 2]
    sorter = Sorter(BubbleSort())
    assert sorter.sort(raw) == [1, 2, 4, 5] and raw == [5, 1, 4, 2]
    sorter.strategy = InsertionSort()
    assert sorter.sort(raw) == [1, 2, 4, 5]
    sorter.strategy = MergeSort()
    assert sorter.sort(raw) == [1, 2, 4, 5]
def test_comparison_counter_extension() -> None:
    """Verify comparison-counting strategy extension works."""
    counter = ComparisonCountSort()
    sorter = Sorter(counter)
    assert sorter.sort([3, 2, 1]) == [1, 2, 3] and counter.comparisons == 3
def test_edge_cases() -> None:
    """Verify empty and single-element inputs across strategies."""
    for strat in (BubbleSort(), InsertionSort(), MergeSort()):
        assert Sorter(strat).sort([]) == [] and Sorter(strat).sort([7]) == [7]
if __name__ == "__main__":
    test_runtime_strategy_swap()
    test_comparison_counter_extension()
    test_edge_cases()
    cnt = ComparisonCountSort()
    print(Sorter(cnt).sort([9, 4, 7, 1]), "comparisons:", cnt.comparisons)