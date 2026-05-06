# ESP32-C3 Relay Delay Test

This project toggles a relay input pin and measures how long it takes for the relay output feedback pin to change state.

## What It Does

- Toggles relay input every 1000 ms.
- Prints command events:
  - `Turn on relay in,`
  - `Turn off relay in,`
- Measures delay from command write to first output edge:
  - `Relay out edge delay, dt_ms=<value>`

## Pin Mapping

- `RELAY_IN_PIN = 3` (ESP32-C3 GPIO -> NPN base resistor -> transistor driver for relay `IN`)
- `RELAY_OUT_PIN = 5` (feedback/read pin)

## Current Logic

- `turnOnRelayIn()` writes `HIGH` (NPN turns on, relay `IN` is pulled to GND)
- `turnOffRelayIn()` writes `LOW` (NPN turns off, relay `IN` is released/high)

This is correct for low-level trigger relay modules when `IN` is driven by an NPN transistor.

## Wiring Notes

- Relay module `VCC` -> board `5V`
- Relay module `GND` -> board `GND`
- ESP32 `GPIO3` -> base resistor (for example 1k-4.7k) -> NPN base
- NPN emitter -> GND
- NPN collector -> relay module `IN`
- Relay contact feedback wiring:
  - `3V` -> relay `COM`
  - relay `NO` -> `GPIO5`
  - `GPIO5` -> `10k` pulldown resistor -> `GND`
- All grounds must be common.

## Build and Monitor

From project root:

```sh
platformio run -t upload
platformio device monitor
```

Monitor baud rate: `115200`.

## Tuning

In `src/main.cpp`:

- `relayInWriteIntervalMs` controls on/off period.
- `RELAY_IN_PIN` and `RELAY_OUT_PIN` can be changed to match your wiring.
