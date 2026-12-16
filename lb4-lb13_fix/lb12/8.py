from dataclasses import dataclass, field


@dataclass
class ChatRoom:
    """GRASP Indirection: mediates communication between ChatUser
    instances so users never reference each other directly."""

    _users: list["ChatUser"] = field(default_factory=list, repr=False)

    def join(self, user: "ChatUser") -> None:
        """Register user in room and bind user to this room."""
        if not any(u is user for u in self._users):
            self._users.append(user)
        user._set_room(self)

    def leave(self, user: "ChatUser") -> None:
        """Remove user from room and detach room reference."""
        self._users = [u for u in self._users if u is not user]
        if user._room is self:
            user._set_room(None)

    def broadcast(self, sender: "ChatUser", text: str) -> list[str]:
        """Deliver text to all users except sender; raise if outside."""
        in_room = any(u is sender for u in self._users)
        if not in_room or sender._room is not self:
            raise RuntimeError("Sender is not in the chat room")
        msg = f"{sender.name}: {text}"
        delivered: list[str] = []
        for user in self._users:
            if user is not sender:
                user._receive(msg)
                delivered.append(user.name)
        return delivered


@dataclass
class ChatUser:
    """GRASP Indirection + Information Expert: holds inbox and name
    while routing messages through ChatRoom."""

    name: str
    _room: ChatRoom | None = field(default=None, repr=False)
    _inbox: list[str] = field(default_factory=list, repr=False)

    def _set_room(self, room: ChatRoom | None) -> None:
        """Update internal room reference."""
        self._room = room

    def _receive(self, message: str) -> None:
        """Append incoming message to inbox."""
        self._inbox.append(message)

    def say(self, text: str) -> None:
        """Send text via ChatRoom; raise RuntimeError if outside."""
        if self._room is None:
            raise RuntimeError("Cannot say outside a chat room")
        self._room.broadcast(self, text)

    def messages(self) -> tuple[str, ...]:
        """Return received messages as a tuple."""
        return tuple(self._inbox)


def run_checks() -> None:
    """Run three assert checks for broadcast, leave, and RuntimeError."""
    room = ChatRoom()
    alice, bob, cara = ChatUser("Alice"), ChatUser("Bob"), ChatUser("Cara")
    room.join(alice)
    room.join(bob)
    room.join(cara)
    alice.say("Hello everyone")
    assert alice.messages() == () and bob.messages() == ("Alice: Hello everyone",)
    assert cara.messages() == ("Alice: Hello everyone",)
    room.leave(bob)
    alice.say("After Bob left")
    assert bob.messages() == ("Alice: Hello everyone",)
    assert cara.messages() == ("Alice: Hello everyone", "Alice: After Bob left")
    err_outside = False
    try:
        ChatUser("Dave").say("Hi")
    except RuntimeError:
        err_outside = True
    assert err_outside


if __name__ == "__main__":
    run_checks()
    r = ChatRoom()
    u1, u2 = ChatUser("Олег"), ChatUser("Марія")
    r.join(u1); r.join(u2); u1.say("Привіт!")
    print("Maria inbox:", u2.messages())