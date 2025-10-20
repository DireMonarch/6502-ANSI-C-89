#include "global.h"

void _fdebug_emit(FILE *fp, int token_type, char *token_string);



void emit_token(FILE *debug, TokenStream *output_stream, Token *token) {
    if (output_stream != NULL) {
        ts_enqueue_token(output_stream, new_token(token->type, token->value));
    }
    _fdebug_emit(debug, token->type, token->value);
}


void unemit_token(TokenStream *output_stream) {
    if (output_stream != NULL) {
        TokenStreamItem *item = output_stream->tail;
        if (item != NULL) {
            if (item->prev != NULL) {
                item->prev->next = NULL;
            } else {
                output_stream->head = NULL;
            }
            output_stream->tail = item->prev;
            FREE_TOKEN_STREAM_ITEM(item);
            output_stream->size--;
        }   
    }
}

void unemit_tokens_to_marker(TokenStream *output_stream, TokenStreamItem *marker) {
    // fvisualize_tokenstream(stdout, output_stream);
    // printf("Unemitting tokens to marker ");
    // _fdebug_emit(stdout, marker->token->type, marker->token->value);
    if (output_stream != NULL) {
        while (output_stream->tail != marker) {
            TokenStreamItem *item = output_stream->tail;
            if (item != NULL) {
                if (item->prev != NULL) {
                    item->prev->next = NULL;
                } else {
                    output_stream->head = NULL;
                }
                output_stream->tail = item->prev;
                FREE_TOKEN_STREAM_ITEM(item);
                output_stream->size--;
            } else {
                break;
            }
        }
    }
    // fvisualize_tokenstream(stdout, output_stream);
}

TokenStreamItem *emitter_get_marker(TokenStream *ts) {
    return ts->tail;
}

void fvisualize_tokenstream(FILE *fp, TokenStream *ts) {
    fprintf(fp, "\n\nTokenStream (size=%d):\n", ts->size);
    TokenStreamItem *item = ts->head;
    while (item != NULL) {
        _fdebug_emit(fp, item->token->type, item->token->value);
        item = item->next;
    }
}


void _fdebug_emit(FILE *fp, int token_type, char *token_string) {
    switch (token_type)
    {
    case KEYWORD:
        fprintf(fp, "  KEYWORD   : %s\n", token_string);
        break;
    case IDENTIFIER:
        fprintf(fp, "  IDENTIFIER: %s\n", token_string);
        break;
    case CONSTANT:
        fprintf(fp, "  CONSTANT  : %s\n", token_string);
        break;
    case LITERAL:
        fprintf(fp, "  LITERAL   : %s\n", token_string);
        break;
    case OPERATOR:
        fprintf(fp, "  OPERATOR  : %s\n", token_string);
        break;
    case PUNCTUATOR:
        fprintf(fp, "  PUNCTUATOR: %s\n", token_string);
        break;
    case TYPECAST:
        fprintf(fp, "  TYPECAST : %s\n", token_string);
        break;
    case DONE:
        fprintf(fp, "  DONE\n");
        break;

    default:
        fprintf(fp, "  token_type %d, token: %s\n", token_type, token_string);
        break;
    }
}