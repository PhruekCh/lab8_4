#ifndef SYMBOLS_H
#define SYMBOLS_H

#define MAX_SYMBOLS 256
#define MAX_LABEL_LENGTH 32

typedef struct {
    char label[MAX_LABEL_LENGTH];
    int address;
} Symbol;

void symbols_init(void);

// Returns 1 on success, 0 if full or duplicate
int symbols_add(const char *label, int address);

// Returns address, or -1 if not found
int symbols_find(const char *label);

#endif // SYMBOLS_H
