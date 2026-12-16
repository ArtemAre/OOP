from dataclasses import dataclass
from typing import Protocol
class Beverage(Protocol):
    """Component abstraction for Decorator pattern beverages."""
    def description(self) -> str:
        """Return beverage description."""
    def cost(self) -> float:
        """Return beverage price."""
@dataclass(frozen=True)
class Espresso:
    """Concrete base beverage in Decorator pattern."""
    base_cost: float = 40.0
    def description(self) -> str:
        """Return Espresso description."""
        return "Espresso"
    def cost(self) -> float:
        """Return Espresso cost."""
        return round(float(self.base_cost), 2)
@dataclass(frozen=True)
class Tea:
    """Concrete base beverage in Decorator pattern."""
    base_cost: float = 30.0
    def description(self) -> str:
        """Return Tea description."""
        return "Tea"
    def cost(self) -> float:
        """Return Tea cost."""
        return round(float(self.base_cost), 2)
@dataclass(frozen=True)
class Milk:
    """Decorator pattern: adds Milk to any Beverage."""
    inner: Beverage
    surcharge: float = 10.0
    def description(self) -> str:
        """Return inner description with Milk."""
        return f"{self.inner.description()} + Milk"
    def cost(self) -> float:
        """Return inner cost plus Milk surcharge."""
        return round(self.inner.cost() + self.surcharge, 2)
@dataclass(frozen=True)
class Sugar:
    """Decorator pattern: adds Sugar to any Beverage."""
    inner: Beverage
    surcharge: float = 5.0
    def description(self) -> str:
        """Return inner description with Sugar."""
        return f"{self.inner.description()} + Sugar"
    def cost(self) -> float:
        """Return inner cost plus Sugar surcharge."""
        return round(self.inner.cost() + self.surcharge, 2)
@dataclass(frozen=True)
class Caramel:
    """Decorator pattern: adds Caramel to any Beverage."""
    inner: Beverage
    surcharge: float = 15.0
    def description(self) -> str:
        """Return inner description with Caramel."""
        return f"{self.inner.description()} + Caramel"
    def cost(self) -> float:
        """Return inner cost plus Caramel surcharge."""
        return round(self.inner.cost() + self.surcharge, 2)
@dataclass(frozen=True)
class Vanilla:
    """Extension decorator added without editing existing code."""
    inner: Beverage
    surcharge: float = 12.0
    def description(self) -> str:
        """Return inner description with Vanilla."""
        return f"{self.inner.description()} + Vanilla"
    def cost(self) -> float:
        """Return inner cost plus Vanilla surcharge."""
        return round(self.inner.cost() + self.surcharge, 2)
def format_order(bev: Beverage) -> str:
    """Client code depending only on Beverage abstraction."""
    return f"{bev.description()} => {bev.cost()}"
def test_arbitrary_order() -> None:
    """Verify different decorator orders produce expected results."""
    a = Caramel(Sugar(Milk(Espresso())))
    b = Milk(Caramel(Sugar(Espresso())))
    assert a.cost() == 70.0 and b.cost() == 70.0
    assert a.description() == "Espresso + Milk + Sugar + Caramel"
    assert b.description() == "Espresso + Sugar + Caramel + Milk"
def test_repeated_double_sugar() -> None:
    """Verify repeated application of Sugar (double sugar)."""
    drink = Sugar(Sugar(Tea()))
    assert format_order(drink) == "Tea + Sugar + Sugar => 40.0"
def test_extension_without_editing() -> None:
    """Verify new Vanilla decorator works without editing existing code."""
    bev = Vanilla(Sugar(Espresso()))
    assert format_order(bev) == "Espresso + Sugar + Vanilla => 57.0"
if __name__ == "__main__":
    test_arbitrary_order()
    test_repeated_double_sugar()
    test_extension_without_editing()
    print(format_order(Caramel(Sugar(Sugar(Milk(Espresso()))))))