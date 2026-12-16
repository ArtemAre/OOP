from abc import ABC, abstractmethod


class Plugin(ABC):
    """Abstract plugin interface."""

    @property
    @abstractmethod
    def name(self) -> str:
        """Return plugin name."""

    @abstractmethod
    def run(self, data: str) -> str:
        """Transform input data."""


class UpperPlugin(Plugin):
    """Convert text to uppercase."""

    @property
    def name(self) -> str:
        """Return upper plugin name."""
        return "upper"

    def run(self, data: str) -> str:
        """Return uppercased text."""
        return data.upper()

class PrefixPlugin(Plugin):
    """Add prefix to text."""

    @property
    def name(self) -> str:
        """Return prefix plugin name."""
        return "prefix"

    def run(self, data: str) -> str:
        """Return text prefixed with [OK]."""
        return f"[OK] {data}"

class PluginManager:
    """Manage and execute registered plugins."""

    def __init__(self) -> None:
        """Initialize empty plugin list."""
        self._plugins: list[Plugin] = []

    def register(self, cls: type[Plugin]) -> None:
        """Register a Plugin subclass."""
        if not isinstance(cls, type) or not issubclass(cls, Plugin):
            raise TypeError("Expected Plugin subclass")
        self._plugins.append(cls())

    def run_all(self, data: str) -> str:
        """Run all registered plugins sequentially."""
        result = data
        for plugin in self._plugins:
            result = plugin.run(result)
        return result

def test_abstract_and_docstrings() -> None:
    """Verify Plugin cannot be instantiated and classes have docstrings."""
    try:
        Plugin()
        raise AssertionError("Expected TypeError")
    except TypeError:
        pass
    assert Plugin.__doc__ and UpperPlugin.__doc__ and PluginManager.__doc__

def test_register_validation() -> None:
    """Verify non-Plugin classes are rejected."""
    mgr = PluginManager()
    try:
        mgr.register(str)
        raise AssertionError("Expected TypeError")
    except TypeError:
        pass

def test_run_all_pipeline() -> None:
    """Verify plugins run in registration order."""
    mgr = PluginManager()
    mgr.register(UpperPlugin)
    mgr.register(PrefixPlugin)
    assert mgr.run_all("hello") == "[OK] HELLO"

def main() -> None:
    """Run tests and demonstrate plugin execution."""
    test_abstract_and_docstrings()
    test_register_validation()
    test_run_all_pipeline()
    mgr = PluginManager()
    mgr.register(PrefixPlugin)
    mgr.register(UpperPlugin)
    for plugin in mgr._plugins:
        print(plugin.name)
    print(mgr.run_all("task 7.9"))

if __name__ == "__main__":
    main()