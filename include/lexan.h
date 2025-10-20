#ifndef __LEXAN_H__
#define __LEXAN_H__

#include <stdio.h>

typedef struct {
    int type;
    char *value;
} Token;

typedef int bool;

typedef struct TokenStreamItem TokenStreamItem;
struct TokenStreamItem{
    TokenStreamItem *next;
    TokenStreamItem *prev;
    Token *token;
} ;


typedef struct {
    TokenStreamItem *head;
    TokenStreamItem *tail;
    TokenStreamItem *current;
    int size;
} TokenStream;




#define FREE_TOKEN_STREAM(ts) { \
    clear_token_stream(ts); \
    free(ts); \
    ts = NULL; \
}

#define FREE_TOKEN_STREAM_ITEM(tsi) { \
    if (tsi) { \
        FREE_TOKEN(tsi->token); \
        free(tsi); \
        tsi = NULL; \
    } \
}

TokenStream *lexan(FILE *src);

TokenStream *create_token_stream();

void clear_token_stream(TokenStream *ts);


Token *ts_get_next_token(TokenStream *ts);
Token *ts_peek_next_token(TokenStream *ts);
void ts_enqueue_token(TokenStream *ts, Token *token);

TokenStreamItem *ts_get_marker(TokenStream *ts);
Token * ts_rollback(TokenStream *ts);
Token * ts_rollback_to_marker(TokenStream *ts, TokenStreamItem *marker);

Token * new_token(int type, char *value);
bool str_is_full_word_match(char *set, char *s);
#endif  /* __LEXAN_H__ */