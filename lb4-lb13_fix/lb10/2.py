from dataclasses import dataclass, FrozenInstanceError
from decimal import Decimal, InvalidOperation


@dataclass(frozen=True)
class Money:
    """Immutable monetary amount with currency."""

    amount: Decimal | int | float | str
    currency: str = "UAH"

    def __post_init__(self) -> None:
        """Validate amount and currency code."""
        if isinstance(self.amount, bool):
            raise ValueError("Amount cannot be bool")
        try:
            amt = Decimal(str(self.amount))
        except InvalidOperation as exc:
            raise ValueError("Invalid amount") from exc
        if not amt.is_finite() or amt < 0:
            raise ValueError("Amount must be non-negative finite")
        cur = self.currency.strip().upper()
        if not cur:
            raise ValueError("Currency cannot be empty")
        object.__setattr__(self, "amount", amt)
        object.__setattr__(self, "currency", cur)

    def add(self, other: "Money") -> "Money":
        """Return a new Money instance with sum of matching currencies."""
        if not isinstance(other, Money):
            raise TypeError("Expected Money")
        if self.currency != other.currency:
            raise ValueError("Currency mismatch")
        return Money(self.amount + other.amount, self.currency)


def demo_money() -> None:
    """Demonstrate immutable addition, set membership, and dict key usage."""
    m1 = Money("150.50")
    m2 = Money("49.50", "uah")
    total = m1.add(m2)
    wallet = {m1, total}
    labels = {total: "Total UAH"}
    print("Total:", total, "In set:", m1 in wallet, "Dict:", labels[total])


def test_add_and_validation() -> None:
    """Verify add() returns new object and validation rejects bad values."""
    a = Money(100)
    b = Money("25.5")
    c = a.add(b)
    assert c == Money("125.5", "UAH")
    assert a.amount == Decimal("100")
    try:
        Money(-1)
        assert False
    except ValueError:
        pass
    try:
        a.add(Money(10, "USD"))
        assert False
    except ValueError:
        pass


def test_hashable_in_set_and_dict() -> None:
    """Verify frozen Money works in sets and as dictionary keys."""
    x = Money("10.00", "EUR")
    y = Money("10.0", "eur")
    s = {x}
    d = {x: "ten euro"}
    assert y in s
    assert d[y] == "ten euro"


def test_frozen_mutation_raises() -> None:
    """Verify assigning to an attribute raises FrozenInstanceError."""
    m = Money(50)
    try:
        m.amount = Decimal(99)  # type: ignore[misc]
        assert False
    except FrozenInstanceError:
        pass


if __name__ == "__main__":
    test_add_and_validation()
    test_hashable_in_set_and_dict()
    test_frozen_mutation_raises()
    demo_money()