<div align="center">

# Claude Usage Cardputer

**Your [Claude Code](https://docs.anthropic.com/en/docs/claude-code) rate limits, glanceable on an M5Stack Cardputer.**

[![Firmware](https://img.shields.io/badge/firmware-🥭_Mango_(v2)-D97757?style=flat-square)](#-the-ui)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32--S3-FF7F00?style=flat-square&logo=platformio&logoColor=white)](https://platformio.org/)
[![Framework](https://img.shields.io/badge/framework-Arduino-00979D?style=flat-square&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/license-MIT-blue?style=flat-square)](LICENSE)

*5-hour & 7-day usage windows · reset countdowns · model health mascots · PIN-encrypted token*

</div>

---

A standalone desk gadget that polls the Anthropic API and shows your Claude Code rate-limit
usage in real time — no computer, no app, no cloud. Flash it, connect it to WiFi from your
phone, type your PIN on the built-in keyboard, and it just sits there telling you how much
runway you have left.

> **This is a port.** It is derived from [**oauramos/claude-usage-stick**](https://github.com/oauramos/claude-usage-stick)
> (MIT), the original project for the M5StickC Plus, LilyGo T-Display S3 and other boards.
> This repo adds support for the **M5Stack Cardputer**: a new HAL on M5Unified/M5Cardputer and
> a keyboard-driven input flow in place of the original A/B buttons. All the networking,
> AES-256-GCM token encryption and captive-portal setup are unchanged from upstream.

## ✨ Features

- **Live usage bars** for the 5-hour and 7-day rate-limit windows
- **Reset countdowns** so you know when capacity frees up
- **Model status** — Haiku / Sonnet / Opus / Fable health from [status.claude.com](https://status.claude.com),
  shown as blinking Clawd mascots; a downed model turns gray with X eyes
- **PIN-protected** — your OAuth token is AES-256-GCM encrypted on-device; the PIN is never stored
- **Captive-portal setup** — connect your phone to the device's WiFi AP and configure in a browser
- **Battery & signal** shown on the dashboard
- **Keyboard controls** — type the PIN directly, force refresh, cycle brightness, flip the screen

## 🖥️ Hardware

| | |
| --- | --- |
| Board | **M5Stack Cardputer** (M5StampS3) |
| MCU | ESP32-S3 (dual-core, WiFi, native USB-C CDC) |
| Display | 1.14" ST7789V2 LCD, 240×135 |
| Input | 56-key QWERTY keyboard |
| Battery | Built-in Li-po |
| Firmware | 🥭 **Mango (v2)** — display tier **S** (same panel as the M5StickC Plus) |
| PlatformIO env | `cardputer` |
| Buy | [shop.m5stack.com](https://shop.m5stack.com/products/m5stack-cardputer-kit-w-m5stamps3) |

Plus any USB-C cable for flashing and power.

## ⚡ Flash

Install [PlatformIO Core](https://platformio.org/install/cli), then:

```bash
pio run -e cardputer -t upload     # firmware
pio run -e cardputer -t uploadfs   # web setup UI (SPIFFS)
pio device monitor -e cardputer    # serial logs @ 115200 (optional)
```

The Cardputer uses native USB CDC, so it shows up as a serial port over the USB-C cable.

## 🔧 Setup

On first boot (or after a factory reset) the device starts a WiFi access point named
`ClaudeMonitor-XXXX`; the AP password is shown on the device screen.

1. Generate an OAuth token: run `claude setup-token` in your terminal (valid ~1 year).
2. Join the `ClaudeMonitor-XXXX` WiFi from your phone — the captive portal opens automatically.
3. Enter your WiFi credentials, the OAuth token, a **4-digit PIN**, and your preferences.
4. Save. The device encrypts the token with your PIN and reboots.

The token never leaves the device. It is encrypted with AES-256-GCM using a key derived from
your PIN (iterated SHA-256, 10 000 rounds). The PIN is never stored anywhere.

## ⌨️ Controls

The Cardputer has no A/B buttons — everything is on the keyboard.

| Context | Keys |
| ------- | ---- |
| PIN entry | Type the 4 digits · **Del** erases the last · **Enter** confirms |
| Dashboard | **R** force refresh · **B** cycle brightness · **F** flip screen 180° |
| On boot | Hold **Esc** (top-left key) for 2 s = factory reset (wipes all stored data) |

Refresh otherwise happens automatically on the poll interval (30 s – 5 min, set during setup).

## 🔍 How it works

1. The firmware sends a minimal probe request to `https://api.anthropic.com/v1/messages`.
2. It reads the `anthropic-ratelimit-unified-5h-utilization` and
   `anthropic-ratelimit-unified-7d-utilization` response headers (plus their `-reset` epochs).
3. The dashboard updates on a configurable interval and counts down to each reset.

## 🔒 Security

- The OAuth token is AES-256-GCM encrypted at rest in NVS; the key is derived from your PIN.
- After 10 failed PIN attempts, all credentials are wiped and the device resets to setup mode.
- The lockout delay doubles after each failure (60 s → 120 s → 240 s → …).

## 🗂️ Project structure

```
src/
  main.cpp        — boot flow, WiFi, PIN entry, main loop
  hal.cpp/h       — hardware abstraction (display, keyboard/buttons, battery, backlight)
  api.cpp/h       — HTTPS request to Anthropic, rate-limit header parsing
  crypto.cpp/h    — AES-256-GCM encrypt/decrypt with PIN-derived key
  provision.cpp/h — captive portal WiFi AP + web server
  status.cpp/h    — model health from status.claude.com (Mango)
  ui.cpp/h        — all LCD drawing (boot, PIN, dashboard, errors)
  config.h        — tunables (poll interval, timeouts, PIN attempts, per-board geometry)
data/
  setup.html      — web UI served during provisioning
server/
  usage_proxy.py  — optional local caching proxy (reads token from macOS Keychain)
platformio.ini    — build envs (the Cardputer port lives in [env:cardputer])
```

The shared `src/` keeps the upstream per-board `#ifdef` branches intact; the Cardputer adds a
`BOARD_CARDPUTER` branch in each of `config.h`, `hal.h`, `hal.cpp`, `main.cpp` and `ui.cpp`.

## 🙏 Credits

- Original project: [**oauramos/claude-usage-stick**](https://github.com/oauramos/claude-usage-stick) (MIT)
- M5Stack Cardputer port: [davieduard0x01](https://github.com/davieduard0x01)

## 📄 License

MIT — see [LICENSE](LICENSE).
