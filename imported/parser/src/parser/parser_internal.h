#ifndef PARSER_INTERNAL_H
#define PARSER_INTERNAL_H

#include "parser/parser.h"
#include "parser/ast.h"

#include <stdbool.h>

// TODO: add better docs
// Reads a type starting n tokens ahead. Returns its length in tokens, 0 if none.
size_t scan_type(const Parser *p, size_t n, DataType *out);

bool parse_type(Parser *p, DataType *out);

#endif // PARSER_INTERNAL_H
