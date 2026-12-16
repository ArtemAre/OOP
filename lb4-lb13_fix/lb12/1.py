from dataclasses import dataclass, field


@dataclass(frozen=True)
class Product:
    """GRASP Information Expert: stores product name and unit price to
    validate its own price without exposing external calculators."""

    name: str
    price: float

    def __post_init__(self) -> None:
        """Validate non-negative product price."""
        if self.price < 0:
            raise ValueError("Price must be non-negative")


@dataclass(frozen=True)
class OrderLine:
    """GRASP Information Expert: holds product and qty, having all data
    needed to compute subtotal() without external helpers."""

    product: Product
    qty: int

    def __post_init__(self) -> None:
        """Validate positive item quantity."""
        if isinstance(self.qty, bool) or self.qty <= 0:
            raise ValueError("Quantity must be positive")

    def subtotal(self) -> float:
        """Compute line subtotal from product price and qty."""
        return round(self.product.price * self.qty, 2)


@dataclass
class Order:
    """GRASP Information Expert: owns order lines and discount_pct, so it
    computes total() directly without any external calculator."""

    discount_pct: float = 0.0
    _lines: list[OrderLine] = field(default_factory=list, repr=False)

    def __post_init__(self) -> None:
        """Validate discount percentage range."""
        if self.discount_pct < 0 or self.discount_pct > 100:
            raise ValueError("Discount must be between 0 and 100")

    def add_line(self, product: Product, qty: int) -> None:
        """Append a new OrderLine to the order."""
        self._lines.append(OrderLine(product=product, qty=qty))

    def total(self) -> float:
        """Compute discounted total from encapsulated order lines."""
        raw = sum((line.subtotal() for line in self._lines), 0.0)
        return round(raw * (1.0 - self.discount_pct / 100.0), 2)


def run_checks() -> None:
    """Run three assert checks for line, order, and discount."""
    book = Product("Книга", 120.0)
    pen = Product("Ручка", 25.0)
    line = OrderLine(book, 3)
    assert line.subtotal() == 360.0

    order = Order(discount_pct=10.0)
    order.add_line(book, 2)
    order.add_line(pen, 4)
    assert order.total() == 306.0

    no_disc = Order()
    no_disc.add_line(pen, 2)
    assert no_disc.total() == 50.0


if __name__ == "__main__":
    run_checks()
    demo = Order(discount_pct=15.0)
    demo.add_line(Product("Зошит", 40.0), 5)
    print("Total:", demo.total())