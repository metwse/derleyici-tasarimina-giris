#include "../include/ast.h"
#include "../include/inspect.h"
#include "../include/interpreter.h"
#include "../include/parser.h"
#include "common.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
	struct interpreter i;
	interpreter_init(&i);

	char buf[8192];

	size_t len = 0;
	printf("C-minus yazılım dili - Metehan Selvi <me@metehanselvi.com>\n"
	       ">>> ");
	while (fgets(buf + len, sizeof(buf) - len, stdin) != NULL) {
		len += strlen(buf + len);

		if (len >= 2 && buf[len - 2] == '\\' && buf[len - 1] == '\n') {
			buf[len - 2] = '\n';
			buf[--len] = '\0';
			printf("... ");
			continue;
		}

		const char *source = buf;
		while (1) {
			while (isspace((unsigned char) *source))
				source++;
			if (*source == '\0')
				break;

			struct stmt *stmt = parse(&source);
			if (stmt == (void *) -1) {
				report("syntax error near: %s", source);
				break;
			}

			struct chunk *c = interpreter_chunk_compile(&i, stmt);
			interpreter_execute(&i, c);
			chunk_destroy(c);
		}

		len = 0;
		printf(">>> ");
	}

	interpreter_destroy(&i);
}
