from dataclasses import dataclass, field
from typing import Protocol
class PriceRule(Protocol):
    """GRASP Protected Variations + Polymorphism: stabilizes pricing."""
    def price_for(self, base_price: float) -> float:
        """Compute seat price from base_price."""
@dataclass(frozen=True)
class Standard:
    """GRASP Polymorphism: 100% of base_price."""
    def price_for(self, base_price: float) -> float:
        """Return base_price unchanged."""
        return round(float(base_price), 2)
@dataclass(frozen=True)
class Vip:
    """GRASP Polymorphism: VIP markup via multiplier."""
    factor: float = 1.5
    def price_for(self, base_price: float) -> float:
        """Return scaled VIP price."""
        return round(float(base_price) * self.factor, 2)
@dataclass(frozen=True)
class Booking:
    """GRASP Information Expert: holds booking id, session, seat, price."""
    booking_id: str; session_id: str; seat: str; price: float
@dataclass
class Session:
    """GRASP Information Expert: owns seats and base_price."""
    session_id: str; base_price: float; seats: tuple[str, ...]
    _taken: set[str] = field(default_factory=set, repr=False)
    def __post_init__(self) -> None:
        """Validate price and non-empty seats."""
        if self.base_price < 0 or not self.seats:
            raise ValueError("Invalid session data")
    def reserve(self, seat: str) -> None:
        """Reserve free seat or raise ValueError."""
        if seat not in self.seats:
            raise ValueError(f"Unknown seat: {seat}")
        if seat in self._taken:
            raise ValueError(f"Seat taken: {seat}")
        self._taken.add(seat)
@dataclass
class BookingRepository:
    """GRASP Pure Fabrication: persists bookings separately."""
    _items: dict[str, Booking] = field(default_factory=dict, repr=False)
    def save(self, booking: Booking) -> None:
        """Save booking by id."""
        self._items[booking.booking_id] = booking
    def get(self, booking_id: str) -> Booking | None:
        """Get booking by id or None."""
        return self._items.get(booking_id)
@dataclass
class BookingController:
    """GRASP Controller + Creator: handles booking and creates Booking."""
    repo: BookingRepository = field(default_factory=BookingRepository)
    _counter: int = field(default=0, repr=False)
    def book(self, session: Session, seat: str, rule: PriceRule) -> dict:
        """Reserve seat, save booking, return ok dict."""
        try:
            session.reserve(seat)
            self._counter += 1
            b = Booking(
                f"B-{self._counter}", session.session_id, seat,
                rule.price_for(session.base_price)
            )
            self.repo.save(b)
            return {"ok": True, "booking": b}
        except ValueError as exc:
            return {"ok": False, "error": str(exc)}
def run_checks() -> None:
    """Run three assert checks for Standard, Vip, and error cases."""
    s = Session("S-1", 100.0, ("A1", "A2"))
    c = BookingController()
    r1 = c.book(s, "A1", Standard())
    r2 = c.book(s, "A2", Vip())
    assert r1["ok"] is True and r1["booking"].price == 100.0
    assert r2["ok"] is True and r2["booking"].price == 150.0
    assert c.repo.get("B-2") == r2["booking"]
    assert c.book(s, "A1", Standard())["ok"] is False
    assert c.book(s, "Z9", Standard())["ok"] is False
if __name__ == "__main__":
    run_checks()
    s = Session("S-10", 120.0, ("C1", "C2"))
    c = BookingController()
    print(c.book(s, "C1", Vip(1.5)))
    print(c.book(s, "C1", Standard()))
    print(c.book(s, "X9", Standard()))