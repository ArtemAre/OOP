from abc import ABC, abstractmethod
from dataclasses import dataclass


class Discount(ABC):
    """Abstract strategy for computing discounted prices."""

    @abstractmethod
    def apply(self, amount: float) -> float:
        """Return discounted price for given amount."""


@dataclass(frozen=True)
class RegularDiscount(Discount):
    """Standard pricing strategy with zero discount."""

    def apply(self, amount: float) -> float:
        """Return full amount unchanged."""
        return round(float(amount), 2)


@dataclass(frozen=True)
class VipDiscount(Discount):
    """VIP pricing strategy with 20% discount."""

    rate: float = 0.20

    def apply(self, amount: float) -> float:
        """Return amount reduced by VIP rate."""
        return round(amount * (1.0 - self.rate), 2)


@dataclass(frozen=True)
class StudentDiscount(Discount):
    """Student pricing strategy with 10% discount."""

    rate: float = 0.10

    def apply(self, amount: float) -> float:
        """Return amount reduced by student rate."""
        return round(amount * (1.0 - self.rate), 2)


def price(discount: Discount, amount: float) -> float:
    """Compute final price via injected Discount strategy."""
    if amount < 0:
        raise ValueError("Amount must be non-negative")
    return discount.apply(amount)


@dataclass(frozen=True)
class EmployeeDiscount(Discount):
    """New employee pricing strategy added without changing old code."""

    rate: float = 0.30

    def apply(self, amount: float) -> float:
        """Return amount reduced by employee rate."""
        return round(amount * (1.0 - self.rate), 2)


def test_behavior_preserved_for_existing_strategies() -> None:
    """Verify regular, vip, and student strategies match legacy rules."""
    assert price(RegularDiscount(), 100.0) == 100.0
    assert price(VipDiscount(), 100.0) == 80.0
    assert price(StudentDiscount(), 100.0) == 90.0


def test_extension_employee_discount_without_changes() -> None:
    """Verify EmployeeDiscount works seamlessly with price()."""
    emp = EmployeeDiscount()
    assert isinstance(emp, Discount)
    assert price(emp, 200.0) == 140.0
    assert price(EmployeeDiscount(0.50), 200.0) == 100.0


def test_negative_amount_raises_value_error() -> None:
    """Verify negative amount is rejected before applying strategy."""
    for strategy in (RegularDiscount(), VipDiscount(), EmployeeDiscount()):
        try:
            price(strategy, -10.0)
            assert False
        except ValueError:
            pass


if __name__ == "__main__":
    test_behavior_preserved_for_existing_strategies()
    test_extension_employee_discount_without_changes()
    test_negative_amount_raises_value_error()
    for s in (
        RegularDiscount(),
        VipDiscount(),
        StudentDiscount(),
        EmployeeDiscount(),
    ):
        print(f"{type(s).__name__}: {price(s, 100.0)}")