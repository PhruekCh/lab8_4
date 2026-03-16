#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

static char* trim(char *str) {
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) return str;
    char *end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return str;
}

int parse_line(const char *line, ParsedLine *parsed) {
    char buffer[MAX_LINE_LENGTH];
    strncpy(buffer, line, MAX_LINE_LENGTH - 1);
    buffer[MAX_LINE_LENGTH - 1] = '\0';

    parsed->label[0] = '\0';
    parsed->mnemonic[0] = '\0';
    parsed->num_operands = 0;
    for (int i = 0; i < MAX_OPERANDS; i++) {
        parsed->operands[i][0] = '\0';
    }

    char *comment = strchr(buffer, '#');
    if (comment) {
        *comment = '\0';
    }

    char *str = trim(buffer);
    if (*str == '\0') {
        return 0; // Empty line
    }

    char *colon = strchr(str, ':');
    if (colon) {
        *colon = '\0';
        char *lbl = trim(str);
        strncpy(parsed->label, lbl, MAX_TOKEN_LENGTH - 1);
        str = colon + 1;
        str = trim(str);
    }

    if (*str == '\0') {
        return 1; // Line had only a label
    }

    char *token = strtok(str, " \t\r\n,");
    if (token) {
        strncpy(parsed->mnemonic, token, MAX_TOKEN_LENGTH - 1);
    } else {
        return 1;
    }

    while ((token = strtok(NULL, " \t\r\n,")) != NULL) {
        if (parsed->num_operands < MAX_OPERANDS) {
            strncpy(parsed->operands[parsed->num_operands], token, MAX_TOKEN_LENGTH - 1);
            parsed->num_operands++;
        }
    }

    return 1;
}
