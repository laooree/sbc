#ifndef SBC_TYPEDEF_H
#define SBC_TYPEDEF_H

typedef enum {
    SBC_TYPE_INT,
    SBC_TYPE_FLOAT,
    SBC_TYPE_FUNCTION,
} SBCType;

// #define SBC_TYPE_INT      0
// #define SBC_TYPE_FLOAT    1
// #define SBC_TYPE_FUNCTION 2

// How many characters long a symbol can be
#define SYMBOL_LENGTH 256

// The stack is "STACK_MAX-1" long
#define STACK_MAX 1024

// Stack
typedef struct Stack Stack;

// Builtin function
typedef void (*SBCFunc)(Stack *);

/* Function lookup is O(n), but this is no issue as this is only
 * happening at compilation time, not at runtime. */
// Builtin function table entry
// (table defined as static const array)
typedef struct {
    const char *name;
    SBCFunc fn;
} SBCFuncEntry;

// Objects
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
    size_t len; // first free slot
    size_t cap; // total allocated slots
} Program;

struct Stack {
    SBCObj data[STACK_MAX];
    size_t top; // first free slot
};



#endif // SBC_TYPEDEF_H
