from dataclasses import dataclass, field
from typing import Protocol
@dataclass(frozen=True)
class Employee:
    """Employee entity."""
    name: str
    role: str
    base_rate: float
class SalaryStrategy(Protocol):
    """Salary strategy interface."""
    def compute(self, emp: Employee) -> float:
        """Compute salary."""
@dataclass(frozen=True)
class JuniorSalary:
    """Junior salary strategy."""
    def compute(self, emp: Employee) -> float:
        """Return base rate."""
        return round(float(emp.base_rate), 2)
@dataclass(frozen=True)
class SeniorSalary:
    """Senior salary strategy."""
    bonus: float = 0.50
    def compute(self, emp: Employee) -> float:
        """Return rate with bonus."""
        return round(emp.base_rate * (1.0 + self.bonus), 2)
@dataclass(frozen=True)
class ArchitectSalary:
    """New extension strategy."""
    allowance: float = 1200.0
    def compute(self, emp: Employee) -> float:
        """Return rate plus allowance."""
        return round(emp.base_rate + self.allowance, 2)
class PayslipFormatter(Protocol):
    """Payslip formatter interface."""
    def format(self, emp: Employee, net: float) -> str:
        """Format payslip."""
class TextPayslipFormatter:
    """Text payslip formatter."""
    def format(self, emp: Employee, net: float) -> str:
        """Render payslip text."""
        return f"{emp.name} ({emp.role}): {net:.2f}"
class EmployeeRepository(Protocol):
    """Payroll repository interface."""
    def save(self, emp: Employee, net: float) -> None:
        """Save payroll record."""
@dataclass
class MemoryEmployeeRepository:
    """Fake in-memory repository."""
    records: dict[str, tuple[str, float]] = field(default_factory=dict)
    def save(self, emp: Employee, net: float) -> None:
        """Store record in memory."""
        self.records[emp.name] = (emp.role, net)
@dataclass
class Payroll:
    """Payroll orchestrator."""
    strategy: SalaryStrategy
    formatter: PayslipFormatter
    repo: EmployeeRepository
    def process(self, emp: Employee) -> str:
        """Calculate, save, format."""
        if emp.base_rate < 0:
            raise ValueError("Negative base_rate")
        net = self.strategy.compute(emp)
        self.repo.save(emp, net)
        return self.formatter.format(emp, net)
def test_behavior_and_fakes() -> None:
    """Test junior/senior pay, formatting, and fake repo."""
    repo, fmt = MemoryEmployeeRepository(), TextPayslipFormatter()
    e1, e2 = Employee("Олег", "jun", 1000.0), Employee("Анна", "sen", 1000.0)
    s1 = Payroll(JuniorSalary(), fmt, repo).process(e1)
    s2 = Payroll(SeniorSalary(), fmt, repo).process(e2)
    assert s1 == "Олег (jun): 1000.00" and s2 == "Анна (sen): 1500.00"
    assert repo.records["Олег"] == ("jun", 1000.0)
def test_architect_extension() -> None:
    """Test ArchitectSalary without changing existing classes."""
    repo = MemoryEmployeeRepository()
    svc = Payroll(ArchitectSalary(), TextPayslipFormatter(), repo)
    slip = svc.process(Employee("Марко", "arch", 2000.0))
    assert slip == "Марко (arch): 3200.00"
    assert repo.records["Марко"] == ("arch", 3200.0)
def test_negative_rate_error() -> None:
    """Test negative rate raises ValueError with no save."""
    repo = MemoryEmployeeRepository()
    svc = Payroll(JuniorSalary(), TextPayslipFormatter(), repo)
    try:
        svc.process(Employee("Тест", "jun", -1.0))
        assert False
    except ValueError:
        pass
    assert not repo.records
if __name__ == "__main__":
    test_behavior_and_fakes(); test_architect_extension()
    test_negative_rate_error(); r = MemoryEmployeeRepository()
    out = Payroll(SeniorSalary(), TextPayslipFormatter(), r).process(
        Employee("Ірина", "sen", 1200.0)
    )
    print(out, r.records)