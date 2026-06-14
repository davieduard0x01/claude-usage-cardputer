<div align="center">

# 🎴 ClaudeDeck

**Your Claude Code rate limits, glanceable on an M5Stack Cardputer.**

![Firmware](https://img.shields.io/badge/firmware-ClaudeDeck_v1.0-D97757?style=flat-square)
![Board](https://img.shields.io/badge/board-M5Stack_Cardputer-FF6900?style=flat-square)
![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32--S3-FF7F00?style=flat-square&logo=platformio&logoColor=white)
![Arduino](https://img.shields.io/badge/framework-Arduino-00979D?style=flat-square&logo=arduino&logoColor=white)
![License](https://img.shields.io/badge/license-MIT-blue?style=flat-square)

<img src="assets/dashboard.jpg" width="680" alt="ClaudeDeck dashboard on an M5Stack Cardputer">

*5h & 7d windows · gradient usage bars · reset countdowns · per-model health · PIN-encrypted token*

</div>

---

Flash it, point it at your WiFi, type your PIN on the built-in keyboard, and it sits on your
desk showing how much of your 5-hour and 7-day usage windows you've burned through — no
terminal, no app, no cloud service in the middle. When a window gets close to the limit the
whole screen frames itself in red so you catch it from across the room.

## ✨ What it shows

- Usage bars for the **5-hour** and **7-day** windows, with a **color gradient**
  (green → amber → red) so the level reads at a glance
- A **countdown** to when each window resets
- A **usage alert** — cross a threshold you set (off / 70 / 80 / 90%) and the dashboard
  frames itself in red
- **Per-model health** (Haiku / Sonnet / Opus / Fable) from
  [status.claude.com](https://status.claude.com) — green for up, red for down
- A **detail screen** (press **M**) with exact figures, precise reset countdowns, and
  per-model 7-day usage
- Battery and WiFi-signal icons in the header

## 📟 Screens

<table align="center">
  <tr>
    <td align="center"><img src="assets/boot.jpg" width="330" alt="Boot screen"><br><sub>Boot</sub></td>
    <td align="center"><img src="assets/pin.jpg" width="330" alt="PIN unlock"><br><sub>PIN unlock</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="assets/detail.jpg" width="330" alt="Detail screen"><br><sub>Detail (press M)</sub></td>
    <td align="center"><img src="assets/reset.jpg" width="330" alt="Factory reset"><br><sub>Factory reset</sub></td>
  </tr>
</table>

## 🛠️ Hardware

| | |
| --- | --- |
| Board | M5Stack Cardputer (StampS3) |
| MCU | ESP32-S3, native USB-C |
| Screen | 1.14" ST7789V2, 240×135 |
| Input | 56-key QWERTY keyboard |
| Power | built-in Li-po + USB-C |
| Buy | [shop.m5stack.com](https://shop.m5stack.com/products/m5stack-cardputer-kit-w-m5stamps3) |

You also need a USB-C cable for flashing and power. That's it.

## ⚡ Build and flash

You'll need [PlatformIO Core](https://platformio.org/install/cli). With the Cardputer
plugged in:

```bash
pio run -e cardputer -t upload     # firmware
pio run -e cardputer -t uploadfs   # the web setup page (SPIFFS)
```

The Cardputer shows up as a normal serial port over USB-C, so you usually don't need to
hold any button to flash it. To watch the logs: `pio device monitor -e cardputer`.

## 🔧 First-time setup

On the first boot there's no config yet, so the device starts its own WiFi access point
(`ClaudeDeck-XXXX`) and shows the AP password on screen.

1. Generate a token — run `claude setup-token` in your terminal. It opens a browser, you
   sign in, and it prints a long-lived token (`sk-ant-oat01-...`). Requires a Claude
   subscription.
2. Join the `ClaudeDeck-XXXX` network from your phone. The setup page opens on its own.
3. Fill in your home WiFi (2.4 GHz — the ESP32 doesn't do 5 GHz), paste the token, pick a
   **4-digit PIN**, set the refresh interval, brightness and alert threshold.
4. Hit save. The device encrypts the token with your PIN and reboots.

The PIN is the key that decrypts your token, and it's never written to flash — it only lives
in your head. Forget it and your only option is a factory reset.

## ⌨️ Controls

Everything is on the keyboard — the Cardputer has no A/B buttons.

| Key | |
| --- | --- |
| type digits + **Enter** | enter your PIN (**Del** fixes a typo) |
| **R** | refresh now (with a quick syncing animation) |
| **B** | cycle brightness |
| **F** | flip the screen 180° |
| **M** | open / close the detail screen |
| **Esc** (hold ~2s on the PIN screen) | factory reset — wipes everything |

Otherwise it refreshes on its own at whatever interval you picked (30s–5min).

## 🔍 How it works

It sends a tiny probe request to `https://api.anthropic.com/v1/messages` and reads the
rate-limit headers that come back — `anthropic-ratelimit-unified-5h-utilization` and
`...-7d-utilization`, plus their reset timestamps. Those values are what the bars and
countdowns are drawn from. The request body is a one-token message, so it never spends
meaningful usage of its own.

## 🔒 Security

- The OAuth token is stored AES-256-GCM encrypted in NVS, with the key derived from your PIN
  (iterated SHA-256, 10k rounds). The PIN itself is never stored.
- Ten wrong PINs in a row wipes the stored credentials and drops back to setup.
- The retry delay doubles after each wrong attempt (60s, 120s, 240s, …).

## 🗂️ Layout

```
src/
  main.cpp        boot flow, WiFi, PIN entry, main loop
  hal.cpp/h       hardware layer (display, keyboard, battery, backlight)
  api.cpp/h       the Anthropic requests + parsing
  crypto.cpp/h    AES-256-GCM with the PIN-derived key
  provision.cpp/h captive-portal AP + web server
  status.cpp/h    per-model health from status.claude.com
  ui.cpp/h        all the drawing
  config.h        tunables + per-board geometry
data/setup.html   the page served during setup
platformio.ini    build envs (the Cardputer one is [env:cardputer])
```

## 🚧 Roadmap

Things on the bench — not in the firmware yet:

- **Real-time token usage** — live per-model token figures, beyond the 5h/7d percentages — *in development*
- **Sound alert** — a beep through the Cardputer speaker when usage crosses your threshold (today the alert is visual: the screen frames itself red) — *in development*

## 🙏 Credits

ClaudeDeck is a port of [**oauramos/claude-usage-stick**](https://github.com/oauramos/claude-usage-stick)
(MIT) — the original project, which runs on the M5StickC Plus, LilyGo T-Display S3 and other
boards. The Anthropic networking, the AES-256-GCM token encryption and the captive-portal
setup all come from there. This repo adds the M5Stack Cardputer: a hardware layer on
M5Unified, a keyboard-driven UI, gradient usage bars, the usage alert and the detail screen.

## 📄 License

MIT — see [LICENSE](LICENSE).
