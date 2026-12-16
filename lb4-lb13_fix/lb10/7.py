from dataclasses import dataclass
from typing import Iterator, Optional
@dataclass
class _Node:
    """BST node."""
    key: object
    left: Optional["_Node"] = None
    right: Optional["_Node"] = None
class BST:
    """BST with insert, in, len, height, inorder yield from, min, max."""
    def __init__(self) -> None:
        """Init empty BST."""
        self._root, self._size = None, 0
    def insert(self, value) -> None:
        """Insert key without duplicates."""
        if self._root is None:
            self._root, self._size = _Node(value), 1
            return
        cur = self._root
        while True:
            if value == cur.key:
                return
            side = "left" if value < cur.key else "right"
            nxt = getattr(cur, side)
            if nxt is None:
                setattr(cur, side, _Node(value))
                self._size += 1
                return
            cur = nxt
    def __contains__(self, value) -> bool:
        """Check membership."""
        cur = self._root
        while cur is not None:
            if value == cur.key:
                return True
            cur = cur.left if value < cur.key else cur.right
        return False
    def __len__(self) -> int:
        """Return node count."""
        return self._size
    def height(self) -> int:
        """Tree height (-1 empty, 0 root)."""
        def h(n: Optional[_Node]) -> int:
            """Subtree height."""
            return -1 if n is None else 1 + max(h(n.left), h(n.right))
        return h(self._root)
    def __iter__(self) -> Iterator:
        """Inorder generator."""
        def walk(n: Optional[_Node]) -> Iterator:
            """Yield left-to-right."""
            if n is not None:
                yield from walk(n.left)
                yield n.key
                yield from walk(n.right)
        yield from walk(self._root)
    def _ext(self, attr: str):
        if self._root is None:
            raise ValueError("Empty BST")
        cur = self._root
        while getattr(cur, attr) is not None:
            cur = getattr(cur, attr)
        return cur.key
    def min(self):
        return self._ext("left")
    def max(self):
        return self._ext("right")
def test_bst() -> None:
    """Test insert, in, len, height, min, max, and inorder."""
    b = BST()
    assert len(b) == 0 and b.height() == -1
    for v in (50, 30, 70, 20, 40, 60, 80, 40):
        b.insert(v)
    assert len(b) == 7 and 40 in b and 99 not in b
    assert list(b) == [20, 30, 40, 50, 60, 70, 80]
    assert b.height() == 2 and b.min() == 20 and b.max() == 80
def test_empty_and_lazy() -> None:
    """Test empty min/max ValueError and lazy generator step."""
    e = BST()
    for fn in (e.min, e.max):
        try:
            fn()
            assert False
        except ValueError:
            pass
    it = iter(e)
    assert list(it) == []
def test_single_and_next() -> None:
    """Test single node and step-by-step generator."""
    s = BST()
    s.insert(10)
    assert s.height() == 0 and s.min() == 10 and s.max() == 10
    assert next(iter(s)) == 10
if __name__ == "__main__":
    test_bst(); test_empty_and_lazy(); test_single_and_next()
    demo = BST()
    for k in (15, 8, 22, 4, 12, 18, 30):
        demo.insert(k)
    print("Inorder:", list(demo), "min:", demo.min(), "max:", demo.max())
    print("Size:", len(demo), "Height:", demo.height())