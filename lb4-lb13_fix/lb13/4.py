from dataclasses import dataclass
from typing import Protocol
class TemperatureSensor(Protocol):
    """Target abstraction exposing temperature in Celsius."""
    def celsius(self) -> float:
        """Return current temperature in Celsius."""
class Logger(Protocol):
    """Target abstraction for writing log messages."""
    def log(self, msg: str) -> None:
        """Write a log message."""
@dataclass(frozen=True)
class LegacySensor:
    """Third-party sensor returning temperature in Fahrenheit."""
    fahrenheit_value: float
    def read_fahrenheit(self) -> float:
        """Read raw Fahrenheit value from legacy hardware."""
        return self.fahrenheit_value
@dataclass
class OldLogger:
    """Third-party logger writing level and text lines."""
    entries: list[str]
    def write_line(self, level: str, text: str) -> None:
        """Append formatted level and text line."""
        self.entries.append(f"[{level}] {text}")
@dataclass(frozen=True)
class SensorAdapter:
    """Adapter pattern: adapts LegacySensor to TemperatureSensor."""
    adaptee: LegacySensor
    def celsius(self) -> float:
        """Convert Fahrenheit reading from LegacySensor to Celsius."""
        raw_f = self.adaptee.read_fahrenheit()
        return round((raw_f - 32.0) * 5.0 / 9.0, 2)
@dataclass(frozen=True)
class LoggerAdapter:
    """Adapter pattern: adapts OldLogger to Logger interface."""
    adaptee: OldLogger
    level: str = "INFO"
    def log(self, msg: str) -> None:
        """Forward msg to OldLogger.write_line with configured level."""
        self.adaptee.write_line(self.level, msg)
@dataclass(frozen=True)
class KelvinSensor:
    """Extension implementing TemperatureSensor without edits."""
    kelvin: float
    def celsius(self) -> float:
        """Convert Kelvin reading to Celsius."""
        return round(self.kelvin - 273.15, 2)
def report_reading(sensor: TemperatureSensor, out: Logger) -> float:
    """Client code depending only on abstractions."""
    val = sensor.celsius()
    out.log(f"Temp={val}C")
    return val
def test_sensor_adapter() -> None:
    """Verify Fahrenheit-to-Celsius conversion via SensorAdapter."""
    buf: list[str] = []
    lg = LoggerAdapter(OldLogger(buf), level="WARN")
    temp = report_reading(SensorAdapter(LegacySensor(68.0)), lg)
    assert temp == 20.0 and buf == ["[WARN] Temp=20.0C"]
def test_logger_adapter_default_level() -> None:
    """Verify LoggerAdapter forwards messages with default level."""
    buf: list[str] = []
    lg = LoggerAdapter(OldLogger(buf))
    lg.log("started")
    assert buf == ["[INFO] started"]
def test_extension_without_editing() -> None:
    """Verify new sensor extension works without editing existing code."""
    buf: list[str] = []
    lg = LoggerAdapter(OldLogger(buf))
    assert report_reading(KelvinSensor(298.15), lg) == 25.0
    assert buf == ["[INFO] Temp=25.0C"]
if __name__ == "__main__":
    test_sensor_adapter()
    test_logger_adapter_default_level()
    test_extension_without_editing()
    logs: list[str] = []
    val = report_reading(
        SensorAdapter(LegacySensor(77.0)), LoggerAdapter(OldLogger(logs))
    )
    print(val, logs)