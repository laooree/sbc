#ifndef SBC_STACK_H
#define SBC_STACK_H

#include <stdio.h>
#include <stdlib.h>

#include "sbctypedef.h"
#include "sbcobj.h"


Stack  stack_initialize(void);
void   stack_push(Stack *s, SBCObj o);
SBCObj stack_pop(Stack *s);
SBCObj stack_peek(Stack *s);
void   stack_print(Stack *s);


#endif /* SBC_STACK_H */
