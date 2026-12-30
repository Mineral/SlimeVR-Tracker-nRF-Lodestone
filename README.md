# SlimeVR-Tracker-nRF — Lodestone

Custom SlimeNRF tracker firmware for **Stacked SmolSlime** builds (`promicro_uf2/nrf52840/stackedspi`), based on upstream [SlimeVR/SlimeVR-Tracker-nRF](https://github.com/SlimeVR/SlimeVR-Tracker-nRF).

**Lodestone** lets you **swipe a magnet across a row of trackers to toggle them ON or OFF**, **hold a magnet for 3 seconds to switch between Wake on Motion Mode and NoSleep Mode on the fly**, and keeps your physical button strictly for "in-flight" controls with no accidental DFU triggers.

> **Works with or without a reed switch installed!** `P0.08` uses an internal pull-up, so you can flash **Lodestone** now for Wake on Motion + in-flight button controls + the updated LED language, and add reed switches later without reflashing.

---

## What's Different From Upstream

1. **Magnetic Swipe Power Toggle (`P0.08` → `GND`):**
   - Drag a small magnet across your trackers to wake them ON or put them into Deep Sleep (System OFF).
   - Battery stays permanently connected to `B+`, so trackers still **charge over USB-C while OFF**.
   - **Fails safe:** If a glass reed switch ever cracks open, the tracker keeps working normally via the tactile button (`P0.06`).
2. **Runtime Auto-Sleep (Wake on Motion) ↔ NoSleep Toggle (Saved in Flash):**
   - Both **Wake on Motion Mode** and **NoSleep Mode** live in one `.uf2`—toggle any individual tracker at any time with a **3-second magnet hold** (or the `autosleep` serial command).
   - Enabling Auto-Sleep automatically turns on `use_imu_wake_up`, `use_imu_timeout`, and `use_active_timeout` together (so leftover NVS overrides never block sleep).
   - Defaults to **Auto-Sleep: ON (Wake on Motion Mode)**, with a **5-minute no-receiver safety shutdown** active in both modes so unplugged receivers never drain your batteries.
   - External magnetometer is **disabled by default** (`CONFIG_SENSOR_USE_MAG=n`) to avoid ICM-45686 `INT1` autonomous-I2CM lockups and neodymium magnet interference.
3. **In-Flight-Only Tactile Button (`SW0` on `P0.06`):**
   - **Multi-tap DFU is disabled** on `SW0` so you can't accidentally drop into bootloader mode mid-session.
   - Enter DFU intentionally via USB serial (`dfu`) or by double-shorting the ProMicro's `RST` + `GND` pins.
4. **Refined LED Language (Dedicated Hardware Charging LED + Clear Red Feedback):**
   - Plug-in confirmation pulses **2 slow smooth breaths**, then fades out and leaves the red LED dark so it doesn't compete with the board's hardware blue charging LED. *(Note: plugging in a powered-OFF tracker charges silently via the blue hardware LED only — nRF52840 Deep Sleep doesn't wake on USB `VBUS`.)*
   - Auto-sleep mode confirmations frame **1 pulse** (`OFF (NoSleep Mode)`) or **2 pulses** (`ON (Wake on Motion Mode)`) inside 400 ms dark pauses so they're unmistakable from any state.
   - Low battery uses the **slow breathing** pulse strictly below **30%** (with 1% hysteresis to clear).

---

## Target Hardware & Wiring

- **Board target:** `promicro_uf2/nrf52840/stackedspi` (ProMicro / SuperMini nRF52840 + SPI IMU such as ICM-45686 with `INT1` on `P0.02` and external 32.768 kHz clock control on `P1.11`)
- **USB product / serial boot banner:** `SlimeVR SlimeNRF Lodestone Tracker`
- **Tactile button (`SW0`):** `P0.06` (`006`) ↔ `GND`
- **Magnetic reed switch (optional):** `P0.08` (`008`) ↔ `GND` *(polarity doesn't matter)*

### Recommended Parts (Reed Switch Mod)
- **Reed switch:** `MKA-14103` or `GPS-14A` (`2 × 14 mm`, Normally Open / Form A, `10–15 AT` sensitivity)
- **Modular plug (optional):** 2-pin `JST-SH 1.0 mm` (`SHR-02V-S-B` + `SSH-003T-P0.2-H` + `SM02B-SRSS-TB` header with `30 AWG` thin-wall wire `≤ 0.80 mm` OD) or `1.25 mm` PicoBlade pigtails
- **Magnet wand:** `6 × 3 mm` or `8 × 3 mm` neodymium disc (N35–N52)

> **Mounting tips:** Always grip reed leads with needle-nose pliers *between* the glass seal and your bend so you don't crack the glass. Mount the tube parallel to your swipe direction inside a cushioned hot-glue bed within ~1.5–2.0 mm of the outer enclosure wall.

### Tracker Housings (STLs)
Custom 3D-printable enclosure STLs for these Lodestone trackers are planned and will be added here eventually — they're still being refined and aren't quite finished yet.

---

## Controls Cheat Sheet

### Magnetic Reed Switch (`P0.08`)
| Tracker State | Action | Result |
|---|---|---|
| **OFF** (Deep Sleep) | Any magnet swipe | **Power ON** *(includes a 2.5 s boot lockout so a slow drag won't turn it back off)* |
| **ON** (Awake) | **Quick swipe** (`40 ms` – `< 3 s`) | **Power OFF** (Deep Sleep) — triggers cleanly after magnet moves away |
| **ON** (Awake) | **Hold `≥ 3 seconds`** | **Toggle Auto-Sleep (Wake on Motion Mode ↔ NoSleep Mode)** *(micro-flickers instantly when magnet is detected; saved to flash; tracker stays ON when you remove the magnet)* |

### Tactile Button (`SW0` / `P0.06`)
| Tracker State | Action | Result |
|---|---|---|
| **OFF** (Deep Sleep) | **1 press** | **Power ON** |
| **OFF** (Deep Sleep) | **Hold `≥ 5 seconds`** | **Pairing Mode** *(LED blinks 1×/sec; tracker stays ON on release)* |
| **ON** (Awake) | **1 press** | **Ignored** *(bump-safe)* |
| **ON** (Awake) | **2 quick presses** | **Gyro ZRO Calibration** *(set tracker still on a flat surface)* |
| **ON** (Awake) | **Hold `1.0 second`** | **Power OFF** *(LED lights up bright and smoothly fades out to dark; safe to keep holding until dark)* |
| **ON** (Awake) | 4+ quick presses | **Ignored** *(no accidental DFU)* |

### USB Serial Console Commands (`115200` baud, DTR enabled)
- `info` — Displays firmware, IMU, calibration matrices, battery runtime, and **`Auto-sleep: ON (Wake on Motion Mode) (no-rx timeout: 300s)`** or **`Auto-sleep: OFF (NoSleep Mode) (no-rx timeout: 300s)`**
- `autosleep` — Toggles Wake on Motion Mode ↔ NoSleep Mode (also plays the LED cue)
- `autosleep on` — Prints **`Auto-sleep: ON (Wake on Motion Mode)`** (also enables `use_imu_timeout` & `use_active_timeout`)
- `autosleep off` — Prints **`Auto-sleep: OFF (NoSleep Mode)`**
- `dfu` — Reboots into UF2 bootloader mode for firmware updates
- `calibrate` / `6-side` — ZRO / 6-sided accelerometer calibration

---

## Status LED Reference

### Blue LED (Hardware-Controlled on ProMicro nRF52840)
The blue LED is wired directly to the onboard LiPo charger IC and is **not controllable by firmware**.

| State | Meaning |
|---|---|
| Solid blue | Battery charging |
| Off | Fully charged or unplugged |

### Red LED (`P0.15` — Firmware-Controlled)

#### Power & Battery *(Fades & Breaths)*
| Pattern | Meaning |
|---|---|
| **1.0 s smooth fade-in → 1.0 s solid → 0.25 s fade-out** | **Power ON / Wake** *(from Deep Sleep or WoM)* |
| **0.25 s solid bright → 1.0 s smooth fade-out** | **Power OFF** *(Deep Sleep)* |
| **2 slow smooth breaths → fades off** | **Plugged in (USB while ON)** *(stays dark afterward so the blue charging LED is clear; OFF trackers charge silently via blue LED only)* |
| **Slow smooth breathing (continuous)** | **Low battery (`< 30%`, unplugged; clears at `31%`)** |

#### Notifications & Confirmations *(`300 ms` brackets, `400 ms` ON / `200 ms` gap)*
| Pattern | Meaning |
|---|---|
| **Quick double-flicker** (`60 ms` on/off/on) | **Magnet detected on reed switch** *(confirms placement during swipe/hold)* |
| **1.0 s solid every 14 s** *(13 s off / 1 s on)* | **Active & streaming beacon** |
| **2 pulses** (`300 off → 400 on / 200 off / 400 on → 300 off`) | **Calibration / Pairing succeeded** |
| **3 pulses** (`300 off → 3× 400 on / 200 gap → 300 off`) | **Auto-sleep: ON (Wake on Motion Mode)** |
| **4 pulses** (`300 off → 4× 400 on / 200 gap → 300 off`) | **Auto-sleep: OFF (NoSleep Mode)** |

#### User Intervention Required
| Pattern | Meaning |
|---|---|
| **Rapid double-flash (repeating)** *(100 on/off/on + 400 off)* | **Waiting to sit still** *(ZRO / 6-side calibration)* |
| **Solid bright** | **Sampling now** *(do not move)* |
| **300 ms off → 400 ms on** *(front bracket only)* | **6-side face captured** *(flip to next side)* |
| **Constant rapid flash (`100 ms` on/off)** | **Pairing mode** *(until paired or timed out)* |

#### Errors & Failures *(BIOS Codes: `100 ms` rapid pulses, `1.0 s` repeat pause)*
| Pulses | Meaning |
|---|---|
| **2 rapid pulses** *(`300 ms` front & back brackets, oneshot)* | **Calibration failed / aborted** *(ZRO or 6-side)* |
| **3 rapid pulses** *(repeating)* | **Receiver not found** |
| **4 rapid pulses** *(repeating)* | **Thermal warning** *(charger `< 5 °C` or `> 45 °C`)* |
| **5 rapid pulses** *(repeating)* | **Sensor / IMU error** |
| **6 rapid pulses** *(repeating)* | **System / Hardware error** |

---

## Downloading & Flashing

1. Open the **[Actions](../../actions)** tab, click the latest green workflow run, and download **`SlimeNRF_Lodestone_StackedSPI`** (or grab your locally built `SlimeNRF_Lodestone_StackedSPI.uf2`).
2. Unzip the archive to extract `SlimeNRF_Lodestone_StackedSPI.uf2`.
3. Connect your tracker over USB-C and enter **DFU Bootloader Mode**:
   - Send **`dfu`** in SmolSlimeConfigurator / Serial Terminal *(or double-short `RST` + `GND` on the ProMicro)*.
   - Confirm the **`SLIMENRFTRK`** / **`NICENANO`** USB drive appears *(make sure you are already on bootloader `0.9.2-SlimeVR.7_nosd` or newer)*.
4. Drag and drop `SlimeNRF_Lodestone_StackedSPI.uf2` onto the drive. It will flash and reboot automatically.
   - *Upgrading from upstream `SlimeVR-Tracker-nRF 0.1.4` preserves your existing receiver pairing and 6-side calibration.*

---

## Upstream Docs & Hardware

- Please see https://docs.slimevr.dev/smol-slimes for more information and usage.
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

The **Lodestone** firmware modifications, GitHub Actions configuration, and user guide in this fork were created with the assistance of **Google Gemini AI** on top of the upstream [SlimeVR/SlimeVR-Tracker-nRF](https://github.com/SlimeVR/SlimeVR-Tracker-nRF) firmware. Please review changes and test on a single tracker before flashing your full set.
