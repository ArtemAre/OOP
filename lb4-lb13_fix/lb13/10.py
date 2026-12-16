from dataclasses import dataclass, field
from typing import Protocol
class CartListener(Protocol):
    """Observer pattern abstraction for cart events."""
    def on_cart_event(self, event: str, sku: str, qty: int) -> None: ...
class DiscountStrategy(Protocol):
    """Strategy pattern abstraction for cart discounts."""
    def apply(self, subtotal: float) -> float: ...
class ItemLine(Protocol):
    """Component abstraction for Decorator pattern lines."""
    def label(self) -> str: ...
    def total(self) -> float: ...
class CartCommand(Protocol):
    """Command pattern abstraction for cart actions with undo."""
    def execute(self) -> None: ...
    def undo(self) -> None: ...
@dataclass(frozen=True)
class Product:
    """Immutable product with net price and VAT."""
    sku: str; title: str; net_price: float; vat_rate: float
    def gross_price(self) -> float:
        return round(self.net_price * (1.0 + self.vat_rate), 2)
@dataclass(frozen=True)
class ProductFactory:
    """Factory Method pattern: creates book (7% VAT) and electronics
    (20% VAT) products with validated prices."""
    def create_book(self, sku: str, title: str, net_price: float) -> Product:
        if net_price < 0:
            raise ValueError("Negative price")
        return Product(sku, title, round(float(net_price), 2), 0.07)
    def create_electronics(
        self, sku: str, title: str, net_price: float
    ) -> Product:
        if net_price < 0:
            raise ValueError("Negative price")
        return Product(sku, title, round(float(net_price), 2), 0.20)
@dataclass(frozen=True)
class LineItem:
    """Base component in Decorator pattern for a cart line."""
    product: Product; qty: int
    def label(self) -> str:
        return f"{self.product.title} x{self.qty}"
    def total(self) -> float:
        return round(self.product.gross_price() * self.qty, 2)
@dataclass(frozen=True)
class GiftWrapDecorator:
    """Decorator pattern: optional gift wrap for any ItemLine."""
    inner: ItemLine; wrap_fee: float = 25.0
    def label(self) -> str:
        return f"{self.inner.label()} [gift wrap]"
    def total(self) -> float:
        return round(self.inner.total() + self.wrap_fee, 2)
@dataclass(frozen=True)
class PercentDiscount:
    """Strategy pattern: percentage discount on subtotal."""
    percent: float
    def apply(self, subtotal: float) -> float:
        return round(subtotal * (1.0 - self.percent / 100.0), 2)
@dataclass(frozen=True)
class FlatDiscount:
    """Strategy pattern: fixed discount on subtotal."""
    amount: float
    def apply(self, subtotal: float) -> float:
        return round(max(0.0, subtotal - self.amount), 2)
@dataclass(frozen=True)
class BundleDiscount:
    """Extension Strategy (no edits): discount above threshold."""
    threshold: float; off: float
    def apply(self, subtotal: float) -> float:
        if subtotal >= self.threshold:
            return round(max(0.0, subtotal - self.off), 2)
        return round(subtotal, 2)
@dataclass
class AuditLogListener:
    """Observer pattern: records cart events."""
    events: list[str] = field(default_factory=list)
    def on_cart_event(self, event: str, sku: str, qty: int) -> None:
        self.events.append(f"{event}:{sku}:{qty}")
@dataclass
class Cart:
    """Observer pattern subject: notifies CartListener subscribers."""
    items: dict[str, int] = field(default_factory=dict)
    _listeners: list[CartListener] = field(default_factory=list, repr=False)
    def subscribe(self, listener: CartListener) -> None:
        if not any(x is listener for x in self._listeners):
            self._listeners.append(listener)
    def _notify(self, event: str, sku: str, qty: int) -> None:
        for listener in list(self._listeners):
            listener.on_cart_event(event, sku, qty)
    def add_item(self, sku: str, qty: int) -> None:
        if qty <= 0:
            raise ValueError("Qty must be positive")
        self.items[sku] = self.items.get(sku, 0) + qty
        self._notify("add", sku, qty)
    def remove_item(self, sku: str, qty: int) -> None:
        cur = self.items.get(sku, 0)
        if qty <= 0 or qty > cur:
            raise ValueError("Invalid remove qty")
        rem = cur - qty
        if rem == 0:
            del self.items[sku]
        else:
            self.items[sku] = rem
        self._notify("remove", sku, qty)
@dataclass(frozen=True)
class AddItemCommand:
    """Command pattern: adds item to Cart with undo."""
    cart: Cart; sku: str; qty: int
    def execute(self) -> None:
        self.cart.add_item(self.sku, self.qty)
    def undo(self) -> None:
        self.cart.remove_item(self.sku, self.qty)
@dataclass(frozen=True)
class RemoveItemCommand:
    """Command pattern: removes item from Cart with undo."""
    cart: Cart; sku: str; qty: int
    def execute(self) -> None:
        self.cart.remove_item(self.sku, self.qty)
    def undo(self) -> None:
        self.cart.add_item(self.sku, self.qty)
@dataclass
class History:
    """Command pattern invoker with execute and undo."""
    _stack: list[CartCommand] = field(default_factory=list, repr=False)
    def execute(self, cmd: CartCommand) -> None:
        cmd.execute(); self._stack.append(cmd)
    def undo(self) -> bool:
        if not self._stack:
            return False
        self._stack.pop().undo(); return True
def checkout_total(lines: list[ItemLine], disc: DiscountStrategy) -> float:
    """Client code using ItemLine and DiscountStrategy abstractions."""
    return disc.apply(round(sum(x.total() for x in lines), 2))
def test_factory_decorator_strategy() -> None:
    """Test VAT rates, gift wrap Decorator, and discount Strategy."""
    fac = ProductFactory()
    b = fac.create_book("B1", "Book", 100.0)
    e = fac.create_electronics("E1", "Phone", 200.0)
    assert b.gross_price() == 107.0 and e.gross_price() == 240.0
    lines: list[ItemLine] = [
        GiftWrapDecorator(LineItem(b, 1), 13.0), LineItem(e, 1)
    ]
    assert checkout_total(lines, PercentDiscount(10.0)) == 324.0
def test_observer_and_command_undo() -> None:
    """Test Cart Observer events and History undo."""
    cart, log, hist = Cart(), AuditLogListener(), History()
    cart.subscribe(log)
    hist.execute(AddItemCommand(cart, "B1", 2))
    hist.execute(RemoveItemCommand(cart, "B1", 1))
    assert cart.items == {"B1": 1} and log.events == ["add:B1:2", "remove:B1:1"]
    assert hist.undo() is True and cart.items == {"B1": 2}
def test_extension_strategy_without_edits() -> None:
    """Test BundleDiscount extension without editing existing code."""
    fac = ProductFactory()
    lines: list[ItemLine] = [
        LineItem(fac.create_electronics("E2", "TV", 500.0), 1)
    ]
    assert checkout_total(lines, BundleDiscount(500.0, 50.0)) == 550.0
if __name__ == "__main__":
    test_factory_decorator_strategy()
    test_observer_and_command_undo()
    test_extension_strategy_without_edits()
    f = ProductFactory(); b = f.create_book("BK", "Guide", 100.0)
    c = Cart(); h = History(); h.execute(AddItemCommand(c, b.sku, 1))
    wrapped = [GiftWrapDecorator(LineItem(b, 1))]
    print(checkout_total(wrapped, FlatDiscount(15.0)), c.items)