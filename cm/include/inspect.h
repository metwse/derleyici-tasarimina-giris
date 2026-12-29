/**
 * @file inspect.h
 * @brief C-minus statement'lerini incelemek için ek fonksiyonlar.
 */

#ifndef CM_INSPECT_H
#define CM_INSPECT_H

#include <stdio.h>


struct stmt;  /* ast.h */


/** @brief C-minus statement'ini, GrahpViz formatında yazdırır. */
void fprint_ast(FILE *out, const struct stmt *stmt);


#endif
