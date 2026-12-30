#include "../include/ast.h"
#include "../include/containers.h"
#include "../include/interpreter.h"
#include "../include/instructions.h"
#include "common.h"
#include "interpreter.h"

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>


static void compile_expr(struct interpreter *i,
			 struct chunk *c,
			 struct expr *e)
{
	if (e == NULL)
		return;

	switch (e->ty) {
	case EXPR_BINARY_OP:
		compile_expr(i, c, e->binary_op.lhs);
		compile_expr(i, c, e->binary_op.rhs);

		switch (e->binary_op.ty) {
		case EXPR_BINARY_OP_ADD:
			emit_byte(OP_ADD);
			break;
		case EXPR_BINARY_OP_SUB:
			emit_byte(OP_SUB);
			break;
		case EXPR_BINARY_OP_MUL:
			emit_byte(OP_MUL);
			break;
		case EXPR_BINARY_OP_DIV:
			emit_byte(OP_DIV);
			break;
		case EXPR_BINARY_OP_MOD:
			emit_byte(OP_MOD);
			break;
		case EXPR_BINARY_OP_EQ:
			emit_byte(OP_EQ);
			break;
		case EXPR_BINARY_OP_NOTEQ:
			emit_byte(OP_EQ);
			emit_byte(OP_NOT);
			break;
		case EXPR_BINARY_OP_LT:
			emit_byte(OP_LT);
			break;
		case EXPR_BINARY_OP_LTEQ:
			emit_byte(OP_GT);
			emit_byte(OP_NOT);
			break;
		case EXPR_BINARY_OP_GT:
			emit_byte(OP_GT);
			break;
		case EXPR_BINARY_OP_GTEQ:
			emit_byte(OP_LT);
			emit_byte(OP_NOT);
			break;
		}

		break;

	case EXPR_UNARY_OP:
		compile_expr(i, c, e->unary_op.value);
		switch (e->unary_op.ty) {
		case EXPR_UNARY_OP_NEG:
			emit_byte(OP_NEG);
			break;

		case EXPR_UNARY_OP_NOT:
			emit_byte(OP_NOT);
			break;

		}
		break;

	case EXPR_NUM:
		emit_byte(OP_NUM);
		emit_double(e->num);
		break;

	case EXPR_VAR:
		emit_byte(OP_GETVAR);
		emit_size_t(interpreter_get_var_id(i,
						   e->var.var_name,
						   e->var.var_name_len));
		break;
	}
}

static void compile_stmt(struct interpreter *i,
			 struct chunk *c,
			 struct stmt *s)
{
	if (s == NULL)
		return;

	switch (s->ty) {
	case STMT_ASGN:
		compile_expr(i, c, s->asgn.value);
		emit_byte(OP_SETVAR);
		emit_size_t(interpreter_get_var_id(i,
						   s->asgn.var_name,
						   s->asgn.var_name_len));
		break;

	case STMT_EXPR:
		compile_expr(i, c, s->expr.value);
		emit_byte(OP_POP);
		break;

	case STMT_IF: {
		compile_expr(i, c, s->if_.cond);

		emit_byte(OP_JZ);
		emit_int64_t(0);
		int64_t len_before_if_body = stack_len(&c->bytes);

		compile_stmt(i, c, s->if_.opt_body);

		int64_t len_before_else_body;
		if (s->if_.opt_else_body != NULL) {
			emit_byte(OP_J);
			emit_int64_t(0);
			len_before_else_body = stack_len(&c->bytes);
		}

		int64_t if_body_len =
			stack_len(&c->bytes) - len_before_if_body;
		void *jz_offset_operand =
			stack_peek(&c->bytes, sizeof(int64_t) - 1 + if_body_len);
		memcpy(jz_offset_operand, &if_body_len, sizeof(int64_t));

		if (s->if_.opt_else_body != NULL) {
			compile_stmt(i, c, s->if_.opt_else_body);

			int64_t else_body_len =
				stack_len(&c->bytes) - len_before_else_body;
			void *j_offset_operand =
				stack_peek(&c->bytes, sizeof(int64_t) - 1 + else_body_len);
			memcpy(j_offset_operand, &else_body_len, sizeof(int64_t));
		}
		break;
	}

	case STMT_INSPECT:
		emit_byte(OP_INSPECT);
		if (s->inspect.opt_stmt != NULL) {
			struct chunk *inspect_chunk =
				interpreter_chunk_compile(i, s->inspect.opt_stmt);
			s->inspect.opt_stmt = NULL;

			stack_push(&c->inspect_chunks, &inspect_chunk);
			emit_pointer(inspect_chunk);
		} else {
			emit_pointer(NULL);
		}
		break;

	case STMT_PRINT:
		compile_expr(i, c, s->print.value);
		emit_byte(OP_PRINT);
		break;

	case STMT_SEQ:
		compile_stmt(i, c, s->seq.left);
		compile_stmt(i, c, s->seq.right);
		break;

	case STMT_WHILE: {
		int64_t len_before_cond = stack_len(&c->bytes);

		compile_expr(i, c, s->while_.cond);

		emit_byte(OP_JZ);
		emit_int64_t(0);
		int64_t len_before_body = stack_len(&c->bytes);

		compile_stmt(i, c, s->while_.opt_body);

		emit_byte(OP_J);
		emit_int64_t(len_before_cond - (stack_len(&c->bytes) + sizeof(int64_t)));

		int64_t body_len =
			stack_len(&c->bytes) - len_before_body;
		void *jz_offset_operand =
			stack_peek(&c->bytes, sizeof(int64_t) - 1 + body_len);
		memcpy(jz_offset_operand, &body_len, sizeof(int64_t));

		break;
	}
	}
}


void chunk_destroy(struct chunk *c)
{
	while (stack_len(&c->inspect_chunks) > 0)
		chunk_destroy(*(void **) stack_pop(&c->inspect_chunks));

	stack_destroy(&c->bytes);
	stack_destroy(&c->inspect_chunks);
	stmt_free(c->stmt);

	free(c);
}

struct chunk *interpreter_chunk_compile(struct interpreter *i, struct stmt *s)
{
	struct chunk *c = xmalloc(sizeof(struct chunk));

	stack_init(&c->bytes, 1);
	stack_init(&c->inspect_chunks, sizeof(struct stmt *));
	c->stmt = s;

	compile_stmt(i, c, s);

	return c;
}

size_t interpreter_get_var_id(struct interpreter *i,
			      const char *var_name,
			      size_t var_name_len)
{
	size_t *id;
	id = map_get2(&i->variable_names, var_name, var_name_len);

	if (id == NULL) {
		size_t id = stack_len(&i->variables);
		map_insert2(&i->variable_names,
			    var_name,
			    var_name_len,
			    &id);
		stack_push(&i->variables, &(double) { 0 });
		return id;
	} else {
		return *id;
	}
}
