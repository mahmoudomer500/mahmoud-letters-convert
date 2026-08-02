# Mahmoud Letters Convert 🎹

**Arabic ⇄ English keyboard layout converter** — a tiny, silent background tool that fixes your text when you accidentally type in the wrong keyboard layout.

[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![Platform: Windows & Linux](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey.svg)](#)
[![Language: C / Python](https://img.shields.io/badge/language-C%20%7C%20Python-orange.svg)](#)

---

## ✨ Features

- **Works silently in the background** — no window, no tray icon, almost zero RAM.
- **One key to convert**: select the text, press the hotkey, done.
- **Smart direction**: Arabic text → English, English text → Arabic (auto-detected).
- **Full character support**: uppercase & lowercase letters, digits, symbols.
- **Configurable hotkey** — change it from an `.ini` file, no recompiling.
- **Cross-platform**: native **C** version for Windows (60 KB), **Python** version for Linux.
- **Auto-start**: optionally launch with your OS session.

---

## 🚀 Quick Start (Windows)

The Windows version is written in C (Win32 API) — no external libraries.

1. Run `mahmoud-letters-convert.exe` **as Administrator** (or use `mahmoud start`).
2. Type your text in any layout — even the wrong one.
3. Select the text (mouse or `Ctrl + A`).
4. Press **`CapsLock`** → the selection is converted between Arabic and English.
5. Press **`Ctrl + Q`** anywhere to quit.

### `mahmoud` CLI (Windows)

A small controller is installed on your `PATH`:

| Command | Action |
|---------|--------|
| `mahmoud start` | Launch the converter now |
| `mahmoud install` | Enable auto-start at logon + launch now |
| `mahmoud stop` | Stop the converter |
| `mahmoud status` | Show running state |
| `mahmoud uninstall` | Remove auto-start + stop |

## 🐧 Linux

The Linux version (`mahmoud-linux.py`) uses `pynput` + `xclip` (X11):

```bash
chmod +x run-linux.sh
./run-linux.sh start      # installs deps + runs in the background
./run-linux.sh stop       # stop
./run-linux.sh status     # is it running?
```

Auto-start with your session (optional):

```bash
./run-linux.sh autostart-install      # .desktop autostart (no sudo)
./run-linux.sh autostart-remove
./run-linux.sh systemd-install        # systemd user service
./run-linux.sh systemd-remove
```

> **Note:** Linux version requires an X11 session (Xorg). On Wayland, run apps under XWayland.

---

## ⚙️ Changing the hotkey (no recompile)

Edit **`mahmoud-letters-convert.ini`** next to the exe:

```ini
[Hotkey]
Key=CapsLock
```

Accepted values:
- Names: `CapsLock`, `ScrollLock`, `Tab`, `Home`, `End`, `PgUp`, `PgDn`, `Insert`, `Delete`, `Space`, `Enter`, `RightCtrl`, `LeftCtrl`, `F1`…`F24`.
- Numeric VK code (decimal or `0x`-hex), e.g. `Key=0x2D`.

Restart the app afterwards.

---

## 🔨 Building from source

### Windows (MinGW)

```bash
gcc -O2 -Wall -municode -mwindows mahmoud-letters-convert.c -o mahmoud-letters-convert.exe
```

### Linux

No build needed — the Python script runs directly. Dependencies are installed by `run-linux.sh start`.

---

## 🗺️ Key mapping (physical Arabic layout)

English key → Arabic letter:

| Key | Arabic | Key | Arabic | Key | Arabic |
|-----|--------|-----|--------|-----|--------|
| `q` | ض | `a` | ش | `z` | ئ |
| `w` | ص | `s` | س | `x` | ء |
| `e` | ث | `d` | ي | `c` | ؤ |
| `r` | ق | `f` | ب | `v` | ر |
| `t` | ف | `g` | ل | `b` | لا |
| `y` | غ | `h` | ا | `n` | ى |
| `u` | ع | `j` | ت | `m` | ة |
| `i` | ه | `k` | ن | `,` | و |
| `o` | خ | `l` | م | `.` | ز |
| `p` | ح | `;` | ك | `[` / `]` | ج / د |
| `'` | ط | `` ` `` | ذ | `/` | ظ |

Characters not listed pass through unchanged. To add or change a letter, edit the `g_pairs` table in the C source and rebuild.

---

## 📁 Repository layout

```
mahmoud-letters-convert.c    Windows C source (Win32 API, low-level hook)
mahmoud-letters-convert.exe  Windows binary (built with MinGW)
mahmoud-letters-convert.ini  Hotkey configuration (Windows)
mahmoud.cmd / mahmoud.ps1    Windows CLI controller (mahmoud <action>)
mahmoud-linux.py             Linux Python version (pynput + xclip)
run-linux.sh                 Linux start/stop/autostart controller
README.md                    This file
LICENSE                      MIT license
```

---

## 🙏 Credits

Inspired by [yo918/YoussefKey](https://github.com/yo918/YoussefKey).

## 📄 License

[MIT](LICENSE)

---

# 🇸🇦 النسخة العربية

## نظرة عامة

برنامج **خفيف** يعمل في الخلفية لتحويل النص بين **العربية والإنجليزية** عند الكتابة بالتخطيط الخاطئ، دون الحاجة لفتح أي نافذة أو أي مكتبات خارجية.

## المميزات
- يعمل بصمت في الخلفية ولا يستهلك ذاكرة تقريباً.
- يحدد الاتجاه تلقائياً: نص عربي → إنجليزي، وإلا → عربي.
- يدعم الحروف الكبيرة والصغيرة والأرقام والرموز.
- تغيير المفتاح من ملف إعدادات دون إعادة برمجة.
- نسخة **C** لنظام Windows (60KB) ونسخة **Python** لنظام Linux.

## الاستخدام (Windows)
1. شغّل `mahmoud-letters-convert.exe` **كمسؤول** (أو `mahmoud start`).
2. اكتب نصك بأي تخطيط.
3. حدد النص (بالماوس أو `Ctrl + A`).
4. اضغط **`CapsLock`** لتحويل التحديد.
5. **`Ctrl + Q`** للإيقاف.

## التحكم من الشل (Windows)
| الأمر | الوظيفة |
|-------|---------|
| `mahmoud start` | تشغيل الآن |
| `mahmoud install` | تشغيل تلقائي مع بدء تشغيل Windows |
| `mahmoud stop` | إيقاف |
| `mahmoud status` | الحالة |
| `mahmoud uninstall` | إزالة التشغيل التلقائي والإيقاف |

## الترخيص
[MIT](LICENSE)