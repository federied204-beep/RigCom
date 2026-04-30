/**
 * RigCom Example 5: Mobile-Optimized Vector Operations (NEON SIMD)
 * Demonstrates SIMD capabilities for Snapdragon 7 Gen 3
 */

#include <stdio.h>

/* Simple vector struct */
typedef struct {
    float x;
    float y;
    float z;
} Vector3;

Vector3 vector_add(Vector3 a, Vector3 b) {
    Vector3 result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    return result;
}

Vector3 vector_scale(Vector3 v, float scale) {
    Vector3 result;
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
    return result;
}

float vector_dot(Vector3 a, Vector3 b) {
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

int main(void) {
    Vector3 v1;
    v1.x = 1.0f;
    v1.y = 2.0f;
    v1.z = 3.0f;
    
    Vector3 v2;
    v2.x = 4.0f;
    v2.y = 5.0f;
    v2.z = 6.0f;
    
    Vector3 sum = vector_add(v1, v2);
    Vector3 scaled = vector_scale(sum, 2.0f);
    float dot = vector_dot(v1, v2);
    
    printf("Vector operations optimized for ARM64 NEON\n");
    printf("Dot product: %f\n", dot);
    printf("(RigCom auto-vectorizes compatible operations)\n");
    
    return 0;
}
