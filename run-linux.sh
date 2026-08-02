#!/usr/bin/env bash
# ============================================================
#  run-linux.sh — start/stop mahmoud-linux.py (Linux background)
#  Usage:
#      ./run-linux.sh start             install deps + run in background
#      ./run-linux.sh stop              stop the converter
#      ./run-linux.sh status            is it running?
#      ./run-linux.sh autostart-install auto-start with the desktop session (.desktop)
#      ./run-linux.sh autostart-remove  remove desktop auto-start
#      ./run-linux.sh systemd-install   auto-start via systemd (user service)
#      ./run-linux.sh systemd-remove    remove the systemd service
# ============================================================

set -e
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PIDFILE="$SCRIPT_DIR/mahmoud-linux.pid"

install_deps() {
    if ! command -v xclip >/dev/null 2>&1; then
        echo "Installing xclip..."
        sudo apt-get update
        sudo apt-get install -y xclip
    fi
    if ! python3 -c 'import pynput' >/dev/null 2>&1; then
        echo "Installing pynput..."
        pip install --user --break-system-packages pynput 2>/dev/null || pip install --user pynput
    fi
}

start_now() {
    if pgrep -f mahmoud-linux.py >/dev/null; then
        echo "mahmoud-letters-convert is already running."
        return 0
    fi
    nohup python3 "$SCRIPT_DIR/mahmoud-linux.py" >/dev/null 2>&1 &
    echo $! > "$PIDFILE"
    echo "mahmoud-letters-convert started (PID $(cat "$PIDFILE")). CapsLock = convert, Ctrl+Q = quit."
}

stop_now() {
    if [ -f "$PIDFILE" ] && kill -0 "$(cat "$PIDFILE")" 2>/dev/null; then
        kill "$(cat "$PIDFILE")"
        rm -f "$PIDFILE"
        echo "mahmoud-letters-convert stopped."
    else
        pkill -f mahmoud-linux.py 2>/dev/null && echo "mahmoud-letters-convert stopped." || echo "Not running."
    fi
}

case "${1:-}" in
    start)
        install_deps
        start_now
        ;;
    stop)
        stop_now
        ;;
    status)
        if pgrep -f mahmoud-linux.py >/dev/null; then
            echo "mahmoud-letters-convert is RUNNING."
        else
            echo "mahmoud-letters-convert is NOT running."
        fi
        ;;
    autostart-install)
        mkdir -p "$HOME/.config/autostart"
        cat > "$HOME/.config/autostart/mahmoud-letters-convert.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=Mahmoud Letters Convert
Comment=Arabic <-> English keyboard layout converter
Exec=$SCRIPT_DIR/run-linux.sh start
X-GNOME-Autostart-enabled=true
Terminal=false
Hidden=false
EOF
        echo "Desktop auto-start installed (~/.config/autostart/mahmoud-letters-convert.desktop)."
        ;;
    autostart-remove)
        rm -f "$HOME/.config/autostart/mahmoud-letters-convert.desktop"
        echo "Desktop auto-start removed."
        ;;
    systemd-install)
        mkdir -p "$HOME/.config/systemd/user"
        cat > "$HOME/.config/systemd/user/mahmoud-letters-convert.service" <<EOF
[Unit]
Description=Mahmoud Letters Convert (Arabic<->English)
After=graphical-session.target

[Service]
Type=simple
ExecStart=/usr/bin/python3 $SCRIPT_DIR/mahmoud-linux.py
Restart=on-failure

[Install]
WantedBy=default.target
EOF
        systemctl --user daemon-reload
        systemctl --user enable --now mahmoud-letters-convert.service
        echo "systemd user service installed and started."
        ;;
    systemd-remove)
        systemctl --user disable --now mahmoud-letters-convert.service 2>/dev/null || true
        rm -f "$HOME/.config/systemd/user/mahmoud-letters-convert.service"
        systemctl --user daemon-reload
        echo "systemd user service removed."
        ;;
    *)
        echo "Usage: $0 {start|stop|status|autostart-install|autostart-remove|systemd-install|systemd-remove}"
        exit 1
        ;;
esac
