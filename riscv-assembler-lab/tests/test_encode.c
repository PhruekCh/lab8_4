#include <stdio.h>
#include <stdint.h>
#include "encode.h"

int main() {
    printf("Running encode tests...\n");
    
    // add x1, x2, x3 -> R-type opcode=0x33, funct3=0, funct7=0, rd=1, rs1=2, rs2=3
    // 0000000 00011 00010 000 00001 0110011 -> 0x003100b3
    uint32_t add_inst = encode_r(0x33, 0, 0, 1, 2, 3);
    if (add_inst == 0x003100b3) {
        printf("PASS: add x1, x2, x3 == 0x%08x\n", add_inst);
    } else {
        printf("FAIL: add expected 0x003100b3, got 0x%08x\n", add_inst);
    }
    
    // addi x5, x0, 10 -> I-type opcode=0x13, funct3=0, rd=5, rs1=0, imm=10
    // 000000001010 00000 000 00101 0010011 -> 0x00a00293
    uint32_t addi_inst = encode_i(0x13, 0, 5, 0, 10);
    if (addi_inst == 0x00a00293) {
        printf("PASS: addi x5, x0, 10 == 0x%08x\n", addi_inst);
    } else {
        printf("FAIL: addi expected 0x00a00293, got 0x%08x\n", addi_inst);
    }
    
    // sw x1, 4(x2) -> S-type opcode=0x23, funct3=2, rs1=2, rs2=1, imm=4
    // 0000000 00001 00010 010 00100 0100011 -> 0x00112223
    uint32_t sw_inst = encode_s(0x23, 2, 2, 1, 4);
    if (sw_inst == 0x00112223) {
        printf("PASS: sw x1, 4(x2) == 0x%08x\n", sw_inst);
    } else {
        printf("FAIL: sw expected 0x00112223, got 0x%08x\n", sw_inst);
    }

    // beq x1, x2, 8 -> B-type opcode=0x63, funct3=0, rs1=1, rs2=2, imm=8
    // imm[12]=0, imm[10:5]=0, rs2=2, rs1=1, funct3=0, imm[4:1]=4, imm[11]=0, opcode=0x63
    // 0 000000 00010 00001 000 0100 0 1100011 -> 0x00208463
    uint32_t beq_inst = encode_b(0x63, 0, 1, 2, 8);
    if (beq_inst == 0x00208463) {
        printf("PASS: beq x1, x2, 8 == 0x%08x\n", beq_inst);
    } else {
        printf("FAIL: beq expected 0x00208463, got 0x%08x\n", beq_inst);
    }
    
    // jal x1, 16 -> J-type opcode=0x6f, rd=1, imm=16
    // imm[20]=0, imm[10:1]=8, imm[11]=0, imm[19:12]=0, rd=1, opcode=0x6f
    // 0 0000001000 0 00000000 00001 1101111 -> 0x010000ef
    uint32_t jal_inst = encode_j(0x6F, 1, 16);
    if (jal_inst == 0x010000ef) {
        printf("PASS: jal x1, 16 == 0x%08x\n", jal_inst);
    } else {
        printf("FAIL: jal expected 0x010000ef, got 0x%08x\n", jal_inst);
    }

    return 0;
}
