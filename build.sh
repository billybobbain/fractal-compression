#!/bin/bash
# Quick build script

echo "Building Fractal Compression Library..."
mkdir -p build
cd build
cmake ..
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
echo ""
echo "Build complete! ✓"
echo ""
echo "Run demo with:"
echo "  ./fractal_demo"
echo ""
