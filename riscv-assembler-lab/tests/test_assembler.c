#include <stdio.h>
#include "assembler.h"

int main() {
    printf("Running assembler integration test...\n");
    // Since assembler mainly performs file IO, we can test it directly or write mock file 
    // Let's create a temp file
    FILE *f = fopen("temp_test.s", "w");
    if (f) {
        fprintf(f, "loop:\n");
        fprintf(f, "add x1, x2, x3\n");
        fprintf(f, "beq x1, x2, loop\n");
        fclose(f);
        
        int r = assemble_file("temp_test.s", "temp_out.txt");
        if (r) {
            printf("PASS: simple assembly\n");
        } else {
            printf("FAIL: simple assembly failed\n");
        }
    }
    return 0;
}
