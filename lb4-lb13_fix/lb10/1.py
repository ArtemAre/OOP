from dataclasses import asdict, dataclass, field, replace


@dataclass(order=True)
class Point:
    """Ordered 2D Cartesian point."""

    x: float
    y: float


@dataclass
class Student:
    """Student record with mutable grades list."""

    name: str
    group: str = "КН-21"
    grades: list[int] = field(default_factory=list)


def demo_point_and_student() -> None:
    """Demonstrate dataclass equality, repr, sorting, asdict, and replace."""
    pts = [Point(3, 1), Point(1, 5), Point(1, 2)]
    print("Sorted:", sorted(pts))
    st = Student("Олег", grades=[90, 95])
    st2 = replace(st, group="КН-22")
    print("Student:", st, "Replaced:", st2, "Dict:", asdict(st2))


def test_point_ordering_and_eq() -> None:
    """Verify __eq__, __repr__, and lexicographical sorting of Point."""
    p1 = Point(2.0, 3.0)
    p2 = Point(2.0, 3.0)
    p3 = Point(2.0, 4.0)
    assert p1 == p2
    assert p1 != p3
    assert "Point(" in repr(p1)
    assert sorted([p3, p1]) == [p1, p3]


def test_student_default_factory_isolation() -> None:
    """Verify default grades lists do not share state across instances."""
    s1 = Student("Ірина")
    s2 = Student("Максим")
    s1.grades.append(100)
    assert s1.group == "КН-21"
    assert s2.grades == []


def test_asdict_and_replace() -> None:
    """Verify asdict deep copy and replace non-mutation of original."""
    orig = Student("Софія", "КН-21", [85, 88])
    updated = replace(orig, grades=[92])
    data = asdict(orig)
    assert orig.grades == [85, 88]
    assert updated.grades == [92]
    assert data == {"name": "Софія", "group": "КН-21", "grades": [85, 88]}


if __name__ == "__main__":
    test_point_ordering_and_eq()
    test_student_default_factory_isolation()
    test_asdict_and_replace()
    demo_point_and_student()