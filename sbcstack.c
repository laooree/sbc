#include <stdio.h>
#include "sbcstack.h"


Stack stack_initialize(void) {
    Stack s;
    s.top = 0;

    return s;
}


void stack_push(Stack *s, SBCObj o) {
    if (s->top >= STACK_MAX) {
        fprintf(stderr, "fatal: stack overflow.\n");
        exit(1);
    }

    s->data[s->top++] = o;
}


SBCObj stack_pop(Stack *s) {
    if (s->top <= 0) {
        fprintf(stderr, "fatal: stack underflow.\n");
        exit(1);
    }

    return s->data[--s->top];
}


/* Returns top element without popping it. */
SBCObj stack_peek(Stack *s) {
    if (s->top <= 0) {
        fprintf(stderr, "fatal: stack is empty.\n");
        exit(1);
    }

    return s->data[s->top - 1];
}


/* Returns elements count of stack `s'. */
int stack_length(Stack *s) {
    return s->top;
}


void stack_print(Stack *s) {
    printf("[ ");
    for (size_t i = 0; i < s->top; i++) print_object(s->data[i]);
    printf("]");
}
