#include <stdio.h>
#include "symbols.h"

int main() {
    printf("Running symbol table tests...\n");
    symbols_init();
    
    if (symbols_add("loop", 12)) {
        printf("PASS: added 'loop'\n");
    } else {
        printf("FAIL: failed to add 'loop'\n");
    }
    
    if (symbols_add("done", 36)) {
        printf("PASS: added 'done'\n");
    } else {
        printf("FAIL: failed to add 'done'\n");
    }
    
    if (!symbols_add("loop", 24)) {
        printf("PASS: correctly rejected duplicate 'loop'\n");
    } else {
        printf("FAIL: allowed duplicate 'loop'\n");
    }
    
    int addr = symbols_find("loop");
    if (addr == 12) {
        printf("PASS: found 'loop' at 12\n");
    } else {
        printf("FAIL: 'loop' found at %d instead of 12\n", addr);
    }
    
    addr = symbols_find("missing");
    if (addr == -1) {
        printf("PASS: correctly not found 'missing'\n");
    } else {
        printf("FAIL: 'missing' found at %d\n", addr);
    }
    
    return 0;
}
