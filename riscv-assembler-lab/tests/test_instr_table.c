#include <stdio.h>
#include <string.h>
#include "instr_table.h"

void test_instr(const char *mnemonic, InstrFormat exp_fmt, unsigned int exp_op, unsigned int exp_f3, unsigned int exp_f7) {
    InstrSpec spec;
    if (instr_lookup(mnemonic, &spec)) {
        int ok = 1;
        if (spec.format != exp_fmt) ok = 0;
        if (spec.opcode != exp_op) ok = 0;
        if (spec.funct3 != exp_f3) ok = 0;
        if (spec.funct7 != exp_f7) ok = 0;
        
        if (ok) {
            printf("PASS: '%s'\n", mnemonic);
        } else {
            printf("FAIL: '%s' has incorrect fields (fmt=%d op=%x f3=%x f7=%x)\n", mnemonic, spec.format, spec.opcode, spec.funct3, spec.funct7);
        }
    } else {
        printf("FAIL: '%s' not found\n", mnemonic);
    }
}

int main() {
    printf("Running instruction table tests...\n");
    test_instr("add", FMT_R, 0x33, 0, 0x00);
    test_instr("sub", FMT_R, 0x33, 0, 0x20);
    test_instr("addi", FMT_I, 0x13, 0, 0x00);
    test_instr("lw", FMT_I, 0x03, 2, 0x00);
    test_instr("sw", FMT_S, 0x23, 2, 0x00);
    test_instr("beq", FMT_B, 0x63, 0, 0x00);
    test_instr("jal", FMT_J, 0x6F, 0, 0x00);
    
    InstrSpec spec;
    if (!instr_lookup("fake", &spec)) {
        printf("PASS: 'fake' not found\n");
    } else {
        printf("FAIL: 'fake' incorrectly found\n");
    }

    return 0;
}
