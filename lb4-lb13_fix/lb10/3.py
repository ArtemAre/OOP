from dataclasses import dataclass, field
from decimal import Decimal


@dataclass
class CartItem:
    """Line item in a shopping cart."""

    name: str
    price: Decimal
    qty: int


@dataclass
class Cart:
    """Shopping cart storing line items via default_factory."""

    items: list[CartItem] = field(default_factory=list)

    def add(self, name: str, price, qty: int = 1) -> None:
        """Add or validate an item in the cart."""
        if not name.strip():
            raise ValueError("Item name cannot be empty")
        if isinstance(qty, bool) or not isinstance(qty, int) or qty <= 0:
            raise ValueError("Quantity must be a positive integer")
        amt = Decimal(str(price))
        if not amt.is_finite() or amt < 0:
            raise ValueError("Price must be a non-negative finite number")
        self.items.append(CartItem(name.strip(), amt, qty))

    def total(self) -> Decimal:
        """Return total cost across all items in the cart."""
        return sum(
            (item.price * item.qty for item in self.items),
            Decimal("0"),
        )


def test_carts_do_not_share_list() -> None:
    """Verify two Cart instances do not share their items list."""
    c1 = Cart()
    c2 = Cart()
    c1.add("Book", "12.50", 2)
    c2.add("Pen", "3.00", 1)
    assert len(c1.items) == 1 and c1.items[0].name == "Book"
    assert len(c2.items) == 1 and c2.items[0].name == "Pen"
    assert c1.items is not c2.items


def test_mutable_default_list_forbidden() -> None:
    """Verify defining items: list = [] in @dataclass raises ValueError."""
    raised = False
    try:
        @dataclass
        class BadCart:
            """Invalid dataclass with mutable default list."""

            items: list = []
    except ValueError:
        raised = True
    assert raised


def test_add_total_and_invalid_inputs() -> None:
    """Verify total() calculation and input validation."""
    cart = Cart()
    assert cart.total() == Decimal("0")
    cart.add("Coffee", 4.5, 2)
    cart.add("Tea", "2.25", 3)
    assert cart.total() == Decimal("15.75")
    for bad_name, bad_price, bad_qty in [
        ("", "10", 1),
        ("Item", "-5", 1),
        ("Item", "10", 0),
    ]:
        try:
            cart.add(bad_name, bad_price, bad_qty)
            assert False
        except ValueError:
            pass


if __name__ == "__main__":
    test_carts_do_not_share_list()
    test_mutable_default_list_forbidden()
    test_add_total_and_invalid_inputs()
    demo = Cart()
    demo.add("Notebook", "8.40", 2)
    demo.add("Marker", "1.60", 3)
    print("Items:", demo.items, "Total:", demo.total())