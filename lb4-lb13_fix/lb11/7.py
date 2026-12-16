from dataclasses import dataclass, field
from typing import Protocol, runtime_checkable
@runtime_checkable
class Printer(Protocol):
    """Print interface."""
    def print(self, doc: str) -> str:
        """Print document."""

class Scanner(Protocol):
    """Scan interface."""
    def scan(self) -> str:
        """Scan document."""

class FaxSender(Protocol):
    """Fax interface."""
    def fax(self, number: str, doc: str) -> str:
        """Send fax."""

@dataclass
class OldPrinter:
    """Printer-only device."""
    printed: list[str] = field(default_factory=list)

    def print(self, doc: str) -> str:
        """Print document."""
        self.printed.append(doc)
        return f"printed:{doc}"

@dataclass
class MultiFunction:
    """Print, scan, and fax device."""
    printed: list[str] = field(default_factory=list)
    scanned: list[str] = field(default_factory=list)
    faxes: list[tuple[str, str]] = field(default_factory=list)

    def print(self, doc: str) -> str:
        """Print document."""
        self.printed.append(doc)
        return f"printed:{doc}"

    def scan(self) -> str:
        """Scan page."""
        page = f"scan_{len(self.scanned) + 1}"
        self.scanned.append(page)
        return page

    def fax(self, number: str, doc: str) -> str:
        """Send fax."""
        self.faxes.append((number, doc))
        return f"faxed:{doc}->{number}"

@dataclass
class FakeScanner:
    """Fake Scanner for tests."""
    pages: list[str]
    idx: int = 0

    def scan(self) -> str:
        """Yield fake page."""
        if self.idx >= len(self.pages):
            raise ValueError("No more pages")
        out = self.pages[self.idx]
        self.idx += 1
        return out

def run_print_job(printer: Printer, docs: list[str]) -> list[str]:
    """Print docs using Printer only."""
    return [printer.print(d) for d in docs]

def test_old_printer_and_job() -> None:
    """Test OldPrinter and run_print_job."""
    old = OldPrinter()
    assert isinstance(old, Printer)
    res = run_print_job(old, ["spec.pdf", "notes.txt"])
    assert res == ["printed:spec.pdf", "printed:notes.txt"]
    assert old.printed == ["spec.pdf", "notes.txt"]

def test_multifunction_and_fake() -> None:
    """Test MultiFunction and FakeScanner."""
    mfp = MultiFunction()
    assert run_print_job(mfp, ["r.pdf"]) == ["printed:r.pdf"]
    assert mfp.scan() == "scan_1"
    assert mfp.fax("555-0199", "r.pdf") == "faxed:r.pdf->555-0199"
    fake = FakeScanner(["p1", "p2"])
    assert fake.scan() == "p1" and fake.scan() == "p2"

def test_fake_scanner_empty() -> None:
    """Test empty FakeScanner raises."""
    fake = FakeScanner([])
    try:
        fake.scan()
        assert False
    except ValueError:
        pass

if __name__ == "__main__":
    test_old_printer_and_job(); test_multifunction_and_fake()
    test_fake_scanner_empty(); print(run_print_job(OldPrinter(), ["inv.pdf"]))
    m = MultiFunction()
    print(run_print_job(m, ["doc.pdf"]), m.scan(), m.fax("123", "doc.pdf"))