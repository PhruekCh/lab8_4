#ifndef PARSER_H
#define PARSER_H

#define MAX_LINE_LENGTH 256
#define MAX_OPERANDS 4
#define MAX_TOKEN_LENGTH 32

typedef struct {
    char label[MAX_TOKEN_LENGTH];
    char mnemonic[MAX_TOKEN_LENGTH];
    char operands[MAX_OPERANDS][MAX_TOKEN_LENGTH];
    int num_operands;
} ParsedLine;

// Returns 1 if a line was parsed successfully (even if it's just a label),
// 0 if the line was empty or just a comment.
int parse_line(const char *line, ParsedLine *parsed);

#endif // PARSER_H
