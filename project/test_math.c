#include "math_utils.h"
#include <stdio.h>

int main(void) {
    printf("=== Testing math_utils module ===\n");
    
    if (add(3, 5) == 8)
        printf("add(3,5) passed\n");
    else
        printf("add(3,5) failed\n");
    
    if (square(4.0) == 16.0)
        printf("square(4.0) passed\n");
    else
        printf("square(4.0) failed\n");
    
    printf("Module tests complete.\n");
    return 0;
}
