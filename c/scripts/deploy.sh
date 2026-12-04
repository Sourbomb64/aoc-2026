#!/usr/bin/env bash
set -euo pipefail

ROM_PATH="${1:-}"
DEST_DIR="${2:-/HOMEBREW/}"

if [ -z "$ROM_PATH" ]; then
    echo "Usage: $0 <path/to/rom.z64> [sd_dest_dir]"
    exit 1
fi

if ! command -v sc64deployer >/dev/null 2>&1; then
    echo "ERROR: sc64deployer not found in PATH."
    exit 1
fi

if [ ! -f "$ROM_PATH" ]; then
    echo "ERROR: ROM file not found: $ROM_PATH"
    exit 1
fi

if [ -z "$(sc64deployer list 2>/dev/null)" ]; then
    echo "ERROR: No SummerCart64 detected over USB."
    exit 1
fi

ROM_NAME="$(basename "$ROM_PATH")"
REMOTE_PATH="${DEST_DIR%/}/${ROM_NAME}"

echo "Deploying $ROM_PATH -> $REMOTE_PATH ..."
sc64deployer sd upload "$ROM_PATH" "$REMOTE_PATH"
echo "Done."
