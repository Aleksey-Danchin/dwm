#!/bin/sh
# Install dwm build and runtime dependencies on Debian/Ubuntu.
set -eu

if [ "$(id -u)" -ne 0 ]; then
    if command -v sudo >/dev/null 2>&1; then
        exec sudo -- "$0" "$@"
    fi
    echo "error: run this script as root or install sudo" >&2
    exit 1
fi

if ! command -v apt-get >/dev/null 2>&1; then
    echo "error: this script requires apt-get (Debian/Ubuntu)" >&2
    exit 1
fi

export DEBIAN_FRONTEND=noninteractive

apt-get update
apt-get install -y --no-install-recommends \
    build-essential \
    libfontconfig1-dev \
    libx11-dev \
    libxft-dev \
    libxinerama-dev \
    brightnessctl \
    fonts-dejavu-core \
    kitty \
    procps \
    rofi \
    suckless-tools \
    wireplumber \
    xinit \
    xorg
