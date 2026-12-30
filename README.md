# SlimeVR-Tracker-nRF: Lodestone

Custom SlimeNRF tracker firmware for **Stacked SmolSlime** builds (`promicro_uf2/nrf52840/stackedspi`), based on [SlimeVR/SlimeVR-Tracker-nRF](https://github.com/SlimeVR/SlimeVR-Tracker-nRF).

Lodestone adds a magnetic reed switch for power and sleep-mode control, and overhauls the button and LED interactions for a more coherent user experience.

> **Works with or without a reed switch installed.** `P0.29` uses an internal pull-up, so you can flash Lodestone now and add reed switches later without reflashing.

---

## Key Features

- **Magnetic power toggle (`P0.29` to `GND`):** Swipe a small magnet past a tracker to turn it on or off. The battery stays connected so trackers still charge over USB-C while off. If a reed switch breaks open, the tactile button still works normally.
- **On-the-fly sleep mode toggle (saved in flash):** Both **Wake on Motion Mode** (Auto-sleep ON) and **NoSleep Mode** (Auto-sleep OFF) are built into one `.uf2`. Hold a magnet for 3 seconds (or use the `autosleep` serial command) to switch modes.
- **Safe defaults:** Defaults to **Wake on Motion Mode** with a 5-minute no-receiver shutdown in both modes. The external magnetometer is disabled by default (`CONFIG_SENSOR_USE_MAG=n`) to avoid ICM-45686 `INT1` lockups and interference from magnets.
- **Overhauled button controls (`SW0` on `P0.06`):** Single presses while awake are ignored to prevent accidental triggers, and multi-tap DFU is disabled. Enter DFU intentionally with `dfu` over USB serial or by double-shorting `RST` and `GND`.
- **Overhauled LED language:** Smooth fades for power and battery, steady pulses for confirmations, rapid double-flashes when the tracker needs your attention, and fast repeated flash codes for errors.

---

## Target Hardware and Wiring

- **Board target:** `promicro_uf2/nrf52840/stackedspi` (ProMicro / SuperMini nRF52840 + SPI IMU such as ICM-45686 with `INT1` on `P0.02` and external 32.768 kHz clock control on `P1.11`)
- **USB / serial boot banner:** `SlimeVR SlimeNRF Lodestone Tracker`
- **Tactile button (`SW0`):** `P0.06` (`006`) to `GND`
- **Magnetic reed switch (optional):** `P0.29` (`029`) to `GND` (polarity does not matter)

### Recommended Parts (Reed Switch Mod)

- **Reed switch (recommended):** `GPS-14A` (molded black plastic, vibration-resistant, Normally Open / Form A, `2 x 14 mm` nominal). Avoid `GPS-14B`, which is Normally Closed. Glass `MKA-14103` (`2 x 14 mm`, NO) switches also work if cushioned in heatshrink or silicone tubing.
- **Wire:** Thin flexible wire (such as `28-30 AWG` silicone wire) direct-wired to `P0.29` and `GND`.
- **Magnet wand:** `6 x 3 mm` or `8 x 3 mm` neodymium disc (N35-N52).

> **Mounting tip:** Mount the `GPS-14A` in a printed friction-fit slot (or a small hot-glue bed) parallel to your swipe direction, within about 1.5-2.0 mm of the outer wall. Support each lead near the body with pliers when bending so you do not stress the seal.

### Tracker Housings (STLs)

Custom 3D-printable enclosure STLs for these Lodestone trackers are planned and will be added here eventually. They are still being refined and are not ready yet.

---

## Controls

### Magnetic Reed Switch (`P0.29`)

| Tracker State | Action | Result |
|---|---|---|
| **OFF** | Swipe magnet | Turns **ON** and plays the power-on fade |
| **ON** | Quick swipe (under 3 s) | Red LED fades in on contact, then fades out into **OFF** when you remove the magnet |
| **ON** | Hold 3 seconds | Red LED fades in and stays on while held. At 3 s it toggles sleep mode: **3 steady pulses** for Wake on Motion Mode (ON), or **4 steady pulses** for NoSleep Mode (OFF). Stays ON when you remove the magnet |

*Debounce is 50 ms. A 2.5 s boot lockout stops a slow wake swipe from turning the tracker straight back off.*

### Tactile Button (`SW0` on `P0.06`)

| Tracker State | Action | Result |
|---|---|---|
| **OFF** | 1 press | Turns **ON** |
| **OFF** | Hold 5 seconds | Enters **Pairing Mode** |
| **ON** | 1 press | Ignored |
| **ON** | 2 quick presses | Starts **Gyro ZRO calibration** (place tracker still on a flat surface) |
| **ON** | Hold 1 second | Turns **OFF** (keep holding until the LED fades out, then release) |
| **ON** | 4+ quick presses | Ignored (no accidental DFU) |

### USB Serial Commands (`115200` baud, DTR enabled)

- `info`: Shows firmware version, IMU info, calibration matrices, battery runtime, and current sleep mode (`Auto-sleep: ON (Wake on Motion Mode)` or `Auto-sleep: OFF (NoSleep Mode)`).
- `autosleep`: Toggles Wake on Motion Mode and NoSleep Mode, then plays **3 steady pulses** (ON) or **4 steady pulses** (OFF).
- `autosleep on`: Enables Wake on Motion Mode (also turns on `use_imu_timeout` and `use_active_timeout`).
- `autosleep off`: Enables NoSleep Mode.
- `dfu`: Reboots into UF2 bootloader mode.
- `calibrate` / `6-side`: Starts ZRO or 6-sided accelerometer calibration.

---

## Status LED Reference

### Blue LED (Charging)

The blue LED is wired directly to the charger chip on the board. Firmware cannot control it.

| State | Meaning |
|---|---|
| Solid blue | Battery is charging |
| Off | Fully charged or unplugged |

### Red LED

#### Power and Battery

| Pattern | Meaning |
|---|---|
| Slow fade in, stays on briefly, quick fade out | Tracker turned on or woke up |
| Turns on bright, slow fade out to off | Tracker is turning off |
| 2 slow breaths, then off | Plugged into USB while on (turns off afterward so only the blue charging LED shows) |
| Continuous slow breathing | Low battery (below 30% while unplugged) |

*A tracker that is already off charges silently with only the blue LED.*

#### Confirmations and Status

| Pattern | Meaning |
|---|---|
| 1 solid flash every 14 seconds | On and working normally |
| Fade in, then stays on while magnet is held | Magnet detected on reed switch |
| **2 steady pulses** | Calibration or pairing succeeded |
| **3 steady pulses** | Auto-sleep turned **ON** (Wake on Motion Mode) |
| **4 steady pulses** | Auto-sleep turned **OFF** (NoSleep Mode) |

#### Action Needed

| Pattern | Meaning |
|---|---|
| Repeating rapid double-flash | Waiting for tracker to sit still (ZRO or 6-side calibration) |
| Solid on | Sampling calibration data (do not move) |
| Short pause, then 1 steady pulse | 6-side face saved (flip to next side) |
| Continuous rapid flashing | Pairing mode |

#### Errors

| Pattern | Meaning |
|---|---|
| 2 rapid flashes (once) | Calibration failed or moved (retry) |
| 3 rapid flashes (repeating) | Receiver not found |
| 4 rapid flashes (repeating) | Charger temperature warning |
| 5 rapid flashes (repeating) | Sensor / IMU error |
| 6 rapid flashes (repeating) | System / hardware error |

---

## Downloading and Flashing

1. Open the **[Actions](../../actions)** tab, select the latest green run, and download **`SlimeNRF_Lodestone_StackedSPI`**.
2. Unzip the download to get `SlimeNRF_Lodestone_StackedSPI.uf2`.
3. Plug the tracker in over USB-C and enter DFU mode:
   - Send `dfu` in SmolSlimeConfigurator or a serial terminal, or double-short `RST` and `GND` on the ProMicro.
   - Wait for the `SLIMENRFTRK` / `NICENANO` USB drive to appear (requires bootloader `0.9.2-SlimeVR.7_nosd` or newer).
4. Copy `SlimeNRF_Lodestone_StackedSPI.uf2` onto the drive. The tracker will flash and reboot automatically.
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
