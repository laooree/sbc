#ifndef SBC_FUNCTIONS_H
#define SBC_FUNCTIONS_H

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "sbctypedef.h"
#include "sbcstack.h"
#include "sbcalloc.h"


/* ----- Builtin functions ---------------------------------------------------------------------- */

/* Basic math */
// void sbc_add(Stack *s);
// void sbc_sub(Stack *s);
// void sbc_mul(Stack *s);
// void sbc_div(Stack *s);
// void sbc_pow(Stack *s);
// void sbc_rem(Stack *s);

/* Stack management */
// void sbc_swap(Stack *s);
// void sbc_dup(Stack *s);
// void sbc_rm(Stack *s);
// void sbc_clear(Stack *s);
// void sbc_length(Stack *s);


/* ----- Context initialization ----------------------------------------------------------------- */
Context *context_initialize(void);




#endif /* SBC_FUNCTIONS_H */
