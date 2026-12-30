/**
 * @file inspect.h
 * @brief C-minus statement'lerini incelemek için ek fonksiyonlar.
 */

#ifndef CM_INSPECT_H
#define CM_INSPECT_H

#include <stdio.h>

struct stmt;  /* ast.h */
struct chunk;  /* interpreter.h */


/** @brief C-minus statement'ini, Grahpviz formatında yazdırır. */
void fprint_ast(FILE *out, const struct stmt *stmt);

/** @brief C-minus chunk'ının disassemble edilmiş hâlini yazdırır. */
void fprint_disasm(FILE *out, const struct chunk *chunk);


#endif
