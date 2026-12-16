from dataclasses import dataclass, field
@dataclass
class Member:
    """Library member."""
    name: str
@dataclass
class Book:
    """Book with private availability state."""
    title: str
    author: str
    _available: bool = field(default=True, repr=False)
    @property
    def available(self) -> bool:
        """Return whether book is available."""
        return self._available
@dataclass
class Loan:
    """Loan record owned by Library."""
    member: Member
    book: Book
class Library:
    """Library managing books, members, and owned loans."""
    def __init__(self) -> None:
        """Init books, members, and loans."""
        self._books: list[Book] = []
        self._members: list[Member] = []
        self._loans: list[Loan] = []
    def add_book(self, book: Book) -> None:
        """Aggregate an existing Book."""
        if not any(b is book for b in self._books):
            self._books.append(book)
    def register(self, member: Member) -> None:
        """Register an existing Member."""
        if not any(m is member for m in self._members):
            self._members.append(member)
    def lend(self, member: Member, title: str) -> Loan:
        """Lend available book by title to registered member."""
        if not any(m is member for m in self._members):
            raise ValueError("Member is not registered")
        matches = [b for b in self._books if b.title == title]
        if not matches:
            raise ValueError("Book not found")
        book = next((b for b in matches if b.available), None)
        if book is None:
            raise ValueError("Book is already lent out")
        book._available = False
        loan = Loan(member=member, book=book)
        self._loans.append(loan)
        return loan
    def return_book(self, loan: Loan) -> None:
        """Return lent book and close its loan record."""
        if not any(x is loan for x in self._loans):
            raise ValueError("Unknown loan record")
        self._loans = [x for x in self._loans if x is not loan]
        loan.book._available = True
def _assert_raises(fn) -> None:
    """Assert calling fn raises ValueError."""
    try:
        fn()
        assert False
    except ValueError:
        pass
def test_lend_and_return() -> None:
    """Verify lend and return update availability."""
    lib, book, m = Library(), Book("Кобзар", "Шевченко"), Member("Олена")
    lib.add_book(book); lib.register(m)
    loan = lib.lend(m, "Кобзар")
    assert loan.member is m and loan.book is book and not book.available
    lib.return_book(loan)
    assert book.available
def test_lend_errors() -> None:
    """Verify lend rejects unregistered member, missing or lent book."""
    lib, a, b = Library(), Member("Аліса"), Member("Боб")
    lib.register(a)
    _assert_raises(lambda: lib.lend(b, "1984"))
    _assert_raises(lambda: lib.lend(a, "1984"))
    lib.add_book(Book("1984", "Орвелл"))
    lib.lend(a, "1984")
    _assert_raises(lambda: lib.lend(a, "1984"))
def test_return_and_ownership() -> None:
    """Verify double return fails and external objects outlive Library."""
    book, m, lib = Book("Дюна", "Герберт"), Member("Тарас"), Library()
    lib.add_book(book); lib.register(m)
    loan = lib.lend(m, "Дюна")
    lib.return_book(loan)
    _assert_raises(lambda: lib.return_book(loan))
    del lib
    assert book.title == "Дюна" and m.name == "Тарас"
if __name__ == "__main__":
    test_lend_and_return(); test_lend_errors()
    test_return_and_ownership()
    demo = Library()
    u, bk = Member("Іван"), Book("Чистий код", "Роберт Мартін")
    demo.register(u); demo.add_book(bk)
    active = demo.lend(u, "Чистий код")
    print("Lent:", active, "Available:", bk.available)
    demo.return_book(active)
    print("Returned -> Available:", bk.available)