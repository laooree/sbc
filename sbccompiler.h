#ifndef SBC_COMPILER_H
#define SBC_COMPILER_H

#include "sbctypedef.h"
#include "sbcobj.h"
#include "sbcstack.h"
#include "sbcfunctions.h"


// ----- Parsing -----------------------------------------------------------------------------------
char *skip_spaces(char *p);
char *skip_token(char *p);
char *parse_number(char *p, Program *prg);
char *parse_symbol(char *p, Program *prg);


// ----- Program execution -------------------------------------------------------------------------
Program *program_initialize(void);
void program_push(Program *prg, SBCObj obj);
void program_compile(char *program_text, Program *prg);
void program_execute(Program *prg, Stack *stack);


// ----- Goodies -----------------------------------------------------------------------------------
void program_print(Program *prg);
void *xmalloc(size_t sz);


#endif // SBC_COMPILER_H
