# DHT22 Weather Station & Data Logger

**Temperature and humidity with derived dew point and heat index, min/max tracking, 10-minute trend and CSV logging.**

[![Compile firmware](https://github.com/GSKverse/ece-04-dht22-weather-station/actions/workflows/compile.yml/badge.svg)](https://github.com/GSKverse/ece-04-dht22-weather-station/actions/workflows/compile.yml) ![ECE](https://img.shields.io/badge/ECE-project-0f766e) ![Arduino](https://img.shields.io/badge/-Arduino-00979D) ![C++](https://img.shields.io/badge/-C%2B%2B-00599C) ![DHT22](https://img.shields.io/badge/-DHT22-6b7280) ![License: MIT](https://img.shields.io/badge/license-MIT-green)

![System architecture](docs/architecture.svg)

## Overview

A compact indoor weather station built on the DHT22 (AM2302) digital sensor. Beyond raw readings it
computes the **dew point** with the Magnus–Tetens approximation and the **heat index**, tracks session
min/max, and estimates a **10-minute temperature trend** from a ring buffer. A button flips between
two LCD pages; every reading is logged as CSV.

### Key features

- DHT22 sampled at its 0.5 Hz maximum rate
- Dew point (Magnus formula) and heat index
- Min/max tracking and ring-buffer trend (↑ ↓ =)
- Two-page LCD UI on a single button
- Sensor-fault detection (NaN handling)
- CSV output ready for Excel or Python plotting

## Signals

![Animated signal view](docs/signals.svg)

## How it works

**Dew point** (Magnus–Tetens, valid −45 to 60 °C):

$$\gamma = \ln\frac{RH}{100} + \frac{a\,T}{b + T}, \qquad T_{dp} = \frac{b\,\gamma}{a - \gamma}, \quad a = 17.62,\ b = 243.12\,^{\circ}\mathrm{C}$$

**Heat index** combines temperature and humidity into apparent temperature (Rothfusz regression,
via the Adafruit DHT library).

**Trend:** a 30-slot ring buffer stores one sample every 20 s. Newest minus oldest over 10 minutes
gives a rising, falling or steady indicator, which is robust to the sensor's ±0.5 °C noise.

## Hardware

### Bill of materials

| Qty | Component | Purpose |
|---|---|---|
| 1 | Arduino Uno | Controller |
| 1 | DHT22 / AM2302 + 10 kΩ pull-up | Sensor |
| 1 | 16×2 LCD with I²C | Display |
| 1 | Push button | Page select |

### Wiring

![Wiring diagram](docs/wiring.svg)

<details><summary>Pin map</summary>

| Arduino pin | Module | Module pin |
|---|---|---|
| `5V` | DHT22 | VCC |
| `D4` | DHT22 | DATA |
| `GND` | DHT22 | GND |
| `D7` | Page button | Pin A |
| `GND` | Page button | Pin B |
| `5V` | LCD 16x2 I2C | VCC |
| `GND` | LCD 16x2 I2C | GND |
| `A4` | LCD 16x2 I2C | SDA |
| `A5` | LCD 16x2 I2C | SCL |

</details>

## Firmware


| Sketch | Target | Build size (avr-gcc -Os) |
|---|---|---|
| [`firmware/weather_station/weather_station.ino`](firmware/weather_station/weather_station.ino) | Arduino Uno (ATmega328P) | flash 11662 B (36%), RAM 683 B (33%) |

**Build**

```bash
arduino-cli core install arduino:avr
arduino-cli lib install "DHT sensor library"
arduino-cli lib install "Adafruit Unified Sensor"
arduino-cli lib install "LiquidCrystal I2C"
arduino-cli compile --fqbn arduino:avr:uno firmware/weather_station
```

Every push is compiled automatically by GitHub Actions ([`compile.yml`](.github/workflows/compile.yml)).

### Serial output (115200 baud)

```text
time_ms,temp_c,rh_pct,dew_point_c,heat_index_c
2000,23.4,48.1,11.8,23.1
4000,23.4,48.3,11.9,23.1
```

## Verification plan

| Test | Method | Pass criterion |
|---|---|---|
| Accuracy | Compare with a reference hygrometer for 30 min | T ±0.5 °C, RH ±3 % |
| Fault handling | Unplug DATA line | 'Sensor error' shown, no crash |
| Dew point formula | Check 25 °C / 60 % against a table | 16.7 °C ±0.2 |

## Roadmap

- [ ] SD-card logging with an RTC timestamp
- [ ] BME280 for barometric pressure forecasting

## Repository layout

```text
.github/workflows/compile.yml
.gitignore
LICENSE
README.md
docs/architecture.svg
docs/signals.svg
docs/wiring.svg
firmware/weather_station/weather_station.ino
```

---

**ECE-04 · Electronics & Communication** — ⬅️ Previous: [Ultrasonic Parking Assistant](https://github.com/GSKverse/ece-03-ultrasonic-parking-assistant) · 🏠 [All projects](https://github.com/GSKverse) · Next: [Automatic Street Light Controller](https://github.com/GSKverse/ece-05-automatic-street-light) ➡️


<sub>© 2026 Gudipudi Sravan Kumar · MIT License</sub>
