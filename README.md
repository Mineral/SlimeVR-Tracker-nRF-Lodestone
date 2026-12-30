# SlimeVR-Tracker-nRF — MagSwitch Edition

Custom SlimeNRF tracker firmware for **Stacked SmolSlime** builds (`promicro_uf2/nrf52840/stackedspi`), based on upstream [SlimeVR/SlimeVR-Tracker-nRF](https://github.com/SlimeVR/SlimeVR-Tracker-nRF).

Designed so you can **swipe a magnet across a row of trackers to toggle them ON or OFF**, **hold a magnet for 3 seconds to switch between Auto-Sleep (WoM) and NoSleep on the fly**, and keep your physical button strictly for "in-flight" controls with no accidental DFU triggers.

> **Works with or without a reed switch installed!** `P0.08` uses an internal pull-up, so you can flash this firmware now for Auto-Sleep + in-flight button controls and add reed switches later without reflashing.

---

## What's Different From Upstream

1. **Magnetic Swipe Power Toggle (`P0.08` → `GND`):**
   - Drag a small magnet across your trackers to wake them ON or put them into Deep Sleep (System OFF).
   - Battery stays permanently connected to `B+`, so trackers still **charge over USB-C while OFF**.
   - **Fails safe:** If a glass reed switch ever cracks open, the tracker keeps working normally via the tactile button (`P0.06`).
2. **Runtime Auto-Sleep (WoM) ↔ NoSleep Toggle (Saved in Flash):**
   - Both `Sleep (WoM)` and `NoSleep` live in one `.uf2`—toggle any individual tracker at any time with a **3-second magnet hold** (or the `autosleep` serial command).
   - Defaults to **Auto-Sleep (WoM) ON**, with a **5-minute no-receiver safety shutdown** active in both modes so unplugged receivers never drain your batteries.
3. **In-Flight-Only Tactile Button (`SW0` on `P0.06`):**
   - **Multi-tap DFU is disabled** on `SW0` so you can't accidentally drop into bootloader mode mid-session.
   - Enter DFU intentionally via USB serial (`dfu`) or by double-shorting the ProMicro's `RST` + `GND` pins.

---

## Target Hardware & Wiring

- **Board target:** `promicro_uf2/nrf52840/stackedspi` (ProMicro / SuperMini nRF52840 + SPI IMU such as ICM-45686 with `INT1` on `P0.02` and external 32.768 kHz clock control on `P1.11`)
- **Tactile button (`SW0`):** `P0.06` (`006`) ↔ `GND`
- **Magnetic reed switch (optional):** `P0.08` (`008`) ↔ `GND` *(polarity doesn't matter)*

### Recommended Parts (Reed Switch Mod)
- **Reed switch:** `MKA-14103` or `GPS-14A` (`2 × 14 mm`, Normally Open / Form A, `10–15 AT` sensitivity)
- **Modular plug (optional):** 2-pin `JST-SH 1.0 mm` (`SHR-02V-S-B` + `SSH-003T-P0.2-H` + `SM02B-SRSS-TB` header with `30 AWG` thin-wall wire `≤ 0.80 mm` OD) or `1.25 mm` PicoBlade pigtails
- **Magnet wand:** `6 × 3 mm` or `8 × 3 mm` neodymium disc (N35–N52)

> **Mounting tips:** Always grip reed leads with needle-nose pliers *between* the glass seal and your bend so you don't crack the glass. Mount the tube parallel to your swipe direction inside a cushioned hot-glue bed within ~1.5–2.0 mm of the outer enclosure wall.

---

## Controls Cheat Sheet

### Magnetic Reed Switch (`P0.08`)
| Tracker State | Action | Result |
|---|---|---|
| **OFF** (Deep Sleep) | Any magnet swipe | **Power ON** *(includes a 2.5 s boot lockout so a slow drag won't turn it back off)* |
| **ON** (Awake) | **Quick swipe** (`40 ms` – `< 3 s`) | **Power OFF** (Deep Sleep) — triggers cleanly after magnet moves away |
| **ON** (Awake) | **Hold `≥ 3 seconds`** | **Toggle Auto-Sleep (WoM) ↔ NoSleep** *(saved to flash; tracker stays ON when you remove the magnet)* |

### Tactile Button (`SW0` / `P0.06`)
| Tracker State | Action | Result |
|---|---|---|
| **OFF** (Deep Sleep) | **1 press** | **Power ON** |
| **ON** (Awake) | **2 quick presses** | **Gyro ZRO Calibration** *(set tracker still on a flat surface)* |
| **ON** (Awake) | **Hold `2 – 5 seconds`** (release) | **Power OFF** (Deep Sleep) |
| **ON** or **Waking** | **Hold `≥ 5 seconds`** | **Pairing Mode** *(LED blinks 1×/sec; tracker stays ON on release)* |
| **ON** (Awake) | 4+ quick presses | **Ignored** *(no accidental DFU)* |

### USB Serial Console Commands (`115200` baud, DTR enabled)
- `info` — Displays firmware, IMU, calibration matrices, battery runtime, and **`Auto-sleep (WoM): ON/OFF (no-rx timeout: 300s)`**
- `autosleep` — Toggles Auto-Sleep ↔ NoSleep (also plays the LED cue)
- `autosleep on` / `autosleep off` — Explicitly sets Auto-Sleep or NoSleep
- `dfu` — Reboots into UF2 bootloader mode for firmware updates
- `calibrate` / `6-side` — ZRO / 6-sided accelerometer calibration

---

## Status LED Reference

| Pattern | Meaning |
|---|---|
| **1 long `1.5 s` solid pulse** | **Auto-Sleep (WoM) ON** *(eepy mode)* |
| **3 rapid `80 ms` blinks** | **NoSleep / Always Awake** *(zoomies mode)* |
| 1 short flash every ~10 s | Active & streaming normally |
| 2 quick flashes on wake | Woke from Deep Sleep |
| 3 quick flashes then off | Entering Deep Sleep (Power OFF) |
| 4 flashes (`200 ms`) | Action complete (calibration / pairing succeeded) |
| 1 short blink / second | Pairing mode |
| 1 long blink / second | Low battery |
| Smooth breathing fade | Charging (USB) or DFU Bootloader mode |
| 2 / 3 / 4 long blinks every 5 s | Sensor / Connection / Hardware error |

---

## Downloading & Flashing

1. Open the **[Actions](../../actions)** tab, click the latest green workflow run, and download **`SlimeNRF_ProMicro_Stacked_SPI_MagSwitch_Tracker`**.
2. Unzip the archive to extract `SlimeNRF_ProMicro_Stacked_SPI_MagSwitch_Tracker.uf2`.
3. Connect your tracker over USB-C and enter **DFU Bootloader Mode**:
   - Send **`dfu`** in SmolSlimeConfigurator / Serial Terminal *(or double-short `RST` + `GND` on the ProMicro)*.
   - Confirm the **`NICENANO`** USB drive appears *(make sure you are already on bootloader `0.9.2-SlimeVR.7_nosd` or newer)*.
4. Drag and drop the `.uf2` file onto the drive. It will flash and reboot automatically.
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

The MagSwitch firmware modifications, GitHub Actions configuration, and user guide in this fork were created with the assistance of **Google Gemini AI** on top of the upstream [SlimeVR/SlimeVR-Tracker-nRF](https://github.com/SlimeVR/SlimeVR-Tracker-nRF) firmware. Please review changes and test on a single tracker before flashing your full set.
