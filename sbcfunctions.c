#include "sbcfunctions.h"


// ----- Basic math --------------------------------------------------------------------------------
int sbc_isnum(SBCObj a) {
    if (a.type != SBC_TYPE_INT && a.type != SBC_TYPE_FLOAT) return 0;
    else return 1;
}

void sbc_add(Stack *s) {
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj b = stack_pop(s);
    SBCObj a = stack_pop(s);

    if (!sbc_isnum(a) || !sbc_isnum(b)) {
        fprintf(stderr, "Not all arguments are numbers.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    SBCObj c;
    if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_INT;
        c.as.i = a.as.i + b.as.i;
    } else if (a.type == SBC_TYPE_FLOAT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f + (double)b.as.i;
    } else if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_FLOAT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = (double)a.as.i + b.as.f;
    } else {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f + b.as.f;
    }

    stack_push(s, c);
}

void sbc_sub(Stack *s){
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj b = stack_pop(s);
    SBCObj a = stack_pop(s);

    if (!sbc_isnum(a) || !sbc_isnum(b)) {
        fprintf(stderr, "Not all arguments are numbers.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    SBCObj c;
    if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_INT;
        c.as.i = a.as.i - b.as.i;
    } else if (a.type == SBC_TYPE_FLOAT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f - (double)b.as.i;
    } else if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_FLOAT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = (double)a.as.i - b.as.f;
    } else {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f - b.as.f;
    }

    stack_push(s, c);
}

void sbc_mul(Stack *s) {
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj b = stack_pop(s);
    SBCObj a = stack_pop(s);

    if (!sbc_isnum(a) || !sbc_isnum(b)) {
        fprintf(stderr, "Not all arguments are numbers.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    SBCObj c;
    if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_INT;
        c.as.i = a.as.i * b.as.i;
    } else if (a.type == SBC_TYPE_FLOAT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f * (double)b.as.i;
    } else if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_FLOAT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = (double)a.as.i * b.as.f;
    } else {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f * b.as.f;
    }

    stack_push(s, c);
}

void sbc_div(Stack *s) {
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj b = stack_pop(s);
    SBCObj a = stack_pop(s);

    if (!sbc_isnum(a) || !sbc_isnum(b)) {
        fprintf(stderr, "Not all arguments are numbers.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    // Check division by zero
    if ((b.type == SBC_TYPE_INT && b.as.i == 0) ||
        (b.type == SBC_TYPE_FLOAT && b.as.f == 0.0)) {
        fprintf(stderr, "Can't divide by zero.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    SBCObj c;
    if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_INT) {
        if (a.as.i % b.as.i == 0) {
            c.type = SBC_TYPE_INT;
            c.as.i = a.as.i / b.as.i;
        } else {
            c.type = SBC_TYPE_FLOAT;
            c.as.f = (double)a.as.i / (double)b.as.i;
        }
    } else if (a.type == SBC_TYPE_FLOAT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f / (double)b.as.i;
    } else if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_FLOAT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = (double)a.as.i / b.as.f;
    } else {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = a.as.f / b.as.f;
    }

    stack_push(s, c);
}

void sbc_pow(Stack *s) {
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj b = stack_pop(s);
    SBCObj a = stack_pop(s);

    if (!sbc_isnum(a) || !sbc_isnum(b)) {
        fprintf(stderr, "Not all arguments are numbers.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    SBCObj c;
    if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_INT;
        c.as.i = (long) pow(a.as.i, b.as.i);
    } else if (a.type == SBC_TYPE_FLOAT && b.type == SBC_TYPE_INT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = pow(a.as.f, b.as.i);
    } else if (a.type == SBC_TYPE_INT && b.type == SBC_TYPE_FLOAT) {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = pow(a.as.i, b.as.f);
    } else {
        c.type = SBC_TYPE_FLOAT;
        c.as.f = pow(a.as.f, b.as.f);
    }

    stack_push(s, c);
}

void sbc_rem(Stack *s) {
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj b = stack_pop(s);
    SBCObj a = stack_pop(s);

    if (a.type != SBC_TYPE_INT || b.type != SBC_TYPE_INT) {
        fprintf(stderr, "Only integers are currently supported by \"%\".\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    // Check division by zero
    if (b.type == SBC_TYPE_INT && b.as.i == 0) {
        fprintf(stderr, "Can't divide by zero.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    SBCObj c;
    c.type = SBC_TYPE_INT;
    c.as.i = a.as.i % b.as.i;

    stack_push(s, c);
}


// ----- Operations on the stack -------------------------------------------------------------------
void sbc_swap(Stack *s) {
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj a = stack_pop(s);
    SBCObj b = stack_pop(s);

    stack_push(s, a);
    stack_push(s, b);
}

void sbc_dup(Stack *s) {
    if (s->top == 0) {
        fprintf(stderr, "Nothing to duplicate: stack is empty.\n");
        return;
    }
    stack_push(s, stack_peek(s));
}

void sbc_rm(Stack *s) {
    if (s->top == 0) {
        fprintf(stderr, "Nothing to remove: stack is empty.\n");
        return;
    }

    stack_pop(s);
}

void sbc_clear(Stack *s) {
    for(size_t i = s->top; i > 0; i--) {
        stack_pop(s);
    }
}

void sbc_length(Stack *s) {
    SBCObj a;
    a.type = SBC_TYPE_INT;
    a.as.i = s->top;
    stack_push(s, a);
}
