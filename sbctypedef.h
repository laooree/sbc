#ifndef SBC_TYPEDEF_H
#define SBC_TYPEDEF_H

typedef enum {
    SBC_TYPE_INT,
    SBC_TYPE_FLOAT,
    SBC_TYPE_FUNCTION,
} SBCType;

/* How many characters long a symbol can be */
#define SYMBOL_LENGTH 256

/* The stack is "STACK_MAX-1" long */
#define STACK_MAX 1024

/* Stack */
typedef struct Stack Stack;

/* Builtin function */
typedef void (*SBCFunc)(Stack *);

/* Function lookup is O(n), but this is no issue as this is only
 * happening at compilation time, not at runtime. */

/* Function list is implemented as linked list. */
/* Builtin function list entry */
typedef struct SBCFuncEntry {
    char *name;
    SBCFunc fn;
    struct SBCFuncEntry *next;
} SBCFuncEntry;

typedef struct {
    SBCFuncEntry *head;
} SBCFuncList;

/* Objects */
typedef struct {
    int type;
    union {
        long    i;
        double  f;
        SBCFunc fn;
    } as;
} SBCObj;

typedef struct {
    SBCObj *code;
    size_t len; /* first free slot */
    size_t cap; /* total allocated slots*/
} Program;

struct Stack {
    SBCObj data[STACK_MAX];
    size_t top; /* first free slot */
};

typedef struct {
    SBCFuncList builtins;
} Context;



#endif /* SBC_TYPEDEF_H */
