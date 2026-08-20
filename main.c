#include <stdio.h>
#include <stdlib.h>

#include "sbcobj.h"
#include "sbcstack.h"
#include "sbccompiler.h"


int main(int argc, char **argv) {

    Program *prg = program_initialize();
    Stack stack = stack_initialize();

    if (argc == 2) {
        FILE *f = fopen(argv[1], "r");
        if (f==NULL) {
            fprintf(stderr, "File \"%s\" not found.\n", argv[1]);
            exit(1);
        }
        fseek(f, 0, SEEK_END);
        long filesize = ftell(f);
        fseek(f, 0, SEEK_SET);

        char *program_text = xmalloc(filesize+1);
        fread(program_text, filesize, 1, f);
        fclose(f);
        program_text[filesize] = 0; // null terminator

        program_compile(program_text, prg);

    } else {
        fprintf(stderr, "Usage: ./sbc <filename>.\n");
        exit(1);
    }

    program_execute(prg, &stack);
    printf("Stack: "); stack_print(&stack);

    printf("\n");
};
