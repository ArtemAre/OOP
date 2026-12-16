from dataclasses import dataclass, field
from typing import Protocol
class PriceObserver(Protocol):
    """Observer pattern abstraction for stock price subscribers."""
    def on_price_change(self, symbol: str, price: float) -> None:
        """Handle price update for symbol."""
@dataclass
class PriceLogger:
    """Observer pattern: records stock price history."""
    history: list[tuple[str, float]] = field(default_factory=list)
    def on_price_change(self, symbol: str, price: float) -> None:
        """Append (symbol, price) entry to history."""
        self.history.append((symbol, round(float(price), 2)))
@dataclass
class AlertObserver:
    """Observer pattern: notifies when price exceeds threshold."""
    threshold: float
    alerts: list[str] = field(default_factory=list)
    def on_price_change(self, symbol: str, price: float) -> None:
        """Record alert if price exceeds threshold."""
        if price > self.threshold:
            self.alerts.append(f"{symbol}: {price} > {self.threshold}")
@dataclass
class DropAlertObserver:
    """Extension observer (no edits to existing code): alerts on drop."""
    floor: float
    drops: list[str] = field(default_factory=list)
    def on_price_change(self, symbol: str, price: float) -> None:
        """Record drop alert when price falls below floor."""
        if price < self.floor:
            self.drops.append(f"{symbol}: {price} < {self.floor}")
@dataclass
class Stock:
    """Observer pattern subject: maintains symbol and price, notifies
    attached observers via attach/detach."""
    symbol: str
    _price: float
    _observers: list[PriceObserver] = field(default_factory=list, repr=False)
    @property
    def price(self) -> float:
        """Return current stock price."""
        return self._price
    def attach(self, observer: PriceObserver) -> None:
        """Attach observer if not already subscribed."""
        if not any(obs is observer for obs in self._observers):
            self._observers.append(observer)
    def detach(self, observer: PriceObserver) -> None:
        """Detach observer from price notifications."""
        self._observers = [o for o in self._observers if o is not observer]
    def set_price(self, new_price: float) -> None:
        """Update stock price and notify attached observers."""
        if new_price < 0:
            raise ValueError("Price must be non-negative")
        self._price = round(float(new_price), 2)
        for obs in list(self._observers):
            obs.on_price_change(self.symbol, self._price)
def run_stock_feed(stock: Stock, prices: list[float]) -> None:
    """Client code depending only on Stock and PriceObserver abstraction."""
    for p in prices:
        stock.set_price(p)
def test_observers_and_threshold() -> None:
    """Verify PriceLogger and AlertObserver behavior on updates."""
    stk = Stock("AAPL", 100.0)
    log, alert = PriceLogger(), AlertObserver(110.0)
    stk.attach(log); stk.attach(alert)
    run_stock_feed(stk, [105.0, 115.0, 108.0])
    assert log.history == [("AAPL", 105.0), ("AAPL", 115.0), ("AAPL", 108.0)]
    assert alert.alerts == ["AAPL: 115.0 > 110.0"]
def test_detach_stops_notifications() -> None:
    """Verify detached observer no longer receives updates."""
    stk = Stock("MSFT", 50.0)
    log = PriceLogger()
    stk.attach(log)
    stk.set_price(55.0)
    stk.detach(log)
    stk.set_price(60.0)
    assert log.history == [("MSFT", 55.0)]
def test_extension_without_editing() -> None:
    """Verify new observer extension works without editing existing code."""
    stk = Stock("NVDA", 120.0)
    drop = DropAlertObserver(100.0)
    stk.attach(drop)
    run_stock_feed(stk, [95.0, 110.0])
    assert drop.drops == ["NVDA: 95.0 < 100.0"]
if __name__ == "__main__":
    test_observers_and_threshold()
    test_detach_stops_notifications()
    test_extension_without_editing()
    s = Stock("GOOG", 150.0); lg = PriceLogger(); al = AlertObserver(160.0)
    s.attach(lg); s.attach(al); run_stock_feed(s, [155.0, 165.0])
    print(lg.history, al.alerts)