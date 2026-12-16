from dataclasses import dataclass
from typing import Protocol


class CityProvider(Protocol):
    """GRASP Low Coupling protocol: decouples Shipping from concrete
    Customer, Address, and City classes via city_name()."""

    def city_name(self) -> str:
        """Return destination city name."""


@dataclass(frozen=True)
class City:
    """GRASP Information Expert: stores city name and zone so it is the
    expert for its own city_name()."""

    name: str
    zone: str = "standard"

    def city_name(self) -> str:
        """Return this city name."""
        return self.name


@dataclass(frozen=True)
class Address:
    """GRASP Information Expert + Low Coupling: holds City and delegates
    city_name() so callers do not traverse City directly."""

    street: str
    city: City

    def city_name(self) -> str:
        """Delegate city_name() to owned City."""
        return self.city.city_name()


@dataclass(frozen=True)
class Customer:
    """GRASP Information Expert + Low Coupling: holds Address and exposes
    city_name() so Shipping never touches Address or City."""

    name: str
    address: Address

    def city_name(self) -> str:
        """Delegate city_name() to owned Address."""
        return self.address.city_name()


@dataclass(frozen=True)
class Shipping:
    """GRASP Low Coupling: computes cost(target) using only city_name(),
    keeping coupling low with Customer, Address, and City."""

    base_rate: float = 50.0
    remote_surcharge: float = 30.0

    def cost(self, target: CityProvider) -> float:
        """Return shipping cost based on target.city_name()."""
        city = target.city_name().strip()
        if not city:
            raise ValueError("City name cannot be empty")
        extra = self.remote_surcharge if city.lower() == "kyiv" else 0.0
        return round(self.base_rate + extra, 2)


@dataclass(frozen=True)
class PickupPoint:
    """GRASP Low Coupling duck-typed provider with its own city_name()."""

    _city: str

    def city_name(self) -> str:
        """Return pickup point city name."""
        return self._city


def run_checks() -> None:
    """Run three assert checks for delegation, duck typing, and errors."""
    cust = Customer("Олег", Address("Садова 1", City("Умань")))
    ship = Shipping()
    assert cust.city_name() == "Умань" and ship.cost(cust) == 50.0

    kyiv_cust = Customer("Ірина", Address("Хрещатик 10", City("Kyiv")))
    assert ship.cost(kyiv_cust) == 80.0
    assert ship.cost(PickupPoint("Львів")) == 50.0


if __name__ == "__main__":
    run_checks()
    demo = Customer("Марія", Address("Центральна 5", City("Kyiv")))
    pt = PickupPoint("Одеса")
    print("Cost:", Shipping().cost(demo), "Point:", pt.city_name())