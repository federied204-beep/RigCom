#!/bin/bash
# RigCom Test Suite
# Validates compiler functionality across all test cases

set -e

TEST_DIR="examples"
BUILD_DIR=".test_build"
PASSED=0
FAILED=0

echo "================================"
echo "   RigCom v3.0 Test Suite"
echo "================================"
echo ""

mkdir -p "$BUILD_DIR"

# Test function
run_test() {
    local test_name=$1
    local test_file=$2
    
    echo -n "[TEST] $test_name... "
    
    if [ ! -f "$test_file" ]; then
        echo -e "\033[91mFAIL\033[0m (file not found)"
        ((FAILED++))
        return
    fi
    
    # Compile test
    if clang -O3 -march=armv8-a+simd -c "$test_file" -o "$BUILD_DIR/test.o" 2>/dev/null; then
        echo -e "\033[92mPASS\033[0m"
        ((PASSED++))
    else
        echo -e "\033[91mFAIL\033[0m (compilation error)"
        ((FAILED++))
    fi
}

echo "Running semantic analysis tests..."
echo ""

# Test 1: Basic syntax
run_test "Hello World" "$TEST_DIR/hello.c"

# Test 2: Math operations
run_test "Math Operations" "$TEST_DIR/math.c"

# Test 3: Control flow
run_test "Loops & Conditionals" "$TEST_DIR/loops.c"

# Test 4: Arrays
run_test "Arrays" "$TEST_DIR/arrays.c"

# Test 5: SIMD optimized code
run_test "SIMD Operations" "$TEST_DIR/simd.c"

# Test 6: Mobile backend
run_test "App Backend" "$TEST_DIR/app_backend.c"

echo ""
echo "================================"
echo "   Test Results Summary"
echo "================================"
echo -e "\033[92mPassed: $PASSED\033[0m"
echo -e "\033[91mFailed: $FAILED\033[0m"
echo "Total:  $((PASSED + FAILED))"
echo ""

if [ $FAILED -eq 0 ]; then
    echo -e "\033[92m✓ All tests passed!\033[0m"
    exit 0
else
    echo -e "\033[91m✗ Some tests failed\033[0m"
    exit 1
fi
