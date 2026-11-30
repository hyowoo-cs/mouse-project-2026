# Mouse Project (2026 version)

A temperature-controlled smart mouse for people with hyperhidrosis or cold hands. Sensors in the mouse track hand temperature and heart rate; an Arduino drives a Peltier element and fan to cool or warm the hand, and a Raspberry Pi exposes status and controls over a small web API.

## Architecture

```
[Client / browser] <--HTTP--> [Raspberry Pi: Flask server] <--Serial--> [Arduino]
                                                                  |-- DS18B20 temperature sensor
                                                                  |-- Heart-rate sensor
                                                                  |-- Peltier element + fan
```

## What's here

| Path | Purpose |
|---|---|
| `arduino/smart_mouse.ino` | Reads temperature and heart rate, runs the cooling/heating control loop, exchanges data and commands over serial |
| `raspberry_pi/server.py` | Flask server: reads Arduino data on a background thread and serves status and control endpoints |
| `docs/hardware.md` | Hardware components and wiring notes |

## Run

1. Flash `arduino/smart_mouse.ino` to the Arduino (libraries: OneWire, DallasTemperature).
2. On the Raspberry Pi:
   ```bash
   pip install -r raspberry_pi/requirements.txt
   python raspberry_pi/server.py
   ```

## Status

2026 version of an ongoing personal hardware project.
