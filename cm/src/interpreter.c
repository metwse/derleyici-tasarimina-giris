#include "../include/containers.h"
#include "../include/inspect.h"
#include "../include/interpreter.h"
#include "../include/instructions.h"
#include "interpreter.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>


void interpreter_init(struct interpreter *i)
{
	map_init(&i->variable_names, sizeof(size_t));
	stack_init(&i->variables, sizeof(double));
	stack_init(&i->vm_stack, sizeof(double));
}

void interpreter_destroy(struct interpreter *i)
{
	map_destroy(&i->variable_names);
	stack_destroy(&i->variables);
	stack_destroy(&i->vm_stack);
}

void interpreter_execute(struct interpreter *i, const struct chunk *c)
{
	size_t idx = 0;
	double a, b;

#define pop(var) memcpy(&var, stack_pop(&i->vm_stack), sizeof(double))
#define push(val) stack_push(&i->vm_stack, &(double) { val })

#define binary_op(op) pop(a); pop(b); push(b op a)
#define unary_op(op) pop(a); push(op a)

	while (idx < stack_len(&c->bytes)) {
		char op_; read_byte(op_);
		enum opcode op = op_;

		switch (op) {
		case OP_NUM: {
			double num; read_double(num);
			push(num);
			break;
		}
		case OP_INSPECT: {
			struct chunk *inspect_chunk; read_pointer(inspect_chunk);
			if (inspect_chunk != NULL) {
				fprintf(stderr, "Abstract syntax tree:\n");
				fprint_ast(stderr, inspect_chunk->stmt);
				fprintf(stderr, "\nDisassemly:\n");
				fprint_disasm(stderr, inspect_chunk);
			} else {
				fprintf(stderr, "(nothing to inspect)\n");
			}
			break;
		}

		case OP_SETVAR:
		case OP_GETVAR: {
			size_t var_id; read_size_t(var_id);

			if (op == OP_SETVAR) {
				double *var = stack_at(&i->variables, var_id);
				pop(a);
				memcpy(var, &a, sizeof(double));
			} else {
				double *var = stack_at(&i->variables, var_id);
				memcpy(&a, var, sizeof(double));
				push(a);
			}

			break;
		}

		case OP_JZ:
		case OP_J: {
			int64_t offset; read_int64_t(offset);

			if (op == OP_J) {
				idx += offset;
			} else {
				pop(a);
				if (!a)
					idx += offset;
			}

			break;
		}

		case OP_ADD: binary_op(+); break;
		case OP_SUB: binary_op(-); break;
		case OP_MUL: binary_op(*); break;
		case OP_DIV: binary_op(/); break;
		case OP_MOD: pop(a); pop(b); push(fmod(b, a)); break;

		case OP_EQ: binary_op(==); break;
		case OP_LT: binary_op(<); break;
		case OP_GT: binary_op(>); break;
		case OP_NOT: unary_op(!); break;
		case OP_NEG: unary_op(-); break;

		case OP_POP: pop(a); break;
		case OP_PRINT:
			pop(a);
			printf("%g\n", a);
			break;
		}
	}
}
