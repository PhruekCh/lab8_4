#include <stdio.h>
#include "registers.h"

void test(const char *name, int expected) {
    int result = parse_register(name);
    if (result == expected) {
        printf("PASS: parse_register(\"%s\") == %d\n", name ? name : "NULL", expected);
    } else {
        printf("FAIL: parse_register(\"%s\") expected %d but got %d\n", name ? name : "NULL", expected, result);
    }
}

int main() {
    printf("Running register parser tests...\n");
    test("x0", 0);
    test("x5", 5);
    test("x31", 31);
    
    // Error cases
    test("x32", -1);
    test("x-1", -1);
    test("x", -1);
    test("y5", -1);
    test("x5a", -1);
    test("", -1);
    test(NULL, -1);
    
    return 0;
}
