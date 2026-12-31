#ifndef LEXER_SCAN_H
#define LEXER_SCAN_H

/**
 * @file lexer_scan.h
 * @brief Recognition of a single token from the lexer's current position.
 *
 * @note Internal header, not part of the public API.
 */

#include "lexer/lexer.h"

/**
 * @brief Moves the lexer one character forward.
 *
 * Shifts @c cur, @c peek and @c peek2, reads a new character into
 * @c peek2 and updates the line and column of @c cur. When @c cur becomes a
 * newline, the line counter increases and the column is set to 0, so the
 * next character is at column 1.
 *
 * @pre @p l is not NULL and its file is open.
 *
 * @param l Lexer to advance.
 */
void lexer_advance(Lexer *l);

/**
 * @brief Reads one token starting at the current character.
 *
 * Looks at @c l->cur to decide what kind of token starts there, consumes
 * all of its characters and appends the result to the token array of the
 * lexer. Whitespace and comments consume their characters but produce no
 * token, except for a block comment that is never closed, which produces
 * TOK_UNTERMINATED_COMMENT. Malformed input produces one of the error
 * tokens instead of failing.
 *
 * @par Position convention
 * On entry, @c l->cur is the first character of the token. On return,
 * @c l->cur is the last character that belongs to it (or the same
 * character, if nothing was consumed). The caller must call
 * lexer_advance() afterwards to move on to the next token.
 *
 * @pre @p l is not NULL and @c l->cur is not EOF.
 *
 * @param l Lexer to read from and to add the token to.
 */
void scan_token(Lexer *l);

#endif
