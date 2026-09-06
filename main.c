#include <stdio.h>
#include <stdlib.h>
#include <editline.h>

#include "sbcobj.h"
#include "sbcstack.h"
#include "sbccompiler.h"
#include "sbcfunctions.h"
#include "sbcalloc.h"


void print_logo(void) {
    printf("\n");
    printf(" ▄█████     █████▄      ▄█████\n");
    printf(" ▀▀▀▄▄▄     ██▄▄██      ██\n");
    printf(" █████▀     ██▄▄█▀      ▀█████\n");
    printf(" _______   _______   ____________\n");
    printf("| Stack |_| Based |_| Calculator | v0.1.0\n");
    printf("`-0---0-' `-0---0-' `--0------0--'\n\n");
}


int main(int argc, char **argv) {

    Program *prg = program_initialize();
    Stack stack = stack_initialize();
    Context *ctx = context_initialize();
    char *program_text;

    if (argc == 2) {
        FILE *f = fopen(argv[1], "r");
        if (f==NULL) {
            fprintf(stderr, "File \"%s\" not found.\n", argv[1]);
            exit(1);
        }
        fseek(f, 0, SEEK_END);
        unsigned long filesize = ftell(f);
        fseek(f, 0, SEEK_SET);

        program_text = xmalloc(filesize+1);
        size_t readsize = fread(program_text, 1, filesize, f);
        if (readsize != filesize) {
            fprintf(stderr, "Could only read %lu bytes of %lu total bytes.\n", readsize, filesize);
        }
        fclose(f);
        program_text[filesize] = 0; /* null terminator */

    } else if (argc > 2) {
        fprintf(stderr, "Usage: sbc (optional: <filename>).\n");
        exit(1);
    } else {
        printf("\033[H\033[2J");
        fflush(stdout);
        print_logo();

        printf("\n");
        printf("Stack: "); stack_print(&stack);
        printf("\n");

        program_text = readline("> ");
    }

    /* REPL loop */
    while (1) {
        printf("\033[H\033[2J");
        fflush(stdout);
        print_logo();

        prg->len = 0; /* overwrite program with next compilation */
        program_compile(program_text, ctx, prg);
        free(program_text);
        program_execute(prg, &stack);

        printf("\nStack: "); stack_print(&stack);
        printf("\n");


        program_text = readline("> ");
        if (program_text == NULL) {
            exit(1);
        }
        add_history(program_text);
    }
};
