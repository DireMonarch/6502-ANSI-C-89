#include "global.h"
#include "parser.h"

void _fdebug_emit(FILE *fp, Token *token);



void emit_token(FILE *debug, TokenStream *output_stream, Token *token) {
    if (output_stream != NULL) {
        ts_enqueue_token(output_stream, new_token(token->type, token->value));
    }
    if (debug_mode) _fdebug_emit(debug, token);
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
        _fdebug_emit(fp, item->token);
        item = item->next;
    }
}


void _fdebug_emit(FILE *fp, Token *token) {
    switch (token->type)
    {
    case TOKEN_KEYWORD:
        fprintf(fp, "  KEYWORD   : %s\n", token->value);
        break;
    case TOKEN_IDENTIFIER:
        fprintf(fp, "  IDENTIFIER: %s\n", token->value);
        break;
    case TOKEN_CONSTANT:
        fprintf(fp, "  CONSTANT  : %s\n", token->value);
        break;
    case TOKEN_LITERAL:
        fprintf(fp, "  LITERAL   : %s\n", token->value);
        break;
    case TOKEN_OPERATOR:
        fprintf(fp, "  OPERATOR  : %s\n", token->value);
        break;
    case TOKEN_PUNCTUATOR:
        fprintf(fp, "  PUNCTUATOR: %s\n", token->value);
        break;
    case TOKEN_SYMBOL:
        ;
        Token *type_name_token;
        type_name_token= generate_type_name_token(st_get_exact_symbol_by_token(symbol_table, token)->flags);
        if(type_name_token){
            fprintf(fp, "  SYMBOL    : %s  (%s)\n", token->value, type_name_token->value);
            FREE_TOKEN(type_name_token);
        } else {
            fprintf(fp, "  SYMBOL    : %s  ()\n", token->value);
        }
        break;
    case TYPECAST:
        fprintf(fp, "  TYPECAST : %s\n", token->value);
        break;
    case TOKEN_TYPE_NAME:
        fprintf(fp, "  TYPE_NAME : %s\n", token->value);
        break;
    case DONE:
        fprintf(fp, "  DONE\n");
        break;

    default:
        fprintf(fp, "  token_type %d, token: %s\n", token->type, token->value);
        break;
    }
}