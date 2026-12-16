from collections import defaultdict
from dataclasses import dataclass


@dataclass
class Employee:
    """Employee record with name, department, and salary."""

    name: str
    dept: str
    salary: int


def sort_by_dept_and_salary_desc(items: list[Employee]) -> list[Employee]:
    """Sort employees by department asc and salary desc."""
    return sorted(items, key=lambda e: (e.dept, -e.salary, e.name))


def group_by(items, key):
    """Yield (group_key, group_items) lazily without materializing all."""
    buckets: defaultdict = defaultdict(list)
    for item in items:
        buckets[key(item)].append(item)
    for k, grp in buckets.items():
        yield k, grp


def top_n(items, n: int, key=lambda x: x):
    """Return top n elements sorted descending by key(item)."""
    if n < 0:
        raise ValueError("n must be >= 0")
    if n == 0:
        return []
    ranked = sorted(items, key=key, reverse=True)
    return ranked[:n]


def dept_totals(items: list[Employee]) -> dict[str, int]:
    """Compute total salary per department."""
    totals: dict[str, int] = {}
    for emp in items:
        totals[emp.dept] = totals.get(emp.dept, 0) + emp.salary
    return totals


def test_sort_and_dept_totals() -> None:
    """Test sorting by dept and salary desc, plus dept_totals."""
    staff = [
        Employee("Олег", "IT", 2000),
        Employee("Анна", "IT", 3500),
        Employee("Іван", "HR", 1800),
    ]
    ordered = sort_by_dept_and_salary_desc(staff)
    assert [e.name for e in ordered] == ["Іван", "Анна", "Олег"]
    assert dept_totals(staff) == {"IT": 5500, "HR": 1800}


def test_group_by_and_lazy_gen() -> None:
    """Test group_by generator and lazy next() step."""
    staff = [
        Employee("А", "Eng", 100),
        Employee("Б", "Sales", 200),
        Employee("В", "Eng", 300),
    ]
    gen = group_by(staff, lambda e: e.dept)
    k1, g1 = next(gen)
    assert k1 == "Eng" and [x.name for x in g1] == ["А", "В"]
    rest = dict(gen)
    assert [x.name for x in rest["Sales"]] == ["Б"]


def test_top_n_and_validation() -> None:
    """Test top_n ranking and negative n error."""
    staff = [
        Employee("А", "IT", 500),
        Employee("Б", "IT", 900),
        Employee("В", "IT", 700),
    ]
    top2 = top_n(staff, 2, key=lambda e: e.salary)
    assert [e.name for e in top2] == ["Б", "В"]
    assert top_n(staff, 0, key=lambda e: e.salary) == []
    try:
        top_n(staff, -1)
        assert False
    except ValueError:
        pass


if __name__ == "__main__":
    test_sort_and_dept_totals()
    test_group_by_and_lazy_gen()
    test_top_n_and_validation()
    demo = [
        Employee("Тарас", "Ops", 1500),
        Employee("Марія", "Ops", 2200),
        Employee("Денис", "Dev", 3100),
    ]
    print("Sorted:", sort_by_dept_and_salary_desc(demo))
    print("Top 2:", top_n(demo, 2, key=lambda e: e.salary))
    print("Totals:", dept_totals(demo))