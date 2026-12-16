from dataclasses import dataclass
from enum import Enum, IntEnum


class Status(Enum):
    """Task status."""
    TODO = "todo"
    DOING = "doing"
    DONE = "done"


class Priority(IntEnum):
    """Numeric task priority."""
    LOW = 1
    MEDIUM = 2
    HIGH = 3


@dataclass
class Task:
    """Task record."""
    title: str
    priority: Priority = Priority.MEDIUM
    status: Status = Status.TODO

    def advance(self) -> Status:
        """Advance status."""
        if self.status is Status.TODO:
            self.status = Status.DOING
        elif self.status is Status.DOING:
            self.status = Status.DONE
        return self.status


def by_status(tasks, status: Status):
    """Yield tasks lazily."""
    for task in tasks:
        if task.status is status:
            yield task


def next_task(tasks):
    """Highest priority open task."""
    pending = [t for t in tasks if t.status is not Status.DONE]
    if not pending:
        return None
    return max(pending, key=lambda t: t.priority)


def test_advance_and_by_status() -> None:
    """Test advance and filter."""
    t = Task("Tests", Priority.HIGH)
    assert t.advance() is Status.DOING and t.advance() is Status.DONE
    assert t.advance() is Status.DONE
    items = [t, Task("Plan", Priority.LOW, Status.TODO)]
    assert list(by_status(items, Status.DONE)) == [t]


def test_next_task_and_empty() -> None:
    """Test priority selection."""
    t1 = Task("Docs", Priority.LOW, Status.TODO)
    t2 = Task("Ship", Priority.HIGH, Status.DONE)
    t3 = Task("Bug", Priority.HIGH, Status.DOING)
    assert next_task([t1, t2, t3]) is t3
    assert next_task([t2]) is None


def test_by_status_laziness() -> None:
    """Test lazy generator step."""
    seen: list[str] = []

    def src():
        """Yield sample tasks."""
        for x in (
            Task("A", Priority.LOW, Status.TODO),
            Task("B", Priority.HIGH, Status.TODO),
        ):
            seen.append(x.title)
            yield x

    gen = by_status(src(), Status.TODO)
    assert seen == [] and next(gen).title == "A" and seen == ["A"]


if __name__ == "__main__":
    test_advance_and_by_status()
    test_next_task_and_empty()
    test_by_status_laziness()
    board = [
        Task("Parser", Priority.MEDIUM, Status.DOING),
        Task("Lexer", Priority.HIGH, Status.DONE),
        Task("Opt", Priority.HIGH, Status.TODO),
    ]
    print("Next:", next_task(board))
    print("Doing:", list(by_status(board, Status.DOING)))