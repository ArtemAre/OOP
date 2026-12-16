from collections.abc import Iterator, MutableMapping


def _check_qty(qty: int) -> int:
    """Validate non-negative int quantity (excluding bool)."""
    if isinstance(qty, bool) or not isinstance(qty, int) or qty < 0:
        raise ValueError("Quantity must be a non-negative int")
    return qty


class Inventory(MutableMapping):
    """MutableMapping from SKU to non-negative integer stock."""

    def __init__(self, initial: dict[str, int] | None = None) -> None:
        """Initialize inventory from optional mapping."""
        self._data: dict[str, int] = {}
        if initial:
            for sku, qty in initial.items():
                self[sku] = qty

    def __getitem__(self, sku: str) -> int:
        """Return quantity for sku or raise KeyError."""
        return self._data[sku]

    def __setitem__(self, sku: str, qty: int) -> None:
        """Set non-negative integer quantity for sku."""
        self._data[sku] = _check_qty(qty)

    def __delitem__(self, sku: str) -> None:
        """Delete sku entry or raise KeyError."""
        del self._data[sku]

    def __iter__(self) -> Iterator[str]:
        """Yield SKU keys lazily."""
        yield from self._data

    def __len__(self) -> int:
        """Return number of distinct SKUs."""
        return len(self._data)

    def total(self) -> int:
        """Return sum of all quantities."""
        return sum(self._data.values())


def test_free_mapping_ops() -> None:
    """Test get, pop, update, items, and == from MutableMapping."""
    inv = Inventory({"A1": 5, "B2": 3})
    assert inv.get("A1") == 5 and inv.get("MISSING", 0) == 0
    assert inv.pop("B2") == 3
    inv.update({"C3": 4, "A1": 7})
    assert list(inv.items()) == [("A1", 7), ("C3", 4)]
    assert inv == {"A1": 7, "C3": 4}
    assert inv == Inventory({"C3": 4, "A1": 7})


def test_total_and_validation() -> None:
    """Test total() and rejection of invalid quantities."""
    inv = Inventory({"SKU1": 10, "SKU2": 0, "SKU3": 25})
    assert inv.total() == 35
    for bad in (-1, 2.5, "3", True):
        try:
            inv["SKU1"] = bad  # type: ignore[assignment]
            assert False
        except ValueError:
            pass


def test_missing_keys_raise_key_error() -> None:
    """Test KeyError when accessing or popping missing SKU."""
    inv = Inventory({"X": 1})
    for fn in (lambda: inv["NOPE"], lambda: inv.pop("NOPE")):
        try:
            fn()
            assert False
        except KeyError:
            pass


if __name__ == "__main__":
    test_free_mapping_ops()
    test_total_and_validation()
    test_missing_keys_raise_key_error()
    shop = Inventory({"LAPTOP": 4, "MOUSE": 12})
    shop.update({"MOUSE": 15, "KEYB": 6})
    print("Items:", list(shop.items()), "Total:", shop.total())
    print("Get missing:", shop.get("CAM", -1), "Eq dict:", shop == dict(shop))