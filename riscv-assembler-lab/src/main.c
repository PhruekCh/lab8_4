#include <stdio.h>
#include "assembler.h"

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <input.s> <output.txt>\n", argv[0]);
        return 1;
    }
    
    if (assemble_file(argv[1], argv[2])) {
        printf("Assembly successful.\n");
        return 0;
    } else {
        printf("Assembly failed.\n");
        return 1;
    }
}
