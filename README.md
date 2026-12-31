# SlimeVR-Tracker-nRF: Lodestone

Custom SlimeNRF tracker firmware for **Stacked SmolSlime** builds (`promicro_uf2/nrf52840/stackedspi`), based on [SlimeVR/SlimeVR-Tracker-nRF](https://github.com/SlimeVR/SlimeVR-Tracker-nRF).

Lodestone adds a magnetic reed switch for power and sleep-mode control, and updates the button controls and status lights so they are easier to read and use.

> **Works with or without a reed switch installed.** You can flash Lodestone now and add reed switches later without reflashing.

---

## Key Features

- **Magnetic power switch:** Swipe a small magnet past a tracker to turn it on or off. The battery stays connected, so trackers still charge over USB-C while off. If a reed switch breaks, the button still works normally.
- **Switch sleep modes without reflashing:** Both **Wake on Motion Mode** (Auto-sleep ON) and **NoSleep Mode** (Auto-sleep OFF) are built into one `.uf2` file. Hold a magnet for 3 seconds (or use the `autosleep` serial command) to switch modes. Your choice stays saved even after turning the tracker off.
- **Safe defaults:** Starts in **Wake on Motion Mode**, and automatically turns off after 5 minutes if no receiver is found. The external magnetometer is turned off by default to prevent sensor lockups and magnet interference.
- **Safer button controls:** Single button presses while awake are ignored to prevent accidental triggers, and multi-tap bootloader mode is disabled. Enter bootloader mode intentionally with `dfu` over USB serial, or by briefly touching `RST` and `GND` twice.
- **Clearer status lights:** Consistent light patterns make it easy to see what the tracker is doing: smooth fades for power and battery, steady pulses for confirmations, rapid double-flashes when the tracker needs your attention, and fast repeated flashes for errors.

## Versioning

Lodestone uses `vX.Y.Z` versioning alongside the upstream SlimeVR base version (`0.1.4`):

- **X:** Major versions (refactors or new features)
- **Y:** Tweaks and changes to existing features
- **Z:** Bug fixes

Current version: **`v0.1.1`**

---

## Target Hardware and Wiring

- **Supported board:** `promicro_uf2/nrf52840/stackedspi` (ProMicro / SuperMini nRF52840 + SPI IMU such as ICM-45686)
- **Device name (USB / serial):** `SlimeVR SlimeNRF Lodestone Tracker`
- **Button:** Connect between `P0.06` (`006`) and `GND`
- **Magnetic reed switch (optional):** Connect between `P0.29` (`029`) and `GND` (either way round; polarity does not matter). Leaving `P0.29` disconnected is safe.

### Recommended Parts (Reed Switch Mod)

- **Reed switch (recommended):** `GPS-14A` (molded black plastic, vibration-resistant, Normally Open / Form A, `2 x 14 mm` nominal). Do not buy `GPS-14B`, which is Normally Closed. Glass `MKA-14103` (`2 x 14 mm`, Normally Open) switches also work if wrapped in heatshrink or silicone tubing.
- **Wire:** Thin flexible wire (such as `28-30 AWG` silicone wire) soldered directly to `P0.29` and `GND`.
- **Magnet:** `6 x 3 mm` or `8 x 3 mm` neodymium disc magnet (N35 to N52).

> **Mounting tip:** Place the `GPS-14A` in a printed friction-fit slot (or a small bed of hot glue) parallel to the direction you swipe the magnet, within about 1.5 to 2.0 mm of the outer case wall. Hold each wire leg near the switch body with pliers when bending it so you do not damage the seal.

### Tracker Housings (STLs)

Custom 3D-printable enclosure STLs for these Lodestone trackers are planned and will be added here eventually. They are still being refined and are not ready yet.

---

## Controls

### Magnetic Reed Switch (`P0.29`)

| Tracker State | Action | Result |
|---|---|---|
| **OFF** | Swipe a magnet past the switch | Turns **ON** and plays the power-on fade |
| **ON** | Quick swipe (under 3 seconds) | Red light fades in while the magnet is near, then fades out into **OFF** when you move the magnet away |
| **ON** | Hold the magnet near for 3 seconds | Red light fades in and stays on while held. At 3 seconds it switches sleep mode: **3 steady pulses** for Wake on Motion Mode (ON), or **4 steady pulses** for NoSleep Mode (OFF). Stays **ON** when you move the magnet away |

*Note: After the tracker turns on, wait about 2.5 seconds before swiping again to turn it off. This prevents a slow wake swipe from turning the tracker straight back off.*

### Button (`P0.06`)

| Tracker State | Action | Result |
|---|---|---|
| **OFF** | Press once | Turns **ON** |
| **OFF** | Hold for 5 seconds | Starts **Pairing Mode** |
| **ON** | Press once | Ignored (prevents accidental presses) |
| **ON** | Press twice quickly | Starts **Gyro calibration** (set the tracker still on a flat surface) |
| **ON** | Hold for 1 second | Turns **OFF** (keep holding until the red light fades out, then let go) |
| **ON** | Press 4+ times quickly | Ignored (prevents accidental bootloader mode) |

### USB Serial Commands (`115200` baud, DTR enabled)

- `info`: Shows firmware version, sensor info, calibration status, battery life, and current sleep mode (`Auto-sleep: ON (Wake on Motion Mode)` or `Auto-sleep: OFF (NoSleep Mode)`).
- `autosleep`: Switches between Wake on Motion Mode and NoSleep Mode, then plays **3 steady pulses** (ON) or **4 steady pulses** (OFF).
- `autosleep on`: Turns on Wake on Motion Mode.
- `autosleep off`: Turns on NoSleep Mode.
- `dfu`: Restarts into bootloader mode for flashing firmware.
- `calibrate` / `6-side`: Starts gyro or 6-sided calibration.

---

## Status Lights

### Blue Light (Charging)

The blue light is wired directly to the charging circuit on the board. The firmware cannot control it.

| Light | Meaning |
|---|---|
| Solid blue | Battery is charging |
| Off | Fully charged or unplugged |

### Red Light

#### Power and Battery

| Pattern | Meaning |
|---|---|
| Slow fade in, stays on briefly, quick fade out | Tracker turned on or woke up |
| Turns on bright, slow fade out to off | Tracker is turning off |
| 2 slow breaths, then off | Plugged into USB while on (turns off afterward so only the blue charging light shows) |
| Continuous slow breathing | Low battery (below 30% while unplugged) |

*A tracker that is already off charges quietly with only the blue light.*

#### Confirmations and Status

| Pattern | Meaning |
|---|---|
| 1 solid flash every 14 seconds | On and working normally |
| Fades in, then stays on while magnet is held | Magnet detected on reed switch |
| **2 steady pulses** | Calibration or pairing succeeded |
| **3 steady pulses** | Auto-sleep turned **ON** (Wake on Motion Mode) |
| **4 steady pulses** | Auto-sleep turned **OFF** (NoSleep Mode) |

#### Action Needed

| Pattern | Meaning |
|---|---|
| Repeating rapid double-flash | Set the tracker still on a flat surface for calibration |
| Solid on | Measuring calibration data (do not move the tracker) |
| Short pause, then 1 steady pulse | 6-side face saved (flip to the next side) |
| Continuous rapid flashing | Pairing mode |

#### Errors

| Pattern | Meaning |
|---|---|
| 2 rapid flashes (once) | Calibration failed or tracker moved (try again) |
| 3 rapid flashes (repeating) | Receiver not found |
| 4 rapid flashes (repeating) | Battery temperature warning |
| 5 rapid flashes (repeating) | Sensor error |
| 6 rapid flashes (repeating) | System or hardware error |

---

## Downloading and Flashing

1. Open the **[Actions](../../actions)** tab, select the latest green run, and download **`SlimeNRF_Lodestone_StackedSPI_<version>`** (for example, `SlimeNRF_Lodestone_StackedSPI_v0.1.1`).
2. Unzip the download to get `SlimeNRF_Lodestone_StackedSPI_<version>.uf2` (for example, `SlimeNRF_Lodestone_StackedSPI_v0.1.1.uf2`).
3. Plug the tracker in over USB-C and enter bootloader mode:
   - Send `dfu` in SmolSlimeConfigurator or a serial terminal, or briefly touch `RST` and `GND` twice on the board.
   - Wait for the `SLIMENRFTRK` / `NICENANO` USB drive to appear (requires bootloader `0.9.2-SlimeVR.7_nosd` or newer).
4. Copy `SlimeNRF_Lodestone_StackedSPI_<version>.uf2` onto the drive. The tracker will flash and restart automatically.
   - *Upgrading from upstream `SlimeVR-Tracker-nRF 0.1.4` keeps your existing pairing and 6-side calibration.*

---

## Upstream Docs and Hardware

- https://docs.slimevr.dev/smol-slimes
- https://github.com/SlimeVR/SlimeVR-Tracker-nRF-PCB
- https://oshwlab.com/sctanf/slimenrf3

## License

Unless otherwise specified, all code in this repository is dual-licensed under either:

- MIT License ([LICENSE-MIT](LICENSE-MIT) or https://opensource.org/license/mit/)
- Apache License, Version 2.0 ([LICENSE-APACHE](LICENSE-APACHE) or https://opensource.org/license/apache-2-0/)

at your option. This means you can select the license you prefer!

Unless you explicitly state otherwise, any contribution intentionally submitted for
inclusion in the work by you, as defined in the Apache-2.0 license, shall be dual
licensed as above, without any additional terms or conditions.

## AI Disclosure

The Lodestone firmware modifications, GitHub Actions configuration, and user guide in this fork were created with the assistance of **Google Gemini AI** on top of the upstream [SlimeVR/SlimeVR-Tracker-nRF](https://github.com/SlimeVR/SlimeVR-Tracker-nRF) firmware. Please review changes and test on a single tracker before flashing your full set.
