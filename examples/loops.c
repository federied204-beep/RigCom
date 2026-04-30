/**
 * RigCom Example 3: Loop and Control Flow
 * Demonstrates for/while loops and conditionals
 */

#include <stdio.h>

int factorial(int n) {
    int result = 1;
    int i = 2;
    
    while (i <= n) {
        result = result * i;
        i = i + 1;
    }
    
    return result;
}

int main(void) {
    int i = 0;
    
    printf("Factorial table:\n");
    
    while (i <= 10) {
        int fact = factorial(i);
        printf("%d! = %d\n", i, fact);
        i = i + 1;
    }
    
    return 0;
}
