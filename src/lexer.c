#include "lexan.h"
#include "language.h"
#include "global.h"

FILE *source;
int lineno;


bool str_is_full_word_match(char *set, char *s) {
    char *ptr = strstr(set, s);
    if (ptr == NULL) {
        return FALSE;
    }
    /* make sure it's a whole word match */
    if (ptr[-1] != ' ' || ptr[strlen(s)] != ' ') {
        return FALSE;
    }
    return TRUE;
}

bool c_iswhitespace(int c) {
    return strchr(LANGUAGE_WHITESPACE, c) != NULL;
}

bool c_isdigit(int c) {
    return strchr(LANGUAGE_DIGIT, c) != NULL;
}

bool c_ishexdigit(int c) {
    return strchr(LANGUAGE_HEX_DIGITS, c) != NULL;
}

bool c_isoctaldigit(int c) {
    return strchr(LANGUAGE_OCTAL_DIGITS, c) != NULL;
}

bool c_isfloatsuffix(int c) {
    return strchr(LANGUAGE_FLOAT_SUFFIXES, c) != NULL;
}

bool c_isintsuffix_u(int c) {
    return strchr(LANGUAGE_INT_SUFFIXES_U, c) != NULL;
}

bool c_isintsuffix_l(int c) {
    return strchr(LANGUAGE_INT_SUFFIXES_L, c) != NULL;
}

bool c_isnondigit(int c) {
    return strchr(LANGUAGE_NONDIGIT, c) != NULL;
}

bool c_iskeyword(char *s) {
    return str_is_full_word_match(LANGUAGE_KEYWORDS, s);
}

bool c_ispunctuator(char *s) {
    return str_is_full_word_match(LANGUAGE_PUNCTUATORS, s);
}

bool c_isoperator(char *s) {
    return str_is_full_word_match(LANGUAGE_OPERATORS, s);
}

bool c_isidentifier(char *s) {
    if (c_isnondigit(s[0])) {
        for (int i = 1; s[i] != EOS; ++i) {
            if (!c_isnondigit(s[i]) && !c_isdigit(s[i])) {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}



int _lexan_recurse(char *token, int *token_sz, int token_type, int token_sub_type) {
    int t;

    t = getc(source);
    if (t == EOF) {
        if (0 == *token_sz) {
            return DONE;
        } else {
            ungetc(t, source);  /* ungetc so that the next call to lexan will get the EOF and return DONE */
            token[*token_sz] = EOS;  /* terminate the token string */
            return token_type;
        }   
    }
    if (c_iswhitespace(t) && TOKEN_LITERAL != token_type) {
        /* skip whitespace */
        while (c_iswhitespace(t)) {
            if ('\n' == t) {
                ++lineno;
            }
            t = getc(source);
        }
        if (t != EOF) {
            ungetc(t, source);
        }
        /**
         * if there are characters in the token, return the token
         * else continue to read the next token
         */
        if (0 == *token_sz) {
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        }
        token[*token_sz] = EOS;  /* terminate the token string */
        return token_type;

    } 
    
    switch (token_type)
    {
    case UNKNOWN_TOKEN:
        
        if (c_isdigit(t) && 0 == *token_sz) {
            /* must be a constant */
            token[(*token_sz)++] = t;
            token_type = TOKEN_CONSTANT;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        }
        if (c_isdigit(t) && 1 == *token_sz && token[0] == '.') {
            /* must be a float constant, add leading zero */
            token[0] = '0';
            token[1] = '.';
            token[2] = t;
            *token_sz = 3;
            token_type = TOKEN_CONSTANT;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_FLOAT);
        }
        if (c_isnondigit(t) && 0 == *token_sz) {
            /* could be a keyword or an identifier */
            token_type = TOKEN_IDENTIFIER; /* assume it's an identifier for now */
            token[(*token_sz)++] = t;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        }
        if ('"' == t && 0 == *token_sz) {
            /* must be a literal */
            // token[(*token_sz)++] = t;  commented out here because the quotes are not part of the literal
            token_type = TOKEN_LITERAL;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        }
        if ('\'' == t && 0 == *token_sz) {
            /* must be a character constant */
            token[(*token_sz)++] = t;
            token_type = TOKEN_CONSTANT;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_CHAR);
        }

        if ('.' == t) {
            if (0 == *token_sz) {
                /* could be an operator or a punctuator or a float constant */
                token[(*token_sz)++] = t;
                return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
            }
            if (1 == *token_sz && token[0] == '.') {
                /**
                 * could be a punctuator ...
                 * check if the next character is also a '.'
                 */
                char u = getc(source);
                if (u == '.') {
                    token[1] = '.';
                    token[2] = '.';
                    token[3] = EOS;
                    *token_sz = 3;
                    return TOKEN_PUNCTUATOR;
                }
                /* if we get here then u was not a '.' so this is not a punctuator, it's an operator */
                /* we need to put two '.' characters back, and return OPERATOR */
                ungetc('.', source);
                ungetc('.', source);
                token[1] = EOS;
                return TOKEN_OPERATOR;
            }
        } /* if ('.' == t)*/

        if (1 == *token_sz && token[0] == '.' ) {
            /* we have a single '.' in the token, and if we are here, the next character is not a '.', so this is an operator */
            ungetc(t, source);
            token[1] = EOS;
            return TOKEN_OPERATOR;
        }
        
        /* check if it's an operator or a punctuator */
        if (0 == *token_sz) {
            token[(*token_sz)++] = t;
            token[*token_sz] = EOS;
            if (c_isoperator(token)) {
                token_type = TOKEN_OPERATOR;
                return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
            }
            if (c_ispunctuator(token)) {
                token_type = TOKEN_PUNCTUATOR;
                return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
            }
            /* if we get here, we don't know what we're dealing with */
            char err[256];
            sprintf(err, "unknown token: %s on line %d\n", token, lineno);
            error(err, lineno);
        }

        break;
    case TOKEN_IDENTIFIER:
        if (1 == *token_sz && token[0] == 'L' && t == '\'') {
            /* wide character Constant */
            token[(*token_sz)++] = t;
            token_type = TOKEN_CONSTANT;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_CHAR);
        }

        if (c_isnondigit(t) || c_isdigit(t)) {
            token[(*token_sz)++] = t;
            token_type = _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
            if (c_iskeyword(token)) return TOKEN_KEYWORD;
            if (token_type == TOKEN_IDENTIFIER) return TOKEN_IDENTIFIER;
            char err[256];
            sprintf(err, "unexpected token type %d while processing an identifier or keyword: %s on line %d\n", token_type, token, lineno);
            error(err, lineno);            
        }
        /* if we get here, the identifier is done */
        ungetc(t, source);
        token[*token_sz] = EOS;  /* terminate the token string */
        if (c_iskeyword(token)) {
            return TOKEN_KEYWORD;
        }
        return TOKEN_IDENTIFIER;
        break;
        
    case TOKEN_CONSTANT:
        if ((SUBTYPE_NONE == token_sub_type || SUBTYPE_CONSTANT_HEX == token_sub_type || SUBTYPE_CONSTANT_OCTAL == token_sub_type )
                && (c_isintsuffix_u(t) || c_isintsuffix_l(t))) {
            /* int suffix */
            token[(*token_sz)++] = t;
            t = getc(source);
            if (c_isintsuffix_u(t) && !c_isintsuffix_u(token[*token_sz - 1])) {
                token[(*token_sz)++] = t;
            } else if (c_isintsuffix_l(t) && !c_isintsuffix_l(token[*token_sz - 1])) {
                token[(*token_sz)++] = t;
            } else {
                ungetc(t, source);
            }
            /* if we get here, the int constant is done */
            token[*token_sz] = EOS;  /* terminate the token string */
            return TOKEN_CONSTANT;
        }
        if (SUBTYPE_CONSTANT_HEX == token_sub_type) {
            if (c_ishexdigit(t)) {
                token[(*token_sz)++] = t;
                return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_HEX);
            }
            /* if we get here, the hex constant is done */
            ungetc(t, source);
            token[*token_sz] = EOS;  /* terminate the token string */
            return TOKEN_CONSTANT;
        }

        if (SUBTYPE_CONSTANT_OCTAL == token_sub_type) {
            if (c_isoctaldigit(t)) {
                token[(*token_sz)++] = t;
                return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_OCTAL);
            }
            /* if we get here, the octal constant is done */
            ungetc(t, source);
            token[*token_sz] = EOS;  /* terminate the token string */
            return TOKEN_CONSTANT;
        }

        if (1 == *token_sz && token[0] == '0') {
            /* could be hex or octal */
            if (t == 'x' || t == 'X') {
                token[(*token_sz)++] = 'x';
                return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_HEX);
            }
            if (c_isoctaldigit(t)) {
                token[(*token_sz)++] = t;
                return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_OCTAL);
            }
            /* if we get here, the constant is done */
            ungetc(t, source);
            token[*token_sz] = EOS;  /* terminate the token string */
            return TOKEN_CONSTANT;
        }

        if ('.' == t && SUBTYPE_NONE == token_sub_type) {
            /* float */
            token[(*token_sz)++] = t;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_FLOAT);
        }

        if (('e' == t || 'E' == t) && (SUBTYPE_NONE == token_sub_type || SUBTYPE_CONSTANT_FLOAT == token_sub_type)) {
            /* float */
            token[(*token_sz)++] = 'e';
            t = getc(source);
            if (t == '+' || t == '-') {
                token[(*token_sz)++] = t;
                t = getc(source);
                if (c_isdigit(t)) {
                    token[(*token_sz)++] = t;
                } else {
                    char err[256];
                    sprintf(err, "malformed float constant on line %d\n", lineno);
                    error(err, lineno);
                }
            } else {
                ungetc(t, source);
            }
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_FLOAT_EXP);
        }

        if (c_isfloatsuffix(t) && (SUBTYPE_CONSTANT_FLOAT == token_sub_type || SUBTYPE_CONSTANT_FLOAT_EXP == token_sub_type)) {
            /* float suffix */
            token[(*token_sz)++] = t;
            token[*token_sz] = EOS;  /* terminate the token string */
            return TOKEN_CONSTANT;
        }

        if (SUBTYPE_CONSTANT_CHAR == token_sub_type) {
            token[(*token_sz)++] = t;
            if ('\'' == t && token[*token_sz - 2] != '\\') {
                /* end of character constant */
                token[*token_sz] = EOS;  /* terminate the token string */
                return TOKEN_CONSTANT;
            }
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_CONSTANT_CHAR);
        }

        if (c_isdigit(t)) {
            token[(*token_sz)++] = t;
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        }




        /* if we get here, the constant is done */
        ungetc(t, source);
        token[*token_sz] = EOS;  /* terminate the token string */
        return TOKEN_CONSTANT;
        break;

    case TOKEN_OPERATOR:
        token[(*token_sz)++] = t;
        token[*token_sz] = EOS;  /* terminate the token string */
        if (c_isoperator(token)) {
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        }
        /* if we get here, the operator is done */
        ungetc(t, source);
        token[--(*token_sz)] = EOS;  /* terminate the token string */
        return TOKEN_OPERATOR;
        break;

    case TOKEN_PUNCTUATOR:
        token[(*token_sz)++] = t;
        token[*token_sz] = EOS;  /* terminate the token string */
        if (c_ispunctuator(token)) {
            return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        }
        /* if we get here, the punctuator is done */
        ungetc(t, source);
        token[--(*token_sz)] = EOS;  /* terminate the token string */
        return TOKEN_PUNCTUATOR;
        break;

    case TOKEN_LITERAL:
        if ('"' == t && token[*token_sz - 1] != '\\') {
            /* end of literal */
            // token[(*token_sz)++] = t;  commented out here because the quotes are not part of the literal
            token[*token_sz] = EOS;  /* terminate the token string */
            return TOKEN_LITERAL;
        }
        token[(*token_sz)++] = t;
        return _lexan_recurse(token, token_sz, token_type, SUBTYPE_NONE);
        break;

    default:
        break;
    }
    /* should never get here */
    char err[256];
    sprintf(err, "compiler error: lexer in unknown state on line %d. token: %s\n", lineno, token);
    error(err, lineno);
    return DONE; /* to satisfy the compiler */
}

int _lexan( char* token) {
    int token_sz = 0;
    return _lexan_recurse(token, &token_sz, UNKNOWN_TOKEN, SUBTYPE_NONE);
}


TokenStream *lexan(FILE *src) {
    source = src;
    lineno = 0;

    TokenStream *ts = create_token_stream();

    char token[STRMAX];
    int token_type = _lexan(token);
    while (token_type != DONE) {
        Token *t = new_token(token_type, token);
        ts_enqueue_token(ts, t);
        token_type = _lexan(token);
    }
    Token *t = new_token(DONE, "");
    ts_enqueue_token(ts, t);

    return ts;
}



TokenStream *create_token_stream() {
    TokenStream *ts = (TokenStream *) malloc(sizeof(TokenStream));
    if (ts == NULL) {
        error("Out of memory trying to allocate TokenStream\n", lineno);
    }
    ts->head = NULL;
    ts->tail = NULL;
    ts->current = NULL;
    ts->size = 0;
    return ts;
}

void clear_token_stream(TokenStream *ts) {
    TokenStreamItem *item = ts->head;
    while (item != NULL) {
        TokenStreamItem *next = item->next;
        FREE_TOKEN_STREAM_ITEM(item);  /* free the token stream item and its token */
        item = next;
    }
    ts->head = NULL;
    ts->tail = NULL;
    ts->current = NULL;
    ts->size = 0;
}

// Token *ts_get_next_token(TokenStream *ts) {
//     if (ts->head == NULL) {
//         return new_token(DONE, "");
//     }
//     TokenStreamItem *item = ts->head;
//     Token *token = item->token;
//     ts->head = item->next;
//     if (ts->head == NULL) {
//         ts->tail = NULL;
//     }
//     ts->size--;
//     free(item);  /* free the token stream item, but not the token itself */
//     return token;
// }


Token *ts_get_next_token(TokenStream *ts) {
    if (ts->current == NULL) {
        ts->current = ts->head;
    }
    if (ts->current == NULL) {
        return new_token(DONE, "");
    }
    Token *token = ts->current->token;
    ts->current = ts->current->next;
    return token;
}
 


Token *ts_peek_next_token(TokenStream *ts) {
    if (ts->current == NULL) {
        ts->current = ts->head;
    }
    if (ts->current == NULL) {
        return new_token(DONE, "");
    }
    return ts->current->token;
}

// void unget_token(TokenStream *ts, Token *token) {
//     TokenStreamItem *item = (TokenStreamItem *) malloc(sizeof(TokenStreamItem));
//     if (item == NULL) {
//         error("Out of memory trying to allocate TokenStreamItem\n", lineno);
//     }
//     item->token = token;
//     item->next = ts->head;
//     ts->head = item;
//     if (ts->tail == NULL) {
//         ts->tail = item;
//     }
//     ts->size++;
// }

void ts_enqueue_token(TokenStream *ts, Token *token) {
    TokenStreamItem *item = (TokenStreamItem *) malloc(sizeof(TokenStreamItem));
    if (item == NULL) {
        error("Out of memory trying to allocate TokenStreamItem\n", lineno);
    }
    item->token = token;
    item->next = NULL;
    item->prev = ts->tail;
    if (ts->tail == NULL) {
        ts->head = item;
        ts->tail = item;
    } else {
        ts->tail->next = item;
        ts->tail = item;
    }
    ts->size++;
}

TokenStreamItem *ts_get_marker(TokenStream *ts) {
    if (ts->current == NULL) {
        ts->current = ts->head;
    }
    return ts->current;
}

Token * ts_rollback(TokenStream *ts) {
    if (ts->current != NULL) {
        ts->current = ts->current->prev;
    }
    if (ts->current == NULL || ts->current->prev == NULL) {
        return new_token(DONE, "");
    }
    return ts->current->prev->token;
}

Token * ts_rollback_to_marker(TokenStream *ts, TokenStreamItem *marker) {
    ts->current = marker;
    if (ts->current == NULL || ts->current->prev == NULL) {
        return new_token(DONE, "");
    }
    return ts->current->prev->token;
}


Token * new_token(int type, char *value) {
    Token *t = malloc(sizeof(Token));
    t->type = type;
    t->value = malloc(strlen(value) + 1);
    strcpy(t->value, value);
    return t;
}

