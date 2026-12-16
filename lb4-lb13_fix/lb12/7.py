from dataclasses import dataclass, field


@dataclass(frozen=True)
class Invoice:
    """GRASP Information Expert: stores invoice number and non-negative
    amount without any persistence logic."""

    number: str
    amount: float

    def __post_init__(self) -> None:
        """Validate non-empty number and non-negative amount."""
        if not self.number.strip():
            raise ValueError("Invoice number cannot be empty")
        if self.amount < 0:
            raise ValueError("Invoice amount must be non-negative")


@dataclass
class InvoiceRepository:
    """GRASP Pure Fabrication: synthetic storage repository that keeps
    persistence and aggregation separate from the Invoice domain entity."""

    _records: dict[str, Invoice] = field(default_factory=dict, repr=False)

    def save(self, invoice: Invoice) -> None:
        """Insert or replace an invoice by its number."""
        self._records[invoice.number] = invoice

    def find(self, number: str) -> Invoice | None:
        """Return matching Invoice or None when absent."""
        return self._records.get(number)

    def total_amount(self) -> float:
        """Return total sum of stored invoice amounts."""
        total_sum = sum((inv.amount for inv in self._records.values()), 0.0)
        return round(total_sum, 2)


def run_checks() -> None:
    """Run three assert checks for save, overwrite, find, and total."""
    repo = InvoiceRepository()
    assert repo.find("INV-1") is None

    repo.save(Invoice("INV-1", 100.0))
    repo.save(Invoice("INV-2", 250.5))
    assert repo.total_amount() == 350.5

    repo.save(Invoice("INV-1", 150.0))
    assert repo.find("INV-1") == Invoice("INV-1", 150.0)
    assert repo.total_amount() == 400.5


if __name__ == "__main__":
    run_checks()
    r = InvoiceRepository()
    r.save(Invoice("A-01", 500.0))
    r.save(Invoice("A-01", 600.0))
    print("Found:", r.find("A-01"), "Total:", r.total_amount())