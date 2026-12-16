from dataclasses import dataclass, field
from typing import Protocol
class RateProvider(Protocol):
    """GRASP Protected Variations: stabilizes rate lookup behind a fixed
    interface so sources and caching change without touching clients."""
    def rate(self, src: str, dst: str) -> float:
        """Return positive conversion factor from src to dst."""
@dataclass(frozen=True)
class FixedRates:
    """GRASP Protected Variations: provides deterministic currency rates
    while hiding internal rate table storage."""
    rates: dict[tuple[str, str], float]
    def rate(self, src: str, dst: str) -> float:
        """Return rate for (src, dst) pair or raise ValueError."""
        key = (src.upper(), dst.upper())
        if key[0] == key[1]:
            return 1.0
        if key not in self.rates:
            raise ValueError(f"Unknown rate for {key[0]}->{key[1]}")
        val = float(self.rates[key])
        if val <= 0:
            raise ValueError("Rate must be positive")
        return val
@dataclass
class CachedRates:
    """GRASP Protected Variations: wraps any RateProvider to cache rates
    and count upstream calls without changing client code."""
    upstream: RateProvider
    _cache: dict[tuple[str, str], float] = field(
        default_factory=dict, repr=False
    )
    _calls: int = field(default=0, repr=False)
    @property
    def upstream_calls(self) -> int:
        """Return count of actual upstream calls."""
        return self._calls
    def rate(self, src: str, dst: str) -> float:
        """Return cached rate or fetch once from upstream."""
        key = (src.upper(), dst.upper())
        if key not in self._cache:
            self._cache[key] = self.upstream.rate(key[0], key[1])
            self._calls += 1
        return self._cache[key]
@dataclass(frozen=True)
class Money:
    """GRASP Protected Variations + Information Expert: holds amount and
    currency and converts via RateProvider."""
    amount: float
    currency: str
    def __post_init__(self) -> None:
        """Validate non-empty currency code."""
        if not self.currency.strip():
            raise ValueError("Currency cannot be empty")
    def convert(self, to: str, provider: RateProvider) -> "Money":
        """Convert Money to target currency via provider."""
        target = to.strip().upper()
        if not target:
            raise ValueError("Target currency cannot be empty")
        factor = provider.rate(self.currency, target)
        return Money(amount=round(self.amount * factor, 2), currency=target)
def run_checks() -> None:
    """Run three assert checks for FixedRates, CachedRates, and Money."""
    base = FixedRates({("USD", "UAH"): 41.0, ("EUR", "USD"): 1.1})
    assert Money(10.0, "usd").convert("uah", base) == Money(410.0, "UAH")
    cached = CachedRates(base)
    assert Money(2.0, "usd").convert("uah", cached) == Money(82.0, "UAH")
    assert Money(5.0, "usd").convert("uah", cached) == Money(205.0, "UAH")
    assert cached.upstream_calls == 1
    assert Money(100.0, "eur").convert("usd", cached) == Money(110.0, "USD")
    assert cached.upstream_calls == 2
if __name__ == "__main__":
    run_checks()
    src_rates = FixedRates({("USD", "UAH"): 41.5})
    wrap = CachedRates(src_rates)
    first = Money(20.0, "USD").convert("UAH", wrap)
    second = Money(30.0, "USD").convert("UAH", wrap)
    print(first, second, "upstream_calls:", wrap.upstream_calls)