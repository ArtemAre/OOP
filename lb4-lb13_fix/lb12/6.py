from abc import ABC, abstractmethod
from dataclasses import dataclass
from typing import Iterable


class Ticket(ABC):
    """GRASP Polymorphism: defines a polymorphic price_for(base) method
    so total() varies ticket pricing by type without if/elif branches."""

    @abstractmethod
    def price_for(self, base: float) -> float:
        """Compute ticket price from non-negative base price."""


@dataclass(frozen=True)
class Adult(Ticket):
    """GRASP Polymorphism: full-price adult ticket (100% of base)."""

    def price_for(self, base: float) -> float:
        """Return full base ticket price."""
        return round(float(base), 2)


@dataclass(frozen=True)
class Child(Ticket):
    """GRASP Polymorphism: discounted child ticket (50% of base)."""

    def price_for(self, base: float) -> float:
        """Return 50% of base ticket price."""
        return round(base * 0.50, 2)


@dataclass(frozen=True)
class Senior(Ticket):
    """GRASP Polymorphism: discounted senior ticket (70% of base)."""

    def price_for(self, base: float) -> float:
        """Return 70% of base ticket price."""
        return round(base * 0.70, 2)


@dataclass(frozen=True)
class Group(Ticket):
    """GRASP Polymorphism: group ticket for size persons with 10%
    discount, added without modifying total()."""

    size: int

    def __post_init__(self) -> None:
        """Validate positive group size."""
        if isinstance(self.size, bool) or self.size <= 0:
            raise ValueError("Group size must be positive")

    def price_for(self, base: float) -> float:
        """Return group cost for size tickets with a 10% discount."""
        return round(base * self.size * 0.90, 2)


def total(tickets: Iterable[Ticket], base: float) -> float:
    """Sum ticket prices polymorphically without type checks."""
    if base < 0:
        raise ValueError("Base price must be non-negative")
    return round(sum((t.price_for(base) for t in tickets), 0.0), 2)


def run_checks() -> None:
    """Run three assert checks for core types, Group extension, and sum."""
    assert total([Adult(), Child(), Senior()], 100.0) == 220.0
    assert total([Group(4)], 100.0) == 360.0
    assert total([Adult(), Group(2)], 50.0) == 140.0


if __name__ == "__main__":
    run_checks()
    mix = [Adult(), Child(), Senior(), Group(3)]
    print("Total:", total(mix, 200.0))