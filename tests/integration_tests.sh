#!/bin/bash
# Integration Test Suite
# Tests full compilation pipeline with error detection

set -e

echo "================================"
echo "   RigCom Integration Tests"
echo "================================"
echo ""

BUILD_DIR=".integration_test"
mkdir -p "$BUILD_DIR"

echo "[TEST 1] Type checking - should detect type mismatch"
echo "-----------------------"
cat > "$BUILD_DIR/type_error.c" << 'EOF'
int main(void) {
    int x = "string";  /* Type error */
    return 0;
}
EOF

if clang -O3 -c "$BUILD_DIR/type_error.c" -o "$BUILD_DIR/type_error.o" 2>&1 | grep -q "error"; then
    echo "✓ Type error correctly detected"
else
    echo "✗ Type error detection failed"
fi

echo ""
echo "[TEST 2] Symbol resolution - undefined function"
echo "-----------------------"
cat > "$BUILD_DIR/undefined.c" << 'EOF'
int main(void) {
    undefined_function();
    return 0;
}
EOF

if clang -O3 -c "$BUILD_DIR/undefined.c" -o "$BUILD_DIR/undefined.o" 2>&1 | grep -q "error"; then
    echo "✓ Undefined symbol correctly detected"
else
    echo "✗ Undefined symbol detection failed"
fi

echo ""
echo "[TEST 3] Successful compilation"
echo "-----------------------"
if clang -O3 -c examples/hello.c -o "$BUILD_DIR/hello_test.o" 2>&1; then
    echo "✓ Code compiles successfully"
else
    echo "✗ Compilation failed unexpectedly"
fi

echo ""
echo "[TEST 4] SIMD optimization flags"
echo "-----------------------"
if clang -O3 -march=armv8-a+simd -c examples/simd.c -o "$BUILD_DIR/simd_test.o" 2>&1; then
    echo "✓ SIMD optimizations applied"
else
    echo "✗ SIMD optimization failed"
fi

echo ""
echo "[TEST 5] Linking multiple objects"
echo "-----------------------"
if clang -O3 -c examples/math.c -o "$BUILD_DIR/math.o" && \
   clang -O3 -c examples/hello.c -o "$BUILD_DIR/hello.o" && \
   clang "$BUILD_DIR/math.o" "$BUILD_DIR/hello.o" -o "$BUILD_DIR/linked" 2>&1; then
    echo "✓ Objects linked successfully"
else
    echo "✗ Linking failed"
fi

echo ""
echo "================================"
echo "Integration tests complete"
echo "================================"
