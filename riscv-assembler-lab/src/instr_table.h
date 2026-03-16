#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

typedef enum {
    FMT_R, FMT_I, FMT_S, FMT_B, FMT_U, FMT_J, FMT_UNKNOWN
} InstrFormat;

typedef struct {
    const char *mnemonic;
    InstrFormat format;
    unsigned int opcode;
    unsigned int funct3;
    unsigned int funct7;
} InstrSpec;

// Returns 1 if found, 0 if not found
int instr_lookup(const char *mnemonic, InstrSpec *spec);

#endif // INSTR_TABLE_H
