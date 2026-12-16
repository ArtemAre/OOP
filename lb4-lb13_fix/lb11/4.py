from dataclasses import dataclass, field
from pathlib import Path
from typing import Protocol


@dataclass(frozen=True)
class ReportData:
    """Compute summary statistics for numeric values."""
    values: tuple[float, ...]

    def total(self) -> float:
        """Return sum of values."""
        return float(sum(self.values))

    def average(self) -> float:
        """Return arithmetic mean of values."""
        if not self.values:
            raise ValueError("Empty values")
        return self.total() / len(self.values)


class Formatter(Protocol):
    """Protocol for report formatters."""
    def format(self, data: ReportData) -> str:
        """Format report statistics."""


class TextFormatter:
    """Format ReportData as plain text."""
    def format(self, data: ReportData) -> str:
        """Render sum and avg text."""
        return f"sum={data.total():.2f}, avg={data.average():.2f}"

class CsvFormatter:
    """Format ReportData as CSV."""
    def format(self, data: ReportData) -> str:
        """Render CSV header and row."""
        return f"sum,avg\n{data.total():.2f},{data.average():.2f}"

class Saver(Protocol):
    """Protocol for saving report content."""
    def save(self, destination: str, content: str) -> None:
        """Persist content to destination."""


class FileSaver:
    """Save report text to filesystem."""
    def save(self, destination: str, content: str) -> None:
        """Write UTF-8 text to file."""
        Path(destination).write_text(content, encoding="utf-8")

@dataclass
class MemorySaver:
    """In-memory Saver fake for testing."""
    storage: dict[str, str] = field(default_factory=dict)

    def save(self, destination: str, content: str) -> None:
        """Store content in memory dict."""
        self.storage[destination] = content

def build_report(
    values: list[float], formatter: Formatter, saver: Saver, dest: str
) -> str:
    """Compute stats, format output, and save via saver."""
    output = formatter.format(ReportData(tuple(values)))
    saver.save(dest, output)
    return output


def test_text_and_memory_saver() -> None:
    """Verify stats, text format, and MemorySaver preserve behavior."""
    saver = MemorySaver()
    res = build_report([10, 20, 30], TextFormatter(), saver, "r.txt")
    assert res == "sum=60.00, avg=20.00"
    assert saver.storage == {"r.txt": "sum=60.00, avg=20.00"}


def test_csv_formatter_extension() -> None:
    """Verify CsvFormatter extends output without changing ReportData."""
    saver = MemorySaver()
    res = build_report([5, 15], CsvFormatter(), saver, "r.csv")
    assert res == "sum,avg\n20.00,10.00" and saver.storage["r.csv"] == res


def test_empty_average_raises() -> None:
    """Verify empty ReportData raises ValueError on average."""
    try:
        ReportData(()).average()
        assert False
    except ValueError:
        pass

if __name__ == "__main__":
    test_text_and_memory_saver()
    test_csv_formatter_extension()
    test_empty_average_raises()
    mem = MemorySaver()
    print(build_report([4, 8, 12], TextFormatter(), mem, "out.txt"))
    print(build_report([4, 8, 12], CsvFormatter(), mem, "out.csv"))