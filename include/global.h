#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "lexan.h"
#include "scope.h"

#define BSIZE 128
#define NONE -1
#define EOS '\0'

#define UNKNOWN_TOKEN 2
#define TOKEN_KEYWORD 256
#define TOKEN_IDENTIFIER 257
#define TOKEN_CONSTANT 258
#define TOKEN_LITERAL 259
#define TOKEN_OPERATOR 260
#define TOKEN_PUNCTUATOR 261
#define TOKEN_SYMBOL 262
#define TOKEN_TYPE_NAME 263
#define DONE 1023
#define TYPECAST 2048

#define SUBTYPE_NONE 0
#define SUBTYPE_CONSTANT_OCTAL 513
#define SUBTYPE_CONSTANT_HEX 514
#define SUBTYPE_CONSTANT_FLOAT 515
#define SUBTYPE_CONSTANT_FLOAT_EXP 516
#define SUBTYPE_CONSTANT_CHAR 518

#define STRMAX 999
#define SYMMAX 100

typedef int bool;
#define FALSE 0
#define TRUE 1




#define FREE_TOKEN(t) { \
    if (t->value) { \
        free(t->value); \
        t->value = NULL; \
    } \
}

struct entry {
    char *lexptr;
    int token;
};

bool debug_mode;

struct entry symtable[SYMMAX];

// /* emitter.c */
void emit_token(FILE *debug, TokenStream *output_stream, Token *token);
void fvisualize_tokenstream(FILE *fp, TokenStream *ts);
void unemit_token(TokenStream *output_stream);
void unemit_tokens_to_marker(TokenStream *output_stream, TokenStreamItem *marker);
TokenStreamItem *emitter_get_marker(TokenStream *ts);

/* error.c */
void error(char *m, int lineno);

/* init.c */
void init();




// /* symbol.c */
// int lookup(char *s);
// int insert (char *s, int tok);

#endif /* __GLOBAL_H__ */