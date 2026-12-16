from abc import ABC, abstractmethod
from dataclasses import dataclass
from math import pi

class Shape(ABC):
    """Immutable geometric shape."""

    @abstractmethod
    def area(self) -> float:
        """Compute shape area."""

@dataclass(frozen=True)
class Rectangle(Shape):
    """Immutable rectangle."""

    width: float
    height: float

    def __post_init__(self) -> None:
        """Validate dimensions."""
        if self.width < 0 or self.height < 0:
            raise ValueError("Negative dimension")

    def area(self) -> float:
        """Return width * height."""
        return float(self.width * self.height)

    def with_size(self, width: float, height: float) -> "Rectangle":
        """Return new Rectangle."""
        return Rectangle(width, height)

@dataclass(frozen=True)
class Square(Shape):
    """Immutable square."""

    side: float

    def __post_init__(self) -> None:
        """Validate side length."""
        if self.side < 0:
            raise ValueError("Negative side")

    def area(self) -> float:
        """Return side ** 2."""
        return float(self.side * self.side)

@dataclass(frozen=True)
class Circle(Shape):
    """Immutable circle extension."""

    radius: float

    def __post_init__(self) -> None:
        """Validate radius."""
        if self.radius < 0:
            raise ValueError("Negative radius")

    def area(self) -> float:
        """Return pi * radius ** 2."""
        return float(pi * self.radius * self.radius)

def stretch(rect: Rectangle) -> Rectangle:
    """Return 5x4 rectangle with area 20."""
    return rect.with_size(5.0, 4.0)

def total_area(shapes: list[Shape]) -> float:
    """Sum areas across shapes."""
    return sum((s.area() for s in shapes), 0.0)

def test_stretch_and_immutability() -> None:
    """Test stretch preserves LSP and immutability."""
    orig = Rectangle(2.0, 3.0)
    res = stretch(orig)
    assert orig.area() == 6.0 and res.area() == 20.0
    assert res.width == 5.0 and res.height == 4.0

def test_square_and_circle_extension() -> None:
    """Test Square and new Circle as Shape."""
    sq, c = Square(4.0), Circle(2.0)
    assert sq.area() == 16.0
    assert round(total_area([sq, c]), 2) == round(16.0 + pi * 4.0, 2)

def test_invalid_sizes() -> None:
    """Test negative sizes raise ValueError."""
    for fn in (lambda: Rectangle(-1.0, 2.0), lambda: Square(-2.0)):
        try:
            fn()
            assert False
        except ValueError:
            pass

if __name__ == "__main__":
    test_stretch_and_immutability()
    test_square_and_circle_extension()
    test_invalid_sizes()
    r = stretch(Rectangle(1.0, 2.0))
    print("Stretched area:", r.area(), "Square area:", Square(5.0).area())