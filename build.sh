#!/bin/bash

# Build script for xv6 Background Job Manager Project
# This script cleans, builds, and optionally runs xv6

echo "================================================"
echo "xv6 Background Job Manager - Build Script"
echo "================================================"

# Clean previous build
echo "Cleaning previous build..."
make clean

# Build xv6
echo "Building xv6 kernel and user programs..."
make

if [ $? -eq 0 ]; then
    echo ""
    echo "================================================"
    echo "Build successful!"
    echo "================================================"
    echo ""
    echo "To run xv6 in QEMU (no graphics):"
    echo "    make qemu-nox"
    echo ""
    echo "To run with graphics:"
    echo "    make qemu"
    echo ""
    echo "New commands available in xv6:"
    echo "  - runbg: Run processes in background"
    echo "  - jobs: List all background jobs"
    echo "  - jobctl: Control background jobs"
    echo "  - testbg: Test program for background jobs"
    echo ""
    echo "See BG_JOB_README.md for usage examples"
    echo "================================================"
else
    echo ""
    echo "Build failed! Please check errors above."
    exit 1
fi
