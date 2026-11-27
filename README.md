# Arduino Earthquake / Vibration Sensor

Piezo film sensor (LDT0-028K) into A0, with a 16-segment bar graph and "Seismic Activity" / "Earthquake" alerts on a 16x2 LCD. Started as an equipment vibration monitor and picked up a quake a few hundred miles away.

Instructable: [Earthquake / Vibration Sensor](https://www.instructables.com/Earthquake-Vibration-Sensor/)
Author: Steve Spence, KK4HFJ — <https://kk4hfj.com/>

## Contents

| Path | What it is |
|---|---|
| `firmware/SeismicSensor/SeismicSensor.ino` | Cleaned-up sketch, same wiring. Compiles in CI. |
| `legacy/seismic_2014.ino` | Step 2 sketch as published, `#include` target restored. |

## Hardware (unchanged)

| Part | Connection |
|---|---|
| LDT0-028K piezo film | + → A0, − → GND, 1 MΩ A0 → GND |
| 16x2 LCD (parallel) | RS D12, E D11, D4–D7 → D5, D4, D3, D2, RW → GND, 10 kΩ pot on VO |

Mount the film flat and firmly to the structure (or add a small tip mass) — it responds to bending, so how it's mounted matters more than the code.

## Review findings (published code)

| # | Issue | Effect | Fix |
|---|---|---|---|
| 1 | `#include` with no file name (Instructables strips `<...>`) | Compile error | `#include <LiquidCrystal.h>` |
| 2 | 27 / 19 spaces printed before the alert text | Text lands past column 16, so "Seismic Activity" and "Earthquake" **never appear** on a 16x2 | Alert printed at column 0, padded to 16 |
| 3 | One `analogRead()` per 400–900 ms | The piezo output is a short pulse; a single sample usually misses it | Peak over a 400 ms window of continuous sampling |
| 4 | `lcd.begin()` called twice, second after `createChar()` | Wasted init; on some displays the custom character is lost | One `lcd.begin()`, then `createChar()` |
| 5 | `lcd.clear()` twice per pass + `delay(500)` on alerts | Flicker; blind time doubles during an event | Redraw in place; alert held 3 s after the last event |
| 6 | Bar loop `i <= reading` | Always shows one block even at zero | Empty bar below the noise floor |

This is a vibration indicator, not a calibrated seismometer. For real quake detection near you, the [Raspberry Shake](https://raspberryshake.org/) or USGS "Did You Feel It?" are the references.

## License

MIT — see [LICENSE](LICENSE).
