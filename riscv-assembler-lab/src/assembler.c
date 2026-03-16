#include "assembler.h"
#include "parser.h"
#include "symbols.h"
#include "instr_table.h"
#include "encode.h"
#include "registers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_imm(const char *str) {
    if (!str) return 0;
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        return (int)strtol(str, NULL, 16);
    }
    return atoi(str);
}

static int parse_mem_operand(const char *operand, int *offset, int *reg) {
    char buf[64];
    strncpy(buf, operand, 63);
    buf[63] = '\0';
    
    char *lparen = strchr(buf, '(');
    char *rparen = strchr(buf, ')');
    
    if (lparen && rparen && rparen > lparen) {
        *lparen = '\0';
        *rparen = '\0';
        *offset = parse_imm(buf);
        *reg = parse_register(lparen + 1);
        if (*reg != -1) return 1;
    }
    return 0;
}

int assemble_file(const char *in_filename, const char *out_filename) {
    FILE *in = fopen(in_filename, "r");
    if (!in) {
        fprintf(stderr, "Error opening %s\n", in_filename);
        return 0;
    }
    
    symbols_init();
    
    // PASS 1
    char line[MAX_LINE_LENGTH];
    int pc = 0;
    while (fgets(line, sizeof(line), in)) {
        ParsedLine parsed;
        if (parse_line(line, &parsed)) {
            if (strlen(parsed.label) > 0) {
                if (!symbols_add(parsed.label, pc)) {
                    fprintf(stderr, "Error: duplicate or too many labels (%s)\n", parsed.label);
                    fclose(in); return 0;
                }
            }
            if (strlen(parsed.mnemonic) > 0) {
                pc += 4;
            }
        }
    }
    
    // PASS 2
    rewind(in);
    FILE *out = fopen(out_filename, "w");
    if (!out) {
        fprintf(stderr, "Error opening %s\n", out_filename);
        fclose(in); return 0;
    }
    
    pc = 0;
    int line_num = 0;
    while (fgets(line, sizeof(line), in)) {
        line_num++;
        ParsedLine parsed;
        if (parse_line(line, &parsed)) {
            if (strlen(parsed.mnemonic) == 0) continue;
            
            InstrSpec spec;
            if (!instr_lookup(parsed.mnemonic, &spec)) {
                fprintf(stderr, "Error line %d: unknown mnemonic %s\n", line_num, parsed.mnemonic);
                fclose(in); fclose(out); return 0;
            }
            
            uint32_t inst = 0;
            int rd = 0, rs1 = 0, rs2 = 0, imm = 0;
            
            if (spec.format == FMT_R) {
                if (parsed.num_operands != 3) { fprintf(stderr, "Error line %d: R-type needs 3 ops\n", line_num); fclose(in); fclose(out); return 0; }
                rd = parse_register(parsed.operands[0]);
                rs1 = parse_register(parsed.operands[1]);
                rs2 = parse_register(parsed.operands[2]);
                inst = encode_r(spec.opcode, spec.funct3, spec.funct7, rd, rs1, rs2);
            } else if (spec.format == FMT_I) {
                if (parsed.num_operands == 3) {
                    rd = parse_register(parsed.operands[0]);
                    rs1 = parse_register(parsed.operands[1]);
                    imm = parse_imm(parsed.operands[2]);
                } else if (parsed.num_operands == 2) {
                    rd = parse_register(parsed.operands[0]);
                    if (!parse_mem_operand(parsed.operands[1], &imm, &rs1)) {
                        fprintf(stderr, "Error line %d: Invalid memory operand %s\n", line_num, parsed.operands[1]);
                        fclose(in); fclose(out); return 0;
                    }
                } else {
                    fprintf(stderr, "Error line %d: I-type needs 2 or 3 ops\n", line_num); fclose(in); fclose(out); return 0;
                }
                inst = encode_i(spec.opcode, spec.funct3, rd, rs1, imm);
            } else if (spec.format == FMT_S) {
                if (parsed.num_operands == 2) {
                    rs2 = parse_register(parsed.operands[0]);
                    if (!parse_mem_operand(parsed.operands[1], &imm, &rs1)) {
                        fprintf(stderr, "Error line %d: Invalid memory operand %s\n", line_num, parsed.operands[1]);
                        fclose(in); fclose(out); return 0;
                    }
                } else {
                    fprintf(stderr, "Error line %d: S-type needs 2 ops\n", line_num); fclose(in); fclose(out); return 0;
                }
                inst = encode_s(spec.opcode, spec.funct3, rs1, rs2, imm);
            } else if (spec.format == FMT_B) {
                if (parsed.num_operands != 3) { fprintf(stderr, "Error line %d: B-type needs 3 ops\n", line_num); fclose(in); fclose(out); return 0; }
                rs1 = parse_register(parsed.operands[0]);
                rs2 = parse_register(parsed.operands[1]);
                
                int target = symbols_find(parsed.operands[2]);
                if (target == -1) {
                    fprintf(stderr, "Error line %d: undefined symbol %s\n", line_num, parsed.operands[2]);
                    fclose(in); fclose(out); return 0;
                }
                imm = target - pc;
                inst = encode_b(spec.opcode, spec.funct3, rs1, rs2, imm);
            } else if (spec.format == FMT_J) {
                if (parsed.num_operands != 2) { fprintf(stderr, "Error line %d: J-type needs 2 ops\n", line_num); fclose(in); fclose(out); return 0; }
                rd = parse_register(parsed.operands[0]);
                int target = symbols_find(parsed.operands[1]);
                if (target == -1) {
                    fprintf(stderr, "Error line %d: undefined symbol %s\n", line_num, parsed.operands[1]);
                    fclose(in); fclose(out); return 0;
                }
                imm = target - pc;
                inst = encode_j(spec.opcode, rd, imm);
            }
            
            fprintf(out, "%08x\n", inst);
            pc += 4;
        }
    }
    
    fclose(in);
    fclose(out);
    return 1;
}
