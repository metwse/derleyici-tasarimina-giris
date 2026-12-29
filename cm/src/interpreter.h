/* interpreter yardımcı fonksiyonları */

#ifndef CM_SRC_INTERPRETER_H
#define CM_SRC_INTERPRETER_H

#include <stddef.h>
#include <string.h>  // IWYU pragma: export
#include <stdint.h>  // IWYU pragma: export

struct interpreter; /* ../interpreter.h */


#define emit(type, value) stack_multipush(&c->bytes, &(type) { value }, sizeof(type))
#define emit_byte(v) emit(char, v)
#define emit_double(v) emit(double, v)
#define emit_size_t(v) emit(size_t, v)
#define emit_int64_t(v) emit(int64_t, v)
#define emit_pointer(v) emit(void *, v)

#define read(var, size) { memcpy(&var, stack_at((struct stack *) &c->bytes, idx), size); idx += size; }
#define read_byte(var) read(var, 1)
#define read_double(var) read(var, sizeof(double))
#define read_size_t(var) read(var, sizeof(size_t))
#define read_int64_t(var) read(var, sizeof(int64_t))
#define read_pointer(var) read(var, sizeof(void *))


size_t interpreter_get_var_id(struct interpreter *,
			      const char *var_name,
			      size_t var_name_len);


#endif
