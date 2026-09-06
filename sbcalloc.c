#include "sbcalloc.h"


void *xmalloc(size_t sz){
    void *ptr = malloc(sz);
    if (ptr == NULL) {
        fprintf(stderr, "fatal: unable to allocate %ld bytes.", sz);
        exit(1);
    }
    return ptr;
}


void *xrealloc(void *ptr, size_t sz) {
    void *pnew = realloc(ptr, sz);

    if (pnew == 0) {
        fprintf(stderr, "fatal: unable to reallocate %ld bytes.", sz);
        exit(1);
    }
    return pnew;
}

