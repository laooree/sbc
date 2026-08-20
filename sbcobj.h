#ifndef SBC_OBJECTS_H
#define SBC_OBJECTS_H

#define SBC_TYPE_SYMBOL 0
#define SBC_TYPE_INT    1
#define SBC_TYPE_FLOAT  2

typedef struct {
    int type;
    union {
        long   i;
        double f;
        char  *sym;
    } as;
} SBCObj;


// ----- Goodies -----------------------------------------------------------------------------------
void print_object(SBCObj obj);

#endif // SBC_OBJECTS_H
