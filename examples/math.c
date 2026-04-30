/**
 * RigCom Example 2: Arithmetic and Variables
 * Demonstrates type checking, variable declaration, and operations
 */

#include <stdio.h>

int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * b;
}

int main(void) {
    int x = 10;
    int y = 20;
    int sum = add(x, y);
    int product = multiply(x, y);
    
    printf("x = %d\n", x);
    printf("y = %d\n", y);
    printf("x + y = %d\n", sum);
    printf("x * y = %d\n", product);
    
    return 0;
}
