#include "../include/containers.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>


#define INITIAL_CAP 64


void stack_init(struct stack *s, size_t item_size)
{
	s->cap = INITIAL_CAP;
	s->len = 0;
	s->item_size = item_size;
	s->data = malloc(item_size * INITIAL_CAP);
}

void stack_destroy(struct stack *s)
{
	free(s->data);
}

void *stack_pop(struct stack *s)
{
	return stack_multipop(s, 1);
}

void *stack_multipop(struct stack *s, size_t item_count)
{
	assert(s->len >= item_count && "stack underflow");

	void *item = stack_at(s, s->len - item_count);

	s->len -= item_count;

	return item;
}

void *stack_push(struct stack *s, void *item)
{
	return stack_multipush(s, item, 1);
}

void *stack_multipush(struct stack *s, void *items, size_t item_count)
{
	while (s->len + item_count >= s->cap) {
		s->cap *= 2;

		s->data = realloc(s->data, s->cap * s->item_size);
	}

	void *bottom = stack_at(s, s->len);
	memcpy(bottom, items, s->item_size * item_count);

	s->len += item_count;

	return bottom;
}

void *stack_top(struct stack *s)
{
	return stack_peek(s, 0);
}

void *stack_at(struct stack *s, size_t index)
{
	return &s->data[index * s->item_size];
}

void *stack_peek(struct stack *s, size_t index)
{
	assert(s->len > 0 && "stack underflow");

	return stack_at(s, stack_len(s) - index - 1);
}


size_t stack_len(const struct stack *s)
{
	return s->len;
}
