#include <stdio.h>

#include "sbcobj.h"


// ----- Goodies -----------------------------------------------------------------------------------
void print_object(SBCObj obj) {
    switch (obj.type) {
    case SBC_TYPE_SYMBOL:
        printf("%s ", obj.as.sym);
        break;
    case SBC_TYPE_INT:
        printf("%ld ", obj.as.i);
        break;
    case SBC_TYPE_FLOAT:
        printf("%f ", obj.as.f);
        break;
    default:
        printf("~~~ ");
        break;
    }
}
