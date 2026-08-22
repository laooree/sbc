#ifndef SBC_TYPEDEF_H
#define SBC_TYPEDEF_H

#define SBC_TYPE_INT      0
#define SBC_TYPE_FLOAT    1
#define SBC_TYPE_FUNCTION 2
#define SBC_TYPE_USERWORD 4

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
} FuncEntry;

// User-defined word entry
// typedef struct UserWordEntry {
//     char *name;
//     UserWord body;
//     struct UserWordEntry *next;
// } UserWordEntry;

// User-defined words table (linked list)
// typedef struct {
//     UserWordEntry *head;
// } WordTable;

typedef struct {
    int type;
    union {
        long    i;
        double  f;
        SBCFunc fn;
        // UserWordEntry *word;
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
