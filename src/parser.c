#include "parser.h"

int lineno = 0;
int tokenval = NONE;


/* Globals */
FILE *target;

Scope *global_scope;
Scope *current_scope;
SymbolTable *symbol_table;

Token *current_token;
TokenStream *token_stream;
TokenStream *output_stream;

Token semi = {TOKEN_OPERATOR, ";"};


/**
 * https://norasandler.com/2017/12/15/Write-a-Compiler-3.html
 */


void parse(TokenStream *ts_in, TokenStream *ts_out, FILE *fp) {
    token_stream = ts_in;
    output_stream = ts_out;
    target = fp;
    global_scope = create_child_scope(NULL);
    current_scope = global_scope;
    current_token = ts_get_next_token(token_stream);

    symbol_table = create_SymbolTable();

    while (current_token->type != DONE) {
        // expr(); match(semi);
        translation_unit();
    }
    if (current_scope != global_scope) free(current_scope);
    free(global_scope);
}




void match(Token *token) {
    if (current_token->type == token->type && 0 == strcmp(current_token->value, token->value)) {
        current_token = ts_get_next_token(token_stream);
    } else {
        char er[256];
        sprintf(er, "syntax error in match. Expected: %d:%s, Found: %d:%s\n", token->type, token->value, current_token->type, current_token->value);
        error(er, lineno);
    }
}

void unmatch(Token *token) {
    current_token = ts_rollback(token_stream);
    // unget_token(token_stream, current_token);
    // current_token = token;
}

void emit(Token *token) {
    emit_token(target, output_stream, token);
}       