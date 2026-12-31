#include "lexer/lexer.h"
#include "lexer_scan.h"
#include "str_buf/str_buf.h"
#include "token/token_internal.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INIT_TOKEN_CAP 30

void lexer_advance(Lexer *l)
{
    l->cur = l->peek;
    l->peek = l->peek2;
    l->peek2 = fgetc(l->file);

    if (l->cur == '\n') {
        l->cur_line++;
        l->cur_col = 0;
    } else {
        l->cur_col++;
    }
}

static bool _lexer_init(Lexer *l, const char *path)
{
    *l = (Lexer){0};

    l->file = fopen(path, "r");
    if (!l->file) {
        return false;
    }

    l->tokens = token_arr_init(INIT_TOKEN_CAP);
    if (!l->tokens) {
        fclose(l->file);
        l->file = NULL;
        return false;
    }

    l->cur = fgetc(l->file);
    l->peek = fgetc(l->file);
    l->peek2 = fgetc(l->file);

    l->cur_line = 1;
    l->cur_col = 1;
    l->tok_start_line = 1;
    l->tok_start_col = 1;
    l->err_count = 0;

    l->overflow = false;

    strbuf_init(&l->cur_word);

    return true;
}

void Lexer_deinit(Lexer *l)
{
    if (!l) {
        return;
    }

    TokenArrStatus status = TOKENARR_OK;

    if (l->tokens) {
        if ((status = token_arr_deinit(&l->tokens)) != TOKENARR_OK) {
            fprintf(stderr, "Failed to deinitialize tokens, status: %d\n",
                    status);
        }
    }

    if (l->file) {
        fclose(l->file);
    }
}

bool Lexer_lex(Lexer *l, const char *path)
{
    if (!_lexer_init(l, path)) {
        return false;
    }

    while (l->cur != EOF) {
        scan_token(l);
        lexer_advance(l);
    }

    Token eof;
    StrBuf empty;

    strbuf_init(&empty);
    token_init_type(&eof, TOK_EOF, &empty, l->cur_line, l->cur_col);

    if ((token_arr_append(l->tokens, &eof)) != TOKENARR_OK) {
        Lexer_deinit(l);
        return false;
    }

    return true;
}

const TokenArr *Lexer_tokens(const Lexer *l)
{
    return l ? l->tokens : NULL;
}
