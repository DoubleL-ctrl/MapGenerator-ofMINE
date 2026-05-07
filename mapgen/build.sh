#!/bin/bash

# MapGenerator Build Script for Fedora
# Run this on your Fedora system

set -e

echo "=== MapGenerator Build Script ==="
echo ""

# Check for root
if [ "$(id -u)" -ne 0 ]; then
    echo "This script requires root privileges to install dependencies."
    echo "Please run: sudo $0"
    exit 1
fi

echo "[1/3] Installing dependencies..."
dnf install -y \
    gcc \
    make \
    SDL2-devel \
    SDL2_ttf-devel \
    cairo-devel \
    mesa-libGL-devel \
    sqlite-devel \
    libxml2-devel \
    jansson-devel \
    || { echo "Failed to install dependencies"; exit 1; }

echo "[2/3] Building project..."
cd "$(dirname "$0")"
make clean
make

echo "[3/3] Build complete!"
echo ""
echo "To run MapGenerator:"
echo "  ./bin/mapgenerator"
echo ""
echo "Controls:"
echo "  1-6     Switch tabs"
echo "  Ctrl+G  Generate new world"
echo "  Ctrl+H  Simulate history"
echo "  ESC     Exit"
