#include "parser.h"

int lineno = 1;
int tokenval = NONE;


/* Globals */
FILE *target;


Token *current_token;
TokenStream *token_stream;
TokenStream *output_stream;

Token semi = {OPERATOR, ";"};


/**
 * https://norasandler.com/2017/12/15/Write-a-Compiler-3.html
 */


void parse(TokenStream *ts_in, TokenStream *ts_out, FILE *fp) {
    token_stream = ts_in;
    output_stream = ts_out;
    target = fp;
    current_token = ts_get_next_token(token_stream);
    while (current_token->type != DONE) {
        // expr(); match(semi);
        translation_unit();
    }
}




// bool operand() {
//     if (current_token->type == IDENTIFIER) {
//         emit(current_token);
//         match(current_token);
//         return TRUE;
//     } else if (current_token->type == CONSTANT) {
//         emit(current_token);
//         match(current_token);
//         return TRUE;
//     } 
//     return FALSE;
// }

// bool binary_operator(bool consume) {
//     if (current_token->type == OPERATOR && str_is_full_word_match(LANGUAGE_BINARY_OPERATORS, current_token->value)) {
//         if (consume) {
//             emit(current_token);
//             match(current_token);
//         }
//         return TRUE;
//     }
//     return FALSE;
// }

// bool right_unary_operator(bool consume) {
//     if (current_token->type == OPERATOR && str_is_full_word_match(LANGUAGE_RIGHT_UNARY_OPERATORS, current_token->value)) {
//         if (consume) {
//             emit(current_token);
//             match(current_token);
//         }       
//         return TRUE;
//     }
//     return FALSE;
// }

// bool left_unary_operator(bool consume) {
//     if (current_token->type == OPERATOR && str_is_full_word_match(LANGUAGE_LEFT_UNARY_OPERATORS, current_token->value)) {
//         if (consume) {
//             emit(current_token);
//             match(current_token);
//         }
//         return TRUE;
//     }
//     return FALSE;
// }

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