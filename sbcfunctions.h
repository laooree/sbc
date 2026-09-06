#ifndef SBC_FUNCTIONS_H
#define SBC_FUNCTIONS_H

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "sbctypedef.h"
#include "sbcstack.h"
#include "sbcalloc.h"


/* ----- Context initialization ----------------------------------------------------------------- */
/* Return a pointer to an initialized program context. The context contains
   all the builtin functions entries. */
Context *context_initialize(void);




#endif /* SBC_FUNCTIONS_H */
