#!/bin/bash
# Performance Benchmark Suite
# Measures compilation speed on different configurations

set -e

echo "================================"
echo "   RigCom Performance Benchmark"
echo "================================"
echo ""

BUILD_DIR=".benchmark"
mkdir -p "$BUILD_DIR"

# Benchmark 1: Single file compilation
echo "[BENCHMARK 1] Single file compilation"
echo "-----------------------"

time clang -O3 -march=armv8-a+simd -c examples/hello.c -o "$BUILD_DIR/hello.o"

echo ""
echo "[BENCHMARK 2] Multiple files (no parallelization)"
echo "-----------------------"

time (
    clang -O3 -march=armv8-a+simd -c examples/hello.c -o "$BUILD_DIR/hello.o"
    clang -O3 -march=armv8-a+simd -c examples/math.c -o "$BUILD_DIR/math.o"
    clang -O3 -march=armv8-a+simd -c examples/loops.c -o "$BUILD_DIR/loops.o"
    clang -O3 -march=armv8-a+simd -c examples/arrays.c -o "$BUILD_DIR/arrays.o"
)

echo ""
echo "[BENCHMARK 3] With LTO (Link Time Optimization)"
echo "-----------------------"

time clang -O3 -flto -march=armv8-a+simd -c examples/simd.c -o "$BUILD_DIR/simd.o"

echo ""
echo "[BENCHMARK 4] Cache effectiveness (2nd run)"
echo "-----------------------"

time clang -O3 -march=armv8-a+simd -c examples/app_backend.c -o "$BUILD_DIR/app_backend.o"

echo ""
echo "================================"
echo "Benchmark complete. Results above."
echo "================================"
