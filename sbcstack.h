#ifndef SBC_STACK_H
#define SBC_STACK_H

#include <stdio.h>
#include <stdlib.h>

#include "sbcobj.h"

#define STACK_MAX 1024

typedef struct {
    SBCObj data[STACK_MAX];
    size_t top; // first free slot
} Stack;


Stack  stack_initialize(void);
void   stack_push(Stack *s, SBCObj o);
SBCObj stack_pop(Stack *s);
SBCObj stack_peek(Stack *s);
void   stack_print(Stack *s);


#endif // SBC_STACK_H
