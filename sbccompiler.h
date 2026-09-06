#ifndef SBC_COMPILER_H
#define SBC_COMPILER_H

#include "sbctypedef.h"
#include "sbcobj.h"
#include "sbcstack.h"
#include "sbcfunctions.h"
#include "sbcalloc.h"


/* ----- Program execution ---------------------------------------------------------------------- */
/* Initialize the structure containing the compiled program. */
Program *program_initialize(void);

/* Push SBCObj in the program structure. */
void program_push(Program *prg, SBCObj obj);

/* Compile the program into a list of numbers, or function pointers. */
void program_compile(char *program_text, Context *ctx, Program *prg);

/* Execute the compiled program, by pushing in the stack the numbers or by executing
 * the necessary functions. */
void program_execute(Program *prg, Stack *stack);


/* ----- Goodies -------------------------------------------------------------------------------- */
/* Print the program list. */
void program_print(Program *prg);


#endif /* SBC_COMPILER_H */
