#ifndef SBC_FUNCTIONS_H
#define SBC_FUNCTIONS_H

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "sbctypedef.h"
#include "sbcstack.h"


// ----- Builtin functions -------------------------------------------------------------------------

// Basic math
void sbc_add(Stack *s);
void sbc_sub(Stack *s);
void sbc_mul(Stack *s);
void sbc_div(Stack *s);
void sbc_pow(Stack *s);
void sbc_rem(Stack *s);

// Stack management
void sbc_swap(Stack *s);
void sbc_dup(Stack *s);
void sbc_rm(Stack *s);
void sbc_clear(Stack *s);
void sbc_length(Stack *s);


// ----- Builtin functions table -------------------------------------------------------------------

static const SBCFuncEntry builtins[] = {
    {"+", sbc_add},
    {"-", sbc_sub},
    {"*", sbc_mul},
    {"/", sbc_div},
    {"^", sbc_pow},
    {"%", sbc_rem},

    {"swap",   sbc_swap},
    {"dup",    sbc_dup},
    {"rm",     sbc_rm},
    {"clear",  sbc_clear},
    {"length", sbc_length},
};
#define N_BUILTIN (sizeof(builtins) / sizeof(builtins[0]))





#endif // SBC_FUNCTIONS_H
