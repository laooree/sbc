#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "sbccompiler.h"

/* TODO: On Program reallocation failure, execute the program instead of exiting, clear it, and
 * resume parsing from where the failure happened. */


// ----- Memory allocator --------------------------------------------------------------------------
/* Automatically raise an error on allocation failures. */
void *xmalloc(size_t sz) {
    void *p = malloc(sz);

    if (p == 0) {
        fprintf(stderr, "fatal: unable to allocate %ld bytes.", sz);
        exit(1);
    }
    return p;
}

/* Automatically raise an error on allocation failure or reallocation overflow. */
void *xrealloc(void *p, size_t sz) {
    void *pnew = realloc(p, sz);

    if (pnew == 0) {
        fprintf(stderr, "fatal: unable to reallocate %ld bytes.", sz);
        exit(1);
    }
    return pnew;
}


// ----- Compilation -------------------------------------------------------------------------------

Program *program_initialize(void) {
    Program *prg = xmalloc(sizeof(Program));
    prg->len  = 0;
    prg->code = xmalloc(sizeof(SBCObj));
    prg->cap  = 1;

    return prg;
}


void program_push(Program *prg, SBCObj obj) {
    if (prg->len >= prg->cap - 1) {
        prg->code = xrealloc(prg->code, 2*prg->cap*sizeof(SBCObj));
        prg->cap  *= 2;
    }

    prg->code[prg->len++] = obj;
}


void program_compile(char *program_text, Program *prg) {
    char *p = program_text;

    while (*p != 0) {
        if (isspace(*p)) {
            p = skip_spaces(p);
        } else if (isdigit(*p)) {
            char *pstart = p;
            p = parse_number(p, prg);
            if (p == pstart) { // error while parsing
                p = skip_token(p);
            }
        } else {
            char *pstart = p;

            p = parse_symbol(p, prg);
            if (p == pstart) { // error while parsing
                p = skip_token(p);
            }
        }
    }
}



// ----- Parser ------------------------------------------------------------------------------------

/* Increase pointer up to the first non-space character. */
char *skip_spaces(char *p) {
    while(isspace(*p) && *p != 0) {
        p++;
    }
    return p;
}

/* Increase pointer up to the first space or NULL terminator. */
char *skip_token(char *p) {
    while(!isspace(*p) && *p != 0) {
        p++;
    }
    return p;
}

/* Parse a number and pushes it in `prg'. The unchanged pointer `*p' is returned
 * if the number format is wrong, and the number is not pushed. Remarkably, no
 * overflow check is performed. */
char *parse_number(char *p, Program *prg) {
    char *pstart = p;
    long n = 0;
    int num_sign     = 1;
    int is_float     = 0;
    int frac_length  = 0;
    int parsing_frac = 0;
    int parsing_exp  = 0;
    int exp_sign     = 1;
    int exponent     = 0;
    int incomplete   = 0;

    if (*p == '-') {
        num_sign = -1;
        p++;
    }

    while (1) {
        if (isdigit(*p)) {
            if (parsing_exp) {
                exponent = 10*exponent + (int)*p - '0';
            } else {
                n = 10*n + (int)*p - '0';
                if (parsing_frac) frac_length++;
            }
            incomplete = 0;
        } else if (*p == '.') {
            if (is_float) return pstart; // wrong format
            else {
                is_float     = 1;
                parsing_frac = 1;
            }
            incomplete = 1;
        } else if (*p == 'e' || *p == 'E') {
            if (parsing_exp) return pstart; // wrong format
            is_float     = 1;
            parsing_frac = 0;
            parsing_exp  = 1;
            incomplete = 1;
        } else if (*p == '-' && (*(p-1) == 'e' || *(p-1) == 'E')) {
            exp_sign = -1;
            incomplete = 1;
        } else break;
        p++;
    }

    if (incomplete || (!isspace(*p) && *p != 0)) return pstart;

    SBCObj obj;
    if (is_float) {
        double result = (double) n/pow(10, frac_length);
        result *= pow(10, exp_sign*exponent);
        result *= num_sign;

        obj.type = SBC_TYPE_FLOAT;
        obj.as.f = result;
    } else {
        long result = num_sign*n;
        obj.type = SBC_TYPE_INT;
        obj.as.i = result;
    }

    program_push(prg, obj);
    return p;
}


SBCObj symbol_lookup(char *name) {
    SBCObj f;
    f.type = SBC_TYPE_FUNCTION;
    f.as.fn = NULL;
    for (size_t i = 0; i < N_BUILTIN; i++) {
        if (strcmp(name, builtins[i].name) == 0) {
            f.as.fn = builtins[i].fn;
            break;
        }
    }

    return f;
}

char *parse_symbol(char *p, Program *prg) {
    char *pstart = p;
    while (!(isspace(*p) || *p == 0)) p++;

    size_t len = p - pstart;
    if (len > SYMBOL_LENGTH - 1) {
        fprintf(stderr, "Only symbols up to %d characters can be parsed.\n", SYMBOL_LENGTH - 1);
        return pstart;
    }
    char name[SYMBOL_LENGTH];
    memcpy(name, pstart, len);
    name[len] = 0;

    SBCObj f = symbol_lookup(name);
    if (f.as.fn == NULL) {
        fprintf(stderr, "Undefined symbol \"%s\".\n", name);
        return pstart;
    }

    program_push(prg, f);
    return p;
}

// ----- Execution ---------------------------------------------------------------------------------
void program_execute(Program *prg, Stack *stack) {
    for (size_t i = 0; i < prg->len; i++) {
        // Push numbers in the stack
        switch (prg->code[i].type) {
        case SBC_TYPE_INT:
            stack_push(stack, prg->code[i]);
            break;
        case SBC_TYPE_FLOAT:
            stack_push(stack, prg->code[i]);
            break;
        case SBC_TYPE_FUNCTION:
            prg->code[i].as.fn(stack);
            break;
        default:
            fprintf(stderr, "fatal: wrong type found at runtime.\n");
            exit(1);
        }
    }
}

// ----- Goodies -----------------------------------------------------------------------------------

void program_print(Program *prg) {
    printf("[ ");
    for (size_t i = 0; i < prg->len; i++) print_object(prg->code[i]);
    printf("]");
}
