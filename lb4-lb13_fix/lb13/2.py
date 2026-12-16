from dataclasses import dataclass
import math
from typing import Protocol
class Shape(Protocol):
    """Abstraction for shapes produced by Factory pattern."""
    def area(self) -> float: ...
@dataclass(frozen=True)
class Circle:
    """Product shape created by Factory pattern."""
    radius: float
    def area(self) -> float:
        if self.radius < 0:
            raise ValueError("Negative radius")
        return round(math.pi * self.radius ** 2, 4)
@dataclass(frozen=True)
class Rect:
    """Product shape created by Factory pattern."""
    width: float; height: float
    def area(self) -> float:
        if self.width < 0 or self.height < 0:
            raise ValueError("Negative side")
        return round(self.width * self.height, 4)
@dataclass(frozen=True)
class Square:
    """Product shape created by Factory pattern."""
    side: float
    def area(self) -> float:
        if self.side < 0:
            raise ValueError("Negative side")
        return round(self.side ** 2, 4)
@dataclass(frozen=True)
class Triangle:
    """Extension shape added without changing ShapeFactory."""
    base: float; height: float
    def area(self) -> float:
        if self.base < 0 or self.height < 0:
            raise ValueError("Negative dimension")
        return round(0.5 * self.base * self.height, 4)
class ShapeCreator(Protocol):
    """Factory abstraction for building Shape objects."""
    def __call__(self, *args: float) -> Shape: ...
class ShapeFactory:
    """Factory pattern: registry of creators for circle, rect, square
    and new kinds registered without editing the factory."""
    def __init__(self) -> None:
        self._creators: dict[str, ShapeCreator] = {
            "circle": lambda r: Circle(float(r)),
            "rect": lambda w, h: Rect(float(w), float(h)),
            "square": lambda s: Square(float(s)),
        }
    def register(self, kind: str, creator: ShapeCreator) -> None:
        key = kind.strip().lower()
        if not key:
            raise ValueError("Empty shape kind")
        self._creators[key] = creator
    def create(self, kind: str, *args: float) -> Shape:
        key = kind.strip().lower()
        if key not in self._creators:
            raise ValueError(f"Unknown shape kind: {kind}")
        return self._creators[key](*args)
def total_area(factory: ShapeFactory, items: list[tuple]) -> float:
    """Client code depending on Shape abstraction and ShapeFactory."""
    return round(sum(factory.create(k, *a).area() for k, *a in items), 4)
def test_builtin_shapes() -> None:
    """Verify circle, rect, square creation and area."""
    f = ShapeFactory()
    assert round(f.create("circle", 2).area(), 2) == 12.57
    assert f.create("rect", 3, 4).area() == 12.0
    assert f.create("square", 5).area() == 25.0
def test_unknown_kind() -> None:
    """Verify unknown kind raises ValueError."""
    f = ShapeFactory()
    try:
        f.create("pentagon", 4); raise AssertionError("Expected ValueError")
    except ValueError:
        pass
def test_extension_without_edits() -> None:
    """Verify new shape registers without editing ShapeFactory."""
    f = ShapeFactory()
    f.register("triangle", lambda b, h: Triangle(float(b), float(h)))
    assert total_area(f, [("square", 2), ("triangle", 6, 4)]) == 16.0
if __name__ == "__main__":
    test_builtin_shapes(); test_unknown_kind(); test_extension_without_edits()
    print(ShapeFactory().create("square", 4).area())