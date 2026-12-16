from dataclasses import dataclass
from typing import Protocol
class PizzaSpec(Protocol):
    """Abstraction exposing pizza size, sauce, and toppings."""
    @property
    def size(self) -> str:
        """Return size."""
    @property
    def sauce(self) -> str:
        """Return sauce."""
    @property
    def toppings(self) -> tuple[str, ...]:
        """Return toppings tuple."""
@dataclass(frozen=True)
class Pizza:
    """Immutable pizza produced by Builder pattern."""
    size: str; sauce: str; toppings: tuple[str, ...] = ()
@dataclass(frozen=True)
class CustomOrderView:
    """Extension implementing PizzaSpec without editing existing code."""
    _size: str; _sauce: str; _toppings: tuple[str, ...] = ()
    @property
    def size(self) -> str:
        """Return view size."""
        return self._size
    @property
    def sauce(self) -> str:
        """Return view sauce."""
        return self._sauce
    @property
    def toppings(self) -> tuple[str, ...]:
        """Return view toppings."""
        return self._toppings
class PizzaBuilder:
    """Builder pattern: builds immutable Pizza and validates size/sauce."""
    def __init__(self) -> None:
        """Initialize builder state."""
        self._size: str | None = None
        self._sauce: str | None = None
        self._toppings: list[str] = []
    def size(self, value: str) -> "PizzaBuilder":
        """Set pizza size and return self."""
        if not value.strip():
            raise ValueError("Size required")
        self._size = value.strip()
        return self
    def sauce(self, value: str) -> "PizzaBuilder":
        """Set pizza sauce and return self."""
        if not value.strip():
            raise ValueError("Sauce required")
        self._sauce = value.strip()
        return self
    def topping(self, name: str) -> "PizzaBuilder":
        """Add topping and return self."""
        if not name.strip():
            raise ValueError("Topping required")
        if name.strip() not in self._toppings:
            self._toppings.append(name.strip())
        return self
    def build(self) -> Pizza:
        """Validate size and sauce; return immutable Pizza."""
        if not self._size or not self._sauce:
            raise ValueError("Missing size or sauce")
        out = Pizza(self._size, self._sauce, tuple(self._toppings))
        self._size, self._sauce = None, None
        self._toppings.clear()
        return out
@dataclass(frozen=True)
class PizzaDirector:
    """Director for Builder pattern: creates preset recipes."""
    def margherita(self, b: PizzaBuilder, size: str = "30cm") -> Pizza:
        """Build Margherita pizza."""
        return b.size(size).sauce("tomato").topping("cheese").build()
    def pepperoni(self, b: PizzaBuilder, size: str = "35cm") -> Pizza:
        """Build Pepperoni pizza."""
        return b.size(size).sauce("spicy").topping("pepperoni").build()
def describe_spec(spec: PizzaSpec) -> str:
    """Client code depending only on PizzaSpec abstraction."""
    return f"{spec.size}|{spec.sauce}|{','.join(spec.toppings)}"
def test_builder_and_required() -> None:
    """Test fluent build, immutability, and missing required fields."""
    p = PizzaBuilder().size("30cm").sauce("cream").topping("ham").build()
    assert describe_spec(p) == "30cm|cream|ham"
    try:
        p.size = "40cm"; raise AssertionError("Expected frozen error")
    except Exception:
        pass
    try:
        PizzaBuilder().size("30cm").build()
        raise AssertionError("Expected ValueError")
    except ValueError:
        pass
def test_director_recipes() -> None:
    """Test PizzaDirector ready recipes."""
    d = PizzaDirector()
    m = d.margherita(PizzaBuilder(), "25cm")
    assert m.size == "25cm" and m.toppings == ("cheese",)
def test_extension_without_edits() -> None:
    """Test new PizzaSpec implementation without editing existing code."""
    ext = CustomOrderView("40cm", "pesto", ("olives",))
    assert describe_spec(ext) == "40cm|pesto|olives"
if __name__ == "__main__":
    test_builder_and_required()
    test_director_recipes()
    test_extension_without_edits()
    print(describe_spec(PizzaDirector().pepperoni(PizzaBuilder())))