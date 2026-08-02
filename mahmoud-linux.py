#!/usr/bin/env python3
# ============================================================
#  mahmoud-linux.py  —  Arabic <-> English converter for Linux
#  Same behavior as mahmoud-letters-convert (Windows C version).
#
#  Requirements (X11):
#      sudo apt install python3-pip xclip
#      pip install --user pynput
#
#  Usage:
#      python3 mahmoud-linux.py           (run in foreground)
#      ./run-linux.sh start | stop        (run as background service)
#
#  Keys:
#      CapsLock  -> convert selected text (Arabic <-> English)
#      Ctrl+Q    -> quit
# ============================================================

import subprocess
import sys

from pynput import keyboard

# ---- Physical Arabic keyboard layout: English key -> Arabic ---- #
EN_TO_AR = {
    'q': 'ض', 'w': 'ص', 'e': 'ث', 'r': 'ق', 't': 'ف',
    'y': 'غ', 'u': 'ع', 'i': 'ه', 'o': 'خ', 'p': 'ح',
    '[': 'ج', ']': 'د',
    'a': 'ش', 's': 'س', 'd': 'ي', 'f': 'ب', 'g': 'ل',
    'h': 'ا', 'j': 'ت', 'k': 'ن', 'l': 'م', ';': 'ك', "'": 'ط',
    'z': 'ئ', 'x': 'ء', 'c': 'ؤ', 'v': 'ر', 'b': 'لا',
    'n': 'ى', 'm': 'ة', ',': 'و', '.': 'ز', '`': 'ذ', '/': 'ظ',
    '0': '٠', '1': '١', '2': '٢', '3': '٣', '4': '٤',
    '5': '٥', '6': '٦', '7': '٧', '8': '٨', '9': '٩',
}

# ---- Reverse table: Arabic -> English (single-character entries) ---- #
AR_TO_EN = {}
for en, ar in EN_TO_AR.items():
    if len(ar) == 1:
        AR_TO_EN.setdefault(ar, en)

AR_TO_EN.update({
    '٠': '0', '١': '1', '٢': '2', '٣': '3', '٤': '4',
    '٥': '5', '٦': '6', '٧': '7', '٨': '8', '٩': '9',
})


def is_arabic(c):
    o = ord(c)
    return 0x0600 <= o <= 0x06FF or 0x0750 <= o <= 0x077F or c in AR_TO_EN


def convert(text):
    has_arabic = any(is_arabic(c) for c in text)
    out = []
    for c in text:
        if has_arabic:
            out.append(AR_TO_EN.get(c, c))            # Arabic -> English
        else:
            if 'A' <= c <= 'Z':
                c = c.lower()
            out.append(EN_TO_AR.get(c, c))            # English -> Arabic
    return ''.join(out)


# ---- Clipboard helpers (xclip) ---- #
def get_clipboard():
    try:
        return subprocess.run(
            ['xclip', '-selection', 'clipboard', '-o'],
            capture_output=True, text=True).stdout
    except FileNotFoundError:
        print('xclip not found. Install it: sudo apt install xclip')
        sys.exit(1)


def set_clipboard(text):
    subprocess.run(
        ['xclip', '-selection', 'clipboard'],
        input=text, text=True)


# ---- Keystroke injection (XTest via pynput) ---- #
ctl = keyboard.Controller()


def hotkey(letter):
    with ctl.pressed(keyboard.Key.ctrl):
        ctl.press(letter)
        ctl.release(letter)


def convert_selection():
    hotkey('c')                       # copy selection
    time.sleep(0.15)                  # let the copy land
    src = get_clipboard()
    if not src:
        return
    set_clipboard(convert(src))
    time.sleep(0.05)
    hotkey('v')                       # paste converted text back


# ---- Global listener ---- #
import time

ctrl_down = False
running = True


def on_press(key):
    global ctrl_down, running
    if key == keyboard.Key.ctrl:
        ctrl_down = True
    if key == keyboard.Key.caps_lock:
        convert_selection()
    if ctrl_down and isinstance(key, keyboard.KeyCode) and key.char == 'q':
        running = False
        return False


def on_release(key):
    global ctrl_down
    if key == keyboard.Key.ctrl:
        ctrl_down = False


def main():
    print('mahmoud-letters-convert (Linux) started.')
    print('  CapsLock = convert selection | Ctrl+Q = quit')
    with keyboard.Listener(on_press=on_press, on_release=on_release) as listener:
        while running:
            listener.join(0.2)


if __name__ == '__main__':
    main()
