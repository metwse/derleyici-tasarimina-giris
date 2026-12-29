#include "../include/ast.h"
#include "../include/inspect.h"
#include "../include/interpreter.h"
#include "../include/parser.h"

#include <assert.h>
#include <stdio.h>


int main(void)
{
	struct interpreter interpreter;
	interpreter_init(&interpreter);

	const char *valid[] = {
		"if (x> 0) { inspect 1 + 2; print 3 / 2; x = 1 + 2; ;;; }",
		"if (1) ; else if (2) { } else ;",
		"while (x >0);",
		"{ ; 1; 1 +1; 1-1-1----1; !!1; a * +b; c % d; 1*2 ;;}",
		"print 1 == 2 != 3 > 4 >= 5 < 6 <= 7;",
		"1 + 2 / (3 * 4);",
		"if (1) ;"
	};

	for (size_t i = 0; i < sizeof(valid) / sizeof(char *); i++) {
		struct stmt *stmt = parse(&valid[i]);

		assert(valid[i][0] == '\0');
		assert(stmt != (void *) -1 && stmt != NULL);

		fprint_ast(stdout, stmt);

		struct chunk *c = interpreter_chunk_compile(&interpreter, stmt);

		fprint_disasm(stdout, c);

		chunk_destroy(c);
	}

	const char *invalid[] = {
		"{ ;",
		"{ 1;",
		"inspect",
		"inspect 1",
		"if (",
		"if (1)",
		"print",
		"print 1",
		"print inspect 1;",
		"while (",
		"while (1)",
		"x = ",
		"x = 1",
		"1 = 1;",
		"123 +",
		"123 *;",
		"!",
		"!print",
		"-",
		"-print",
		"print 1 + (2;",
		"+",
	};

	for (size_t i = 0; i < sizeof(invalid) / sizeof(char *); i++) {
		struct stmt *stmt = parse(&invalid[i]);

		assert(stmt == (void *) -1);
	}

	interpreter_destroy(&interpreter);
}
