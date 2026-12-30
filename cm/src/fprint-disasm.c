#include "../include/inspect.h"
#include "../include/instructions.h"
#include "../include/interpreter.h"
#include "interpreter.h"

#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>


static const char *instruction_str[] = {
	"num",

	"add", "sub",
	"mul", "div",
	"mod",

	"eq", "lt", "gt",
	"not", "neg",

	"pop", "inspect", "print",

	"setvar", "getvar",

	"jz", "j"
};


void fprint_disasm(FILE *out, const struct chunk *c)
{
	size_t idx = 0;

	while (idx < stack_len(&c->bytes)) {
		fprintf(out, "%zu", idx);

		char op_; read_byte(op_);
		enum opcode op = op_;

		fprintf(out, "\t%s", instruction_str[op]);

		switch (op) {
		case OP_NUM: {
			double num; read_double(num);
			fprintf(out, "\t%g\n", num);
			break;
		}
		case OP_INSPECT: {
			void *stmt; read_pointer(stmt);
			fprintf(out, "\t%p\n", stmt);
			break;
		}

		case OP_SETVAR:
		case OP_GETVAR: {
			size_t var_id; read_size_t(var_id);
			fprintf(out, "\t%zu\n", var_id);
			break;
		}

		case OP_JZ:
		case OP_J: {
			int64_t offset; read_int64_t(offset);
			fprintf(out, "\t%"PRIi64"\n", offset);
			break;
		}

		default:
			fprintf(out, "\n");
			break;
		}
	}
}
