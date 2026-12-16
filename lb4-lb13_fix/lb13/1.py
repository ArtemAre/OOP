from dataclasses import dataclass, field
from typing import Any, Protocol
class ConfigStore(Protocol):
    """Abstraction for reading and writing config values."""
    def set(self, key: str, value: Any) -> None:
        """Store config value by key."""
    def get(self, key: str, default: Any = None) -> Any:
        """Return value for key or default."""
@dataclass
class _ConfigData:
    """Internal mutable storage backing AppConfig."""
    _values: dict[str, Any] = field(default_factory=dict)
class AppConfig:
    """Singleton pattern: single shared config object with reset()."""
    _instance: "AppConfig | None" = None
    _state: _ConfigData
    def __new__(cls) -> "AppConfig":
        """Return single instance, creating it on first call."""
        if cls._instance is None:
            obj = super().__new__(cls)
            obj._state = _ConfigData()
            cls._instance = obj
        return cls._instance
    def set(self, key: str, value: Any) -> None:
        """Set config value for non-empty key."""
        if not key or not key.strip():
            raise ValueError("Empty config key")
        self._state._values[key] = value
    def get(self, key: str, default: Any = None) -> Any:
        """Get config value or default."""
        return self._state._values.get(key, default)
    @classmethod
    def reset(cls) -> None:
        """Clear stored state and reset Singleton for tests."""
        if cls._instance is not None:
            cls._instance._state._values.clear()
        cls._instance = None
@dataclass
class EnvConfigOverride:
    """Extension (no edit to existing code) over ConfigStore."""
    base: ConfigStore
    overrides: dict[str, Any] = field(default_factory=dict)
    def set(self, key: str, value: Any) -> None:
        """Set override in this store."""
        self.overrides[key] = value
    def get(self, key: str, default: Any = None) -> Any:
        """Return override if set, else delegate to base."""
        return self.overrides.get(key, self.base.get(key, default))
def read_timeout(store: ConfigStore) -> int:
    """Client code depending only on ConfigStore abstraction."""
    return int(store.get("timeout", 30))
def test_singleton_identity() -> None:
    """Verify two AppConfig calls return one instance."""
    AppConfig.reset()
    c1, c2 = AppConfig(), AppConfig()
    assert c1 is c2
    c1.set("env", "test")
    assert c2.get("env") == "test" and c2.get("nope", "def") == "def"
def test_reset_behavior() -> None:
    """Verify reset() clears state and creates a fresh object."""
    AppConfig.reset()
    c = AppConfig()
    c.set("retries", 2)
    AppConfig.reset()
    fresh = AppConfig()
    assert fresh.get("retries") is None and fresh is not c
def test_extension_without_editing() -> None:
    """Verify extension works via abstraction without editing code."""
    AppConfig.reset()
    c = AppConfig()
    c.set("timeout", 20)
    ext = EnvConfigOverride(base=c, overrides={"timeout": 5})
    assert read_timeout(c) == 20 and read_timeout(ext) == 5
if __name__ == "__main__":
    test_singleton_identity()
    test_reset_behavior()
    test_extension_without_editing()
    AppConfig.reset()
    cfg = AppConfig()
    cfg.set("host", "127.0.0.1")
    print("Same:", cfg is AppConfig(), "Host:", cfg.get("host"))