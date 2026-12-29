#ifndef CM_SRC_COMMON_H
#define CM_SRC_COMMON_H

#include <stdio.h>  // IWYU pragma: export
#include <stddef.h>


#define __stringify_detail(a) #a
#define __stringify(a) __stringify_detail(a)

#define report(...) do { \
		fprintf(stderr, "["  __FILE__ ":" \
			__stringify(__LINE__) "] " \
			__VA_ARGS__); \
		fputc('\n', stderr); \
	} while(0)

#define assert2(c, ...) do { \
		if (!(c)) { \
			fatal("Assertion failed for: " \
			      __stringify(c) "\n> " __VA_ARGS__); \
		} \
	} while(0)

#if __unix__
#include <signal.h>  // IWYU pragma: export
#define fatal(...) do { \
		report(__VA_ARGS__); \
		raise(SIGINT); /* SIGINT for debugging */ \
	} while(0)
#else
#include <stdlib.h>  // IWYU pragma: export
#define fatal(...) do { \
		report(__VA_ARGS__); \
		exit(EXIT_FAILURE); \
	} while(0)
#endif


#define xmalloc(s) __cm_xmalloc_inner(s)

void *__cm_xmalloc_inner(size_t);


#endif
