#ifndef SBC_ALLOCATOR_H
#define SBC_ALLOCATOR_H

#include <stdio.h>
#include <stdlib.h>


/* Malloc wrapper that raise an error in allocation failure. */
void *xmalloc(size_t sz);

/* Realloc wrapper that raise an error in reallocation failure. */
void *xrealloc(void *ptr, size_t sz);


#endif /* SBC_ALLOCATOR_H */
