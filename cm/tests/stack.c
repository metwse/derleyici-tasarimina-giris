#include "../include/containers.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


int main(void)
{
	srand(time(NULL));

	struct stack s;

	for (int _fuzz = 0; _fuzz < 16; _fuzz++) {
		stack_init(&s, sizeof(int));

		int limit = rand() % 1024;
		for (int i = 0; i < limit; i++) {
			assert(*(int *) stack_push(&s, &i) == i);
			assert(*(int *) stack_at(&s, i) == i);
			assert(stack_len(&s) == (size_t) i + 1);
		}

		int n = rand() % 10 + 1;
		int vals[n];
		for (int i = 0; i < n; i++)
			vals[i] = rand();

		assert(memcmp(stack_multipush(&s, vals, n),
			      vals,
			      sizeof(int) * n) == 0);

		assert(memcmp(stack_multipush(&s, vals, n),
			      vals,
			      sizeof(int) * n) == 0);
		for (int i = n; i > 0; i--)
			assert(*(int *) stack_pop(&s) == vals[i - 1]);

		assert(memcmp(stack_multipop(&s, n),
			      vals,
			      sizeof(int) * n) == 0);

		for (int i = limit; i > 0; i--) {
			assert(*(int *) stack_top(&s) == i - 1);
			assert(*(int *) stack_pop(&s) == i - 1);
		}

		stack_destroy(&s);
	}

	return EXIT_SUCCESS;
}
