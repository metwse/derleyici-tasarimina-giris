/**
 * @file interpreter.h
 * @brief C-minus bytecode interpreter.
 */

#ifndef CM_INTERPRETER_H
#define CM_INTERPRETER_H

#include "containers.h"

struct stmt;  /* ast.h */


/** @brief C-minus interpreter'ı. */
struct interpreter {
	/** interpreter'daki değişkenlerin isimleri */
	struct map variable_names;
	/** interpreter'daki değişkenlerin değerleri */
	struct stack variables;
	/** interpreter'ın işlemler için kullandığı stack */
	struct stack vm_stack;
};

/** @brief Compile edilmiş C-minus kod bloğu. */
struct chunk {
	/** bir bytecode bloğu */
	struct stack bytes;
	/** inspect keyword'ü için tutulan chunk'lar */
	struct stack inspect_chunks;
	/** orijinal statement */
	struct stmt *stmt;
};


/** @brief Interpreter'ı initialize eder. */
void interpreter_init(struct interpreter *);

/** @brief Bir kod bloğunu çalıştırır. */
void interpreter_execute(struct interpreter *, const struct chunk *);

/** @brief Interpreter tarafından tahsis edilmiş belleği temizler. */
void interpreter_destroy(struct interpreter *);

/** @brief Bir statement'i chunk'a derler. */
struct chunk *interpreter_chunk_compile(struct interpreter *, struct stmt *);

/** @brief Bir chunk'ın kullandığı belleği temizler. */
void chunk_destroy(struct chunk *);


#endif
