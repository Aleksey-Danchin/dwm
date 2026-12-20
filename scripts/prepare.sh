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
    curl \
    fontconfig \
    fonts-dejavu-core \
    kitty \
    procps \
    rofi \
    suckless-tools \
    unzip \
    wireplumber \
    xinit \
    xorg

install_nerd_font() {
    if fc-list 2>/dev/null | grep -q 'Symbols Nerd Font'; then
        return 0
    fi

    if apt-cache show fonts-nerd-symbols >/dev/null 2>&1; then
        apt-get install -y --no-install-recommends fonts-nerd-symbols
        fc-cache -f >/dev/null 2>&1 || true
        return 0
    fi

    fontdir=/usr/local/share/fonts/nerd-fonts
    tmpdir=$(mktemp -d)
    if ! curl -fsSL -o "$tmpdir/NerdFontsSymbolsOnly.zip" \
        https://github.com/ryanoasis/nerd-fonts/releases/latest/download/NerdFontsSymbolsOnly.zip; then
        rm -rf "$tmpdir"
        echo "error: could not download Nerd Font symbols" >&2
        exit 1
    fi
    install -d "$fontdir"
    unzip -oq "$tmpdir/NerdFontsSymbolsOnly.zip" '*.ttf' -d "$fontdir"
    rm -rf "$tmpdir"
    fc-cache -f >/dev/null 2>&1 || true
}

install_nerd_font
