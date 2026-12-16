from dataclasses import dataclass, field
from typing import Protocol
class EditorTarget(Protocol):
    """Abstraction of an editable text buffer for Command pattern."""
    @property
    def text(self) -> str:
        """Return current text."""
    def insert_at(self, pos: int, content: str) -> None:
        """Insert content at pos."""
    def delete_range(self, start: int, length: int) -> str:
        """Delete length chars from start and return removed slice."""
class Command(Protocol):
    """Command pattern abstraction supporting execute and undo."""
    def execute(self) -> None:
        """Apply command."""
    def undo(self) -> None:
        """Revert command."""
@dataclass
class TextEditor:
    """Receiver holding editable text buffer."""
    _text: str = ""
    @property
    def text(self) -> str:
        """Return current text."""
        return self._text
    def insert_at(self, pos: int, content: str) -> None:
        """Insert content at valid position."""
        if isinstance(pos, bool) or pos < 0 or pos > len(self._text):
            raise IndexError("Position out of range")
        self._text = self._text[:pos] + content + self._text[pos:]
    def delete_range(self, start: int, length: int) -> str:
        """Delete length chars at start; return deleted slice."""
        if isinstance(start, bool) or isinstance(length, bool):
            raise ValueError("Invalid range")
        if start < 0 or start > len(self._text) or length < 0:
            raise IndexError("Invalid delete range")
        removed = self._text[start:start + length]
        self._text = self._text[:start] + self._text[start + length:]
        return removed
@dataclass
class InsertCommand:
    """Command pattern: inserts text at pos and supports undo."""
    editor: EditorTarget; pos: int; text: str
    def execute(self) -> None:
        """Insert text at pos."""
        self.editor.insert_at(self.pos, self.text)
    def undo(self) -> None:
        """Remove inserted text at pos."""
        self.editor.delete_range(self.pos, len(self.text))
@dataclass
class DeleteCommand:
    """Command pattern: deletes length chars at pos with undo."""
    editor: EditorTarget; pos: int; length: int
    _removed: str = field(default="", init=False, repr=False)
    def execute(self) -> None:
        """Delete range and save removed text."""
        self._removed = self.editor.delete_range(self.pos, self.length)
    def undo(self) -> None:
        """Restore deleted text at pos."""
        self.editor.insert_at(self.pos, self._removed)
@dataclass
class ReplaceCommand:
    """Extension command (no edits to existing code): replaces slice."""
    editor: EditorTarget; pos: int; length: int; replacement: str
    _old: str = field(default="", init=False, repr=False)
    def execute(self) -> None:
        """Replace slice with replacement."""
        self._old = self.editor.delete_range(self.pos, self.length)
        self.editor.insert_at(self.pos, self.replacement)
    def undo(self) -> None:
        """Restore original text."""
        self.editor.delete_range(self.pos, len(self.replacement))
        self.editor.insert_at(self.pos, self._old)
@dataclass
class History:
    """Command history invoker supporting execute, undo, and redo."""
    _undo: list[Command] = field(default_factory=list, repr=False)
    _redo: list[Command] = field(default_factory=list, repr=False)
    def execute(self, cmd: Command) -> None:
        """Execute command and clear redo stack."""
        cmd.execute(); self._undo.append(cmd); self._redo.clear()
    def undo(self) -> bool:
        """Undo last command if present."""
        if not self._undo:
            return False
        cmd = self._undo.pop(); cmd.undo(); self._redo.append(cmd); return True
    def redo(self) -> bool:
        """Redo last undone command if present."""
        if not self._redo:
            return False
        cmd = self._redo.pop(); cmd.execute(); self._undo.append(cmd); return True
def test_insert_delete_undo_redo() -> None:
    """Verify execute, undo, and redo for Insert and Delete."""
    ed, hist = TextEditor("Hello"), History()
    hist.execute(InsertCommand(ed, 5, " world"))
    hist.execute(DeleteCommand(ed, 0, 6))
    assert ed.text == "world" and hist.undo() is True
    assert ed.text == "Hello world" and hist.redo() is True and ed.text == "world"
def test_redo_cleared_on_new_execute() -> None:
    """Verify new execute clears redo stack."""
    ed, hist = TextEditor("abc"), History()
    hist.execute(InsertCommand(ed, 3, "d")); hist.undo()
    hist.execute(InsertCommand(ed, 3, "e"))
    assert ed.text == "abce" and hist.redo() is False
def test_extension_replace_command() -> None:
    """Verify extension command works without editing existing code."""
    ed, hist = TextEditor("foo bar"), History()
    hist.execute(ReplaceCommand(ed, 0, 3, "baz"))
    assert ed.text == "baz bar" and hist.undo() is True and ed.text == "foo bar"
if __name__ == "__main__":
    test_insert_delete_undo_redo(); test_redo_cleared_on_new_execute()
    test_extension_replace_command()
    e = TextEditor("start"); h = History()
    h.execute(InsertCommand(e, 5, "_end")); h.undo(); h.redo()
    print(e.text)