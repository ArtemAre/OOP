from dataclasses import dataclass, field


@dataclass(frozen=True)
class Enrollment:
    """GRASP Information Expert: holds student and course_title so it
    validates its own fields and represents a single enrollment."""

    student: str
    course_title: str

    def __post_init__(self) -> None:
        """Validate non-empty student identifier."""
        if not self.student.strip():
            raise ValueError("Student name cannot be empty")


@dataclass
class Course:
    """GRASP Creator: creates Enrollment instances in enroll() because
    Course contains, records, and manages its enrolled students."""

    title: str
    capacity: int
    _enrollments: list[Enrollment] = field(default_factory=list, repr=False)

    def __post_init__(self) -> None:
        """Validate course title and non-negative capacity."""
        if not self.title.strip():
            raise ValueError("Course title cannot be empty")
        if isinstance(self.capacity, bool) or self.capacity < 0:
            raise ValueError("Capacity must be non-negative")

    def enroll(self, student: str) -> Enrollment:
        """Create and record Enrollment or raise ValueError."""
        cleaned = student.strip()
        if not cleaned:
            raise ValueError("Student name cannot be empty")
        if any(e.student == cleaned for e in self._enrollments):
            raise ValueError("Duplicate enrollment")
        if len(self._enrollments) >= self.capacity:
            raise ValueError("Course capacity exceeded")
        record = Enrollment(student=cleaned, course_title=self.title)
        self._enrollments.append(record)
        return record

    def students(self) -> tuple[str, ...]:
        """Return enrolled students as a tuple without exposing list."""
        return tuple(e.student for e in self._enrollments)


def run_checks() -> None:
    """Run three assert checks for enrollment, tuple, and errors."""
    course = Course("Algorithms", 2)
    e1 = course.enroll("Alice")
    course.enroll("Bob")
    assert e1.course_title == "Algorithms" and e1.student == "Alice"
    assert course.students() == ("Alice", "Bob")

    dup_raised = False
    try:
        course.enroll("Alice")
    except ValueError:
        dup_raised = True
    assert dup_raised

    full_raised = False
    try:
        course.enroll("Charlie")
    except ValueError:
        full_raised = True
    assert full_raised


if __name__ == "__main__":
    run_checks()
    c = Course("C++ Systems", 3)
    c.enroll("Іван")
    c.enroll("Олена")
    print("Students:", c.students())