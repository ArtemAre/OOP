from dataclasses import dataclass, field
from typing import Protocol
class InvalidTransition(Exception):
    """Raised on forbidden order state transition."""
class OrderState(Protocol):
    """State pattern abstraction for order lifecycle states."""
    @property
    def name(self) -> str: ...
    def pay(self, order: "Order") -> None: ...
    def ship(self, order: "Order") -> None: ...
    def deliver(self, order: "Order") -> None: ...
    def cancel(self, order: "Order") -> None: ...
@dataclass(frozen=True)
class NewState:
    """State pattern: initial state; allows pay or cancel."""
    @property
    def name(self) -> str:
        return "New"
    def pay(self, order: "Order") -> None:
        order._set_state(PaidState())
    def ship(self, order: "Order") -> None:
        raise InvalidTransition("Cannot ship New")
    def deliver(self, order: "Order") -> None:
        raise InvalidTransition("Cannot deliver New")
    def cancel(self, order: "Order") -> None:
        order._set_state(CancelledState())
@dataclass(frozen=True)
class PaidState:
    """State pattern: paid state; allows ship or cancel."""
    @property
    def name(self) -> str:
        return "Paid"
    def pay(self, order: "Order") -> None:
        raise InvalidTransition("Already Paid")
    def ship(self, order: "Order") -> None:
        order._set_state(ShippedState())
    def deliver(self, order: "Order") -> None:
        raise InvalidTransition("Cannot deliver Paid")
    def cancel(self, order: "Order") -> None:
        order._set_state(CancelledState())
@dataclass(frozen=True)
class ShippedState:
    """State pattern: shipped state; allows deliver only."""
    @property
    def name(self) -> str:
        return "Shipped"
    def pay(self, order: "Order") -> None:
        raise InvalidTransition("Already Paid")
    def ship(self, order: "Order") -> None:
        raise InvalidTransition("Already Shipped")
    def deliver(self, order: "Order") -> None:
        order._set_state(DeliveredState())
    def cancel(self, order: "Order") -> None:
        raise InvalidTransition("Cannot cancel Shipped")
@dataclass(frozen=True)
class DeliveredState:
    """State pattern: terminal delivered state."""
    @property
    def name(self) -> str:
        return "Delivered"
    def pay(self, order: "Order") -> None:
        raise InvalidTransition("Already Delivered")
    def ship(self, order: "Order") -> None:
        raise InvalidTransition("Already Delivered")
    def deliver(self, order: "Order") -> None:
        raise InvalidTransition("Already Delivered")
    def cancel(self, order: "Order") -> None:
        raise InvalidTransition("Cannot cancel Delivered")
@dataclass(frozen=True)
class CancelledState:
    """State pattern: terminal cancelled state."""
    @property
    def name(self) -> str:
        return "Cancelled"
    def pay(self, order: "Order") -> None:
        raise InvalidTransition("Order Cancelled")
    def ship(self, order: "Order") -> None:
        raise InvalidTransition("Order Cancelled")
    def deliver(self, order: "Order") -> None:
        raise InvalidTransition("Order Cancelled")
    def cancel(self, order: "Order") -> None:
        raise InvalidTransition("Already Cancelled")
@dataclass(frozen=True)
class ReturnedState:
    """Extension state (no edits): terminal returned state."""
    @property
    def name(self) -> str:
        return "Returned"
    def pay(self, order: "Order") -> None:
        raise InvalidTransition("Order Returned")
    def ship(self, order: "Order") -> None:
        raise InvalidTransition("Order Returned")
    def deliver(self, order: "Order") -> None:
        raise InvalidTransition("Order Returned")
    def cancel(self, order: "Order") -> None:
        raise InvalidTransition("Order Returned")
@dataclass
class Order:
    """State pattern context: delegates actions to OrderState."""
    order_id: str
    _state: OrderState = field(default_factory=NewState)
    @property
    def status(self) -> str:
        return self._state.name
    def _set_state(self, st: OrderState) -> None:
        self._state = st
    def pay(self) -> None:
        self._state.pay(self)
    def ship(self) -> None:
        self._state.ship(self)
    def deliver(self) -> None:
        self._state.deliver(self)
    def cancel(self) -> None:
        self._state.cancel(self)
def advance_order(order: Order, action: str) -> str:
    """Client code using Order and OrderState abstraction."""
    getattr(order, action)(); return order.status
def test_happy_path_and_cancel() -> None:
    """Test flow and cancel from New or Paid."""
    o1, o2, o3 = Order("1"), Order("2"), Order("3")
    assert advance_order(o1, "cancel") == "Cancelled"
    o2.pay()
    assert advance_order(o2, "cancel") == "Cancelled"
    o3.pay(); o3.ship(); o3.deliver(); assert o3.status == "Delivered"
def test_invalid_transitions() -> None:
    """Test forbidden transitions raise InvalidTransition."""
    o = Order("4")
    for fn in (o.ship, o.deliver):
        try:
            fn(); raise AssertionError("Expected InvalidTransition")
        except InvalidTransition:
            pass
    o.pay(); o.ship()
    for fn in (o.cancel, o.pay, o.ship):
        try:
            fn(); raise AssertionError("Expected InvalidTransition")
        except InvalidTransition:
            pass
def test_extension_without_editing() -> None:
    """Test extension state without editing existing code."""
    o = Order("5"); o.pay(); o.ship(); o.deliver()
    o._set_state(ReturnedState()); assert o.status == "Returned"
if __name__ == "__main__":
    test_happy_path_and_cancel(); test_invalid_transitions()
    test_extension_without_editing()
    d = Order("100"); d.pay(); d.ship(); d.deliver()
    print(d.order_id, d.status)