#include "registers.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int parse_register(const char *name) {
    if (!name) return -1;
    if (name[0] != 'x') return -1;
    
    // Check if the remaining characters are digits
    int len = strlen(name);
    if (len < 2 || len > 3) return -1;

    for (int i = 1; i < len; i++) {
        if (!isdigit((unsigned char)name[i])) {
            return -1;
        }
    }

    int reg_num = atoi(&name[1]);
    if (reg_num >= 0 && reg_num <= 31) {
        return reg_num;
    }
    
    return -1;
}
