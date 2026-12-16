from abc import ABC, abstractmethod


class Readable(ABC):
    """Abstract interface for readable sources."""

    @abstractmethod
    def read(self) -> str:
        """Read text content."""


class Writable(ABC):
    """Abstract interface for writable targets."""

    @abstractmethod
    def write(self, text: str) -> None:
        """Write text content."""


class MemoryFile(Readable, Writable):
    """In-memory file supporting read and write."""

    def __init__(self, content: str = "") -> None:
        """Initialize memory file buffer."""
        self._buf = content

    def read(self) -> str:
        """Return stored text."""
        return self._buf

    def write(self, text: str) -> None:
        """Overwrite stored text."""
        self._buf = text


class ReadOnlyFile(Readable):
    """Read-only source implementing Readable."""

    def __init__(self, content: str) -> None:
        """Initialize read-only content."""
        self._data = content

    def read(self) -> str:
        """Return read-only content."""
        return self._data


def copy(src: object, dst: object) -> None:
    """Copy text from Readable src to Writable dst."""
    if not isinstance(src, Readable):
        raise TypeError("Source must be Readable")
    if not isinstance(dst, Writable):
        raise TypeError("Destination must be Writable")
    dst.write(src.read())

def test_abstract_and_docstrings() -> None:
    """Verify abstract TypeError and docstrings."""
    for cls in (Readable, Writable):
        try:
            cls()
            raise AssertionError("Expected TypeError")
        except TypeError:
            pass
    assert Readable.__doc__ and Writable.__doc__
    assert MemoryFile.__doc__ and ReadOnlyFile.__doc__ and copy.__doc__

def test_copy_valid_sources() -> None:
    """Verify copying between valid Readable and Writable objects."""
    ro = ReadOnlyFile("hello world")
    mem_a = MemoryFile()
    mem_b = MemoryFile()
    copy(ro, mem_a)
    assert mem_a.read() == "hello world"
    copy(mem_a, mem_b)
    assert mem_b.read() == "hello world"

def test_copy_type_errors() -> None:
    """Verify TypeError on invalid source or destination."""
    mem = MemoryFile("abc")
    ro = ReadOnlyFile("xyz")
    for s, d in ((mem, ro), ("raw", mem), (ro, "raw")):
        try:
            copy(s, d)
            raise AssertionError("Expected TypeError")
        except TypeError:
            pass

def main() -> None:
    """Run tests and demonstrate copy."""
    test_abstract_and_docstrings()
    test_copy_valid_sources()
    test_copy_type_errors()
    src_ro = ReadOnlyFile("stream data")
    target = MemoryFile()
    copy(src_ro, target)
    print(type(src_ro).__name__, "->", type(target).__name__, target.read())


if __name__ == "__main__":
    main()