#include "../include/ast.h"
#include "../include/inspect.h"
#include "../include/interpreter.h"
#include "../include/parser.h"
#include "common.h"

#include <stdio.h>


int main(void)
{
	char buf[8192];

	struct interpreter i;
	interpreter_init(&i);

	while (1) {
		if (fgets(buf, sizeof(buf), stdin) == NULL)
			break;
		const char *source = buf;

		struct stmt *stmt = parse(&source);

		if (stmt != (void *) -1) {
			struct chunk *c = interpreter_chunk_compile(&i, stmt);

			interpreter_execute(&i, c);

			fprint_disasm(stdout, c);
		} else {
			report("syntax error near: %s", source);
		}
	}

	interpreter_destroy(&i);
}
