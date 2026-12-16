from dataclasses import dataclass, field


@dataclass
class TodoItem:
    """GRASP Information Expert: holds title and done state so it can
    mark itself completed directly."""

    title: str
    done: bool = False

    def mark_done(self) -> None:
        """Mark this todo item as completed."""
        self.done = True


@dataclass
class TodoList:
    """GRASP Information Expert: owns internal todo items and knows how
    to add, complete by index, and format its own entries."""

    _items: list[TodoItem] = field(default_factory=list, repr=False)

    def add(self, title: str) -> str:
        """Append a new todo item with non-empty title."""
        cleaned = title.strip()
        if not cleaned:
            raise ValueError("Task title cannot be empty")
        self._items.append(TodoItem(title=cleaned))
        return cleaned

    def complete(self, index: int) -> str:
        """Mark 1-based item as done or raise ValueError on bad index."""
        if index < 1 or index > len(self._items):
            raise ValueError("Task index out of range")
        item = self._items[index - 1]
        item.mark_done()
        return item.title

    def render(self) -> str:
        """Format numbered list of tasks as text."""
        if not self._items:
            return "No tasks"
        lines = [
            f"{i}. [{'x' if it.done else ' '}] {it.title}"
            for i, it in enumerate(self._items, start=1)
        ]
        return "\n".join(lines)


@dataclass
class TodoController:
    """GRASP Controller: delegates UI commands (add, done, list) to
    TodoList without putting any UI logic inside the model."""

    model: TodoList = field(default_factory=TodoList)

    def handle(self, command: str) -> str:
        """Parse and dispatch command string, returning text response."""
        parts = command.strip().split(maxsplit=1)
        if not parts:
            return "Empty command"
        verb, arg = parts[0].lower(), (parts[1] if len(parts) > 1 else "")
        try:
            if verb == "add":
                return f"Added: {self.model.add(arg)}"
            if verb == "done":
                return f"Done: {self.model.complete(int(arg))}"
            if verb == "list":
                return self.model.render()
            return f"Unknown command: {verb}"
        except ValueError as exc:
            return f"Error: {exc}"


def run_ui(controller: TodoController, lines: list[str]) -> list[str]:
    """Thin UI loop passing lines to controller and collecting outputs."""
    return [controller.handle(line) for line in lines]


def run_checks() -> None:
    """Run three assert checks covering add, done, list, and errors."""
    ctrl = TodoController()
    out = run_ui(ctrl, ["add Buy milk", "add Read book", "done 1", "list"])
    assert out[0] == "Added: Buy milk" and out[2] == "Done: Buy milk"
    assert out[3] == "1. [x] Buy milk\n2. [ ] Read book"
    err_out = run_ui(ctrl, ["done 99", "done abc", "add   "])
    assert err_out[0].startswith("Error:") and err_out[2].startswith("Error:")
    assert run_ui(TodoController(), ["list"]) == ["No tasks"]


if __name__ == "__main__":
    run_checks()
    demo = TodoController()
    for resp in run_ui(demo, ["add Write tests", "done 1", "list"]):
        print(resp)