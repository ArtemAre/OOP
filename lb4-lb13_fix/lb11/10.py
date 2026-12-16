from dataclasses import dataclass, field
from typing import Protocol
@dataclass(frozen=True)
class User:
    """User entity."""
    email: str; password: str
class Validator(Protocol):
    """Rule protocol."""
    def validate(self, user: User) -> None: """Validate user."""
class UserRepository(Protocol):
    """User repo protocol."""
    def save(self, user: User) -> None: """Save user."""
    def exists(self, email: str) -> bool: """Check email exists."""
class Notifier(Protocol):
    """Notifier protocol."""
    def notify(self, recipient: str, message: str) -> None: """Send msg."""
@dataclass(frozen=True)
class EmailValidator:
    """Email validator."""
    def validate(self, user: User) -> None:
        """Check @ and dot."""
        if "@" not in user.email or "." not in user.email.split("@")[-1]:
            raise ValueError("Invalid email")
@dataclass(frozen=True)
class PasswordValidator:
    """Password length rule."""
    min_len: int = 8
    def validate(self, user: User) -> None:
        """Check min length."""
        if len(user.password) < self.min_len:
            raise ValueError("Weak password")
@dataclass(frozen=True)
class DomainValidator:
    """Extension rule."""
    domains: tuple[str, ...]
    def validate(self, user: User) -> None:
        """Check allowed domain."""
        if user.email.split("@")[-1] not in self.domains:
            raise ValueError("Bad domain")
@dataclass
class FakeUserRepository:
    """Fake in-memory repo."""
    users: dict[str, User] = field(default_factory=dict)
    def save(self, user: User) -> None: self.users[user.email] = user
    def exists(self, email: str) -> bool: return email in self.users
@dataclass
class FakeNotifier:
    """Fake notifier."""
    sent: list[tuple[str, str]] = field(default_factory=list)
    def notify(self, recipient: str, message: str) -> None:
        """Record message."""
        self.sent.append((recipient, message))
@dataclass
class RegistrationService:
    """Registration workflow."""
    validators: tuple[Validator, ...]
    repo: UserRepository
    notifier: Notifier
    def register(self, user: User) -> User:
        """Validate, save, notify."""
        for rule in self.validators:
            rule.validate(user)
        if self.repo.exists(user.email):
            raise ValueError("Duplicate")
        self.repo.save(user)
        self.notifier.notify(user.email, "Welcome")
        return user
def test_fakes_flow() -> None:
    """Test with fakes."""
    repo, notif = FakeUserRepository(), FakeNotifier()
    rules = (EmailValidator(), PasswordValidator(6))
    svc = RegistrationService(rules, repo, notif)
    u = svc.register(User("a@b.com", "123456"))
    assert repo.exists("a@b.com") and u.email == "a@b.com"
    assert notif.sent == [("a@b.com", "Welcome")]
def test_extension_rule() -> None:
    """Test extension rule."""
    repo, notif = FakeUserRepository(), FakeNotifier()
    rules = (EmailValidator(), DomainValidator(("kyiv.ua",)))
    svc = RegistrationService(rules, repo, notif)
    try:
        svc.register(User("x@other.com", "12345678")); assert False
    except ValueError:
        pass
    assert svc.register(User("x@kyiv.ua", "12345678")).email == "x@kyiv.ua"
def test_duplicate_rejected() -> None:
    """Test duplicate email."""
    repo, notif = FakeUserRepository(), FakeNotifier()
    svc = RegistrationService((EmailValidator(),), repo, notif)
    svc.register(User("d@m.com", "pw"))
    try:
        svc.register(User("d@m.com", "pw2")); assert False
    except ValueError:
        pass
if __name__ == "__main__":
    test_fakes_flow(); test_extension_rule(); test_duplicate_rejected()
    r, n = FakeUserRepository(), FakeNotifier()
    s = RegistrationService((EmailValidator(), PasswordValidator()), r, n)
    print(s.register(User("user@site.org", "strong_pw")), n.sent)