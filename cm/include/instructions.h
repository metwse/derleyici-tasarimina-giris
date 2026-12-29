/**
 * @file instructions.h
 * @brief C-minus bytecode interpreter instructions
 * */

#ifndef CM_INSTRUCTIONS_H
#define CM_INSTRUCTIONS_H


/** @brief C-minus bytecode instructions. */
enum opcode {
	OP_NUM,

	OP_ADD, OP_SUB,
	OP_MUL, OP_DIV,
	OP_MOD,

	OP_EQ, OP_LT, OP_GT,
	OP_NOT, OP_NEG,

	OP_POP, OP_INSPECT, OP_PRINT,

	OP_SETVAR, OP_GETVAR,

	OP_JNZ, OP_J
};

static const char *instructions[] = {
	"num",

	"add", "sub",
	"mul", "div",
	"mod",

	"eq", "lt", "gt",
	"not", "neg",

	"pop", "inspect", "print",

	"setvar", "getvar",

	"jnz", "j"
};


#endif
