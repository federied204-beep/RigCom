/**
 * RigCom Example 4: Array and String Operations
 * Demonstrates array handling and string manipulation
 */

#include <stdio.h>

int array_sum(int arr[], int size) {
    int sum = 0;
    int i = 0;
    
    while (i < size) {
        sum = sum + arr[i];
        i = i + 1;
    }
    
    return sum;
}

int main(void) {
    int numbers[] = {10, 20, 30, 40, 50};
    int size = 5;
    int total = array_sum(numbers, size);
    
    printf("Array: [10, 20, 30, 40, 50]\n");
    printf("Sum: %d\n", total);
    printf("Average: %d\n", total / size);
    
    return 0;
}
