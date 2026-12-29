/**
 * @file parser.h
 * @brief Parser
 */

#ifndef CM_PARSER_H
#define CM_PARSER_H


/** @brief Metin hâldeki C-minus kodunu tree'ye *parse eder*. */
struct stmt *parse(const char **source);


#endif
