from dataclasses import dataclass, field
from typing import Protocol
@dataclass(frozen=True)
class Order:
    """Order entity."""
    order_id: str
    customer_email: str
    total: float
class OrderRepository(Protocol):
    """Order storage abstraction."""
    def save(self, order: Order) -> None:
        """Persist order."""
    def get(self, order_id: str) -> Order | None:
        """Load order by id."""
class Notifier(Protocol):
    """Notification abstraction."""
    def notify(self, recipient: str, message: str) -> None:
        """Send notification."""
@dataclass
class MySqlRepository:
    """MySQL adapter."""
    dsn: str
    saved: list[str] = field(default_factory=list)
    def save(self, order: Order) -> None:
        """Save to MySQL."""
        self.saved.append(f"{self.dsn}:{order.order_id}")
    def get(self, order_id: str) -> Order | None:
        """Get from MySQL."""
        return None
@dataclass
class SmtpEmailer:
    """SMTP adapter."""
    host: str
    sent: list[str] = field(default_factory=list)
    def notify(self, recipient: str, message: str) -> None:
        """Send via SMTP."""
        self.sent.append(f"{self.host}->{recipient}:{message}")
@dataclass
class OrderService:
    """Order workflow depending on abstractions."""
    repo: OrderRepository
    notifier: Notifier
    def place_order(self, order: Order) -> Order:
        """Validate, store, and notify."""
        if order.total <= 0:
            raise ValueError("Invalid order total")
        self.repo.save(order)
        self.notifier.notify(order.customer_email, f"Order {order.order_id}")
        return order
@dataclass
class InMemoryRepository:
    """Fake repository for tests."""
    orders: dict[str, Order] = field(default_factory=dict)
    def save(self, order: Order) -> None:
        """Save in dict."""
        self.orders[order.order_id] = order
    def get(self, order_id: str) -> Order | None:
        """Get from dict."""
        return self.orders.get(order_id)
@dataclass
class FakeNotifier:
    """Fake notifier for tests."""
    messages: list[tuple[str, str]] = field(default_factory=list)
    def notify(self, recipient: str, message: str) -> None:
        """Record message."""
        self.messages.append((recipient, message))
@dataclass
class SmsNotifier:
    """Extension notifier added without editing OrderService."""
    sent: list[tuple[str, str]] = field(default_factory=list)
    def notify(self, recipient: str, message: str) -> None:
        """Send SMS."""
        self.sent.append((recipient, message))
def test_fakes_behavior() -> None:
    """Test OrderService with fakes."""
    repo, notif = InMemoryRepository(), FakeNotifier()
    o = OrderService(repo, notif).place_order(Order("1", "u@test.com", 50.0))
    assert repo.get("1") == o
    assert notif.messages == [("u@test.com", "Order 1")]
def test_sms_extension() -> None:
    """Test adding SmsNotifier without changing existing code."""
    repo, sms = InMemoryRepository(), SmsNotifier()
    OrderService(repo, sms).place_order(Order("2", "+380000000", 80.0))
    assert sms.sent == [("+380000000", "Order 2")]
    assert repo.get("2") is not None
def test_validation_error() -> None:
    """Test invalid order raises ValueError with no side effects."""
    repo, notif = InMemoryRepository(), FakeNotifier()
    try:
        OrderService(repo, notif).place_order(Order("3", "x@y.com", -1.0))
        assert False
    except ValueError:
        pass
    assert not repo.orders and not notif.messages
if __name__ == "__main__":
    test_fakes_behavior(); test_sms_extension(); test_validation_error()
    r, n = InMemoryRepository(), FakeNotifier()
    print(OrderService(r, n).place_order(Order("10", "a@b.com", 99.0)), n.messages)