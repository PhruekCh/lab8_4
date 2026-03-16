#include <stdio.h>
#include <string.h>
#include "parser.h"

void test(const char *input, const char *exp_label, const char *exp_mnem, int exp_ops, const char *op1, const char *op2, const char *op3) {
    ParsedLine p;
    int res = parse_line(input, &p);
    if (!res) {
        printf("FAIL: Failed to parse '%s'\n", input);
        return;
    }
    
    int ok = 1;
    if (strcmp(p.label, exp_label) != 0) ok = 0;
    if (strcmp(p.mnemonic, exp_mnem) != 0) ok = 0;
    if (p.num_operands != exp_ops) ok = 0;
    if (exp_ops > 0 && strcmp(p.operands[0], op1) != 0) ok = 0;
    if (exp_ops > 1 && strcmp(p.operands[1], op2) != 0) ok = 0;
    if (exp_ops > 2 && strcmp(p.operands[2], op3) != 0) ok = 0;
    
    if (ok) {
        printf("PASS: '%s'\n", input);
    } else {
        printf("FAIL: '%s' -> label: '%s', mnem: '%s', ops: %d\n", input, p.label, p.mnemonic, p.num_operands);
    }
}

int main() {
    printf("Running parser tests...\n");
    test("loop: add x1, x2, x3 # comment", "loop", "add", 3, "x1", "x2", "x3");
    test("lw x1, 4(x2)", "", "lw", 2, "x1", "4(x2)", "");
    test("done:", "done", "", 0, "", "", "");
    test("  addi x5 , x0 , 10  ", "", "addi", 3, "x5", "x0", "10");
    test("beq x1, x2, loop", "", "beq", 3, "x1", "x2", "loop");
    return 0;
}
