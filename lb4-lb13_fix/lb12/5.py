import calendar
import re
from dataclasses import dataclass
from statistics import median


@dataclass(frozen=True)
class Stats:
    """GRASP High Cohesion: computes statistical averages."""

    def mean(self, values: list[float]) -> float:
        """Return arithmetic mean of non-empty values."""
        if not values:
            raise ValueError("Values cannot be empty")
        return round(sum(values) / len(values), 4)

    def median(self, values: list[float]) -> float:
        """Return statistical median of non-empty values."""
        if not values:
            raise ValueError("Values cannot be empty")
        return round(float(median(values)), 4)


@dataclass(frozen=True)
class TextTools:
    """GRASP High Cohesion: transforms text strings."""

    def slugify(self, text: str) -> str:
        """Convert text into lowercase hyphenated slug."""
        lowered = text.strip().lower()
        cleaned = re.sub(r"[^a-z0-9\s-]", "", lowered)
        return re.sub(r"[-\s]+", "-", cleaned).strip("-")

    def word_count(self, text: str) -> int:
        """Count whitespace-separated words in text."""
        return len(text.split())


@dataclass(frozen=True)
class Calendar:
    """GRASP High Cohesion: evaluates calendar dates."""

    def is_leap_year(self, year: int) -> bool:
        """Return True when year is a leap year."""
        if isinstance(year, bool) or year < 1:
            raise ValueError("Year must be positive integer")
        return calendar.isleap(year)

    def days_in_month(self, year: int, month: int) -> int:
        """Return number of days for year and month."""
        if isinstance(year, bool) or isinstance(month, bool) or year < 1:
            raise ValueError("Invalid year or month")
        if month < 1 or month > 12:
            raise ValueError("Month must be between 1 and 12")
        return calendar.monthrange(year, month)[1]


def run_checks() -> None:
    """Run three assert checks across Stats, TextTools, and Calendar."""
    st, txt, cal = Stats(), TextTools(), Calendar()
    assert st.mean([2.0, 4.0, 6.0]) == 4.0
    assert st.median([1.0, 9.0, 3.0]) == 3.0
    assert txt.slugify("Hello, World!") == "hello-world"
    assert txt.word_count("one two three") == 3
    assert cal.is_leap_year(2024) is True
    assert cal.days_in_month(2023, 2) == 28


if __name__ == "__main__":
    run_checks()
    s, t, c = Stats(), TextTools(), Calendar()
    print(s.mean([10, 20]), t.slugify("Task 12.5"), c.days_in_month(2024, 2))