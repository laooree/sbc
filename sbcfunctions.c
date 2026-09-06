#include "sbcfunctions.h"
#include "sbcstack.h"

/* ----- Basic math ----------------------------------------------------------------------------- */
/* Return 1 if `a' is a number. */
int sbc_isnum(SBCObj a) {
    if (a.type != SBC_TYPE_INT && a.type != SBC_TYPE_FLOAT) return 0;
    else return 1;
}

/* Sum two numbers from the stack. */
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

/* Subtract two numbers from the stack. */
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

/* Multiply two numbers from the stack. */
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

/* Division two numbers from the stack. */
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

    /* Check division by zero */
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

/* Elevate the one before the last number in the stack to the power
 * of the last number in the stack. */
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

/* Take the remainder of the division of the last two numbers in the stack. */
void sbc_rem(Stack *s) {
    if (s->top < 2) {
        fprintf(stderr, "Not enough elements in the stack.\n");
        return;
    }

    SBCObj b = stack_pop(s);
    SBCObj a = stack_pop(s);

    if (a.type != SBC_TYPE_INT || b.type != SBC_TYPE_INT) {
        fprintf(stderr, "Only integers are supported by \"%%\".\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    /* Check division by zero */
    if (b.type == SBC_TYPE_INT && b.as.i == 0) {
        fprintf(stderr, "Can't divide by zero.\n");
        stack_push(s, a); stack_push(s, b); return;
    }

    SBCObj c;
    c.type = SBC_TYPE_INT;
    c.as.i = a.as.i % b.as.i;

    stack_push(s, c);
}


/* ----- Operations on the stack ---------------------------------------------------------------- */
/* Swap the last two numbers in the stack. */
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

/* Duplicate the last element in the stack. */
void sbc_dup(Stack *s) {
    if (s->top == 0) {
        fprintf(stderr, "Nothing to duplicate: stack is empty.\n");
        return;
    }
    stack_push(s, stack_peek(s));
}

/* Remove the last element from the stack. */
void sbc_rm(Stack *s) {
    if (s->top == 0) {
        fprintf(stderr, "Nothing to remove: stack is empty.\n");
        return;
    }

    stack_pop(s);
}

/* Empty the stack. */
void sbc_clear(Stack *s) {
    for(size_t i = s->top; i > 0; i--) {
        stack_pop(s);
    }
}

/* Add the stack length as a number to the stack. */
void sbc_length(Stack *s) {
    SBCObj a;
    a.type = SBC_TYPE_INT;
    a.as.i = s->top;
    stack_push(s, a);
}


/* ----- Exiting the program -------------------------------------------------------------------- */
/* Exit SBC after printing the stack content . */
void sbc_exit(Stack *s) {
    printf("\nStack: "); stack_print(s);
    printf("\n");
    exit(1);
}

/* ----- Functions registration ----------------------------------------------------------------- */

/* Register a builtin C function in the context. */
void register_builtin(Context *ctx, char *name, SBCFunc fn) {
    SBCFuncEntry *fcn = xmalloc(sizeof(SBCFuncEntry));

    fcn->name = name;
    fcn->fn = fn;
    fcn->next = ctx->builtins.head;
    ctx->builtins.head = fcn;
}

/* Register all the C builtin functions. */
void initialize_builtin_funclist(Context *ctx) {
    register_builtin(ctx, "+",      sbc_add);
    register_builtin(ctx, "-",      sbc_sub);
    register_builtin(ctx, "*",      sbc_mul);
    register_builtin(ctx, "/",      sbc_div);
    register_builtin(ctx, "^",      sbc_pow);
    register_builtin(ctx, "%",      sbc_rem);
    register_builtin(ctx, "swap",   sbc_swap);
    register_builtin(ctx, "dup",    sbc_dup);
    register_builtin(ctx, "rm",     sbc_rm);
    register_builtin(ctx, "clear",  sbc_clear);
    register_builtin(ctx, "length", sbc_length);
    register_builtin(ctx, ":q",     sbc_exit);
};


/* ----- Context initialization ----------------------------------------------------------------- */

/* Create the program context, registering the builtin functions. */
Context *context_initialize(void) {
    Context *ctx = xmalloc(sizeof(Context));
    ctx->builtins.head = NULL;
    initialize_builtin_funclist(ctx);
    return ctx;
}

