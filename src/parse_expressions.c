#include "parser.h"




void emit(Token *token);


/**
 * 3.1.1 Keywords
 */
bool keyword() {
    if (current_token->type == TOKEN_KEYWORD) {
        emit(current_token);
        match(current_token);
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.1.2 Identifiers
 */
bool identifier() {
    if (current_token->type == TOKEN_IDENTIFIER) {
        Symbol *current_symbol = st_lookup_symbol(symbol_table, current_token->value, current_scope);
        if (current_symbol == NULL) {
            char er[256];
            sprintf(er, "Syntax error, identifier '%s' is undefined.\n", current_token->value);
            error(er, lineno);
        }
        emit(st_new_token_from_symbol(current_symbol));
        match(current_token);
        return TRUE;
    }
    return FALSE;
}
/* True if current_token is an identifier */
bool is_identifier() { return current_token->type == TOKEN_IDENTIFIER; }

/**
 * 3.1.3 Constants
 */
bool constant() {
    if (current_token->type == TOKEN_CONSTANT) {
        emit(current_token);
        match(current_token);
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.1.3.3 Enumeration Constant
 * 
 * enumeration-constant ::= identifier
 */
bool enumeration_constant() {
    if (identifier()) {
        return TRUE;
    }
    return FALSE;
 }


/**
 * 3.1.4 String Literals
 */
bool literal() {
    if (current_token->type == TOKEN_LITERAL) {
        emit(current_token);
        match(current_token);
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.1 Primary Expressions
 * 
 * primary-expression ::= identifier
 *                      | constant
 *                      | string-literal
 *                      | ( expression )
 */
bool primary_expression() {
    if (keyword()) return TRUE;
    if (identifier()) return TRUE;
    if (constant()) return TRUE;
    if (literal()) return TRUE;
    if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "(")) {
        match(current_token);
        if (!expression()) {
            unmatch(new_token(TOKEN_OPERATOR, "("));
            return FALSE;
        }
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ")")) {
            match(current_token);
            return TRUE;
        } else {
            char er[256];
            sprintf(er, "syntax error in primary-expression :== ( expression ). Expected ), Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
    }
    return FALSE;
}

/**
 * 3.3.2 Postfix Expression
 * 
 * postfix-expression ::= primary-expression
 *                      | postfix-expression [ expression ]
 *                      | postfix-expression ( argument-expression-list_{opt} )
 *                      | postfix-expression . identifier
 *                      | postfix-expression -> identifier
 *                      | postfix-expression ++
 *                      | postfix-expression --
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *     postfix-expression ::= primary-expression { [ expression ] | ( argument-expression-list_{opt} ) | . identifier | -> identifier | ++ | -- }
 */
bool postfix_expression() {
    if (primary_expression()){
        while(current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_POSTFIX_OPERATORS, current_token->value)) {
            if (str_is_full_word_match(LANGUAGE_RIGHT_UNARY_OPERATORS, current_token->value)) {
                /* ++ -- */
                emit(current_token);
                match(current_token);
            } else if (str_is_full_word_match(LANGUAGE_STRUCT_OR_UNION_MEMBER_OPERATORS, current_token->value)) {
                /* . identifier | -> identifier */
                Token *temp = malloc(sizeof(Token));
                temp->type = current_token->type;
                strcpy(temp->value, current_token->value);
                match(current_token);
                if (identifier()) {
                    emit(temp);
                    FREE_TOKEN(temp);
                } else {
                    char er[256];
                    sprintf(er, "syntax error in postfix-expression ::= postfix-expression %s identifier. Expected identifier after operator, Found: %d:%s\n", temp->value, current_token->type, current_token->value);
                    FREE_TOKEN(temp);
                    error(er, lineno);            
                }
            } else if (0 == strcmp(current_token->value, "(")) {
                /* ( argument-expression-list_opt ) */
                match(current_token);
                if (!argument_expression_list()) {
                    unmatch(new_token(TOKEN_OPERATOR, "("));
                    return FALSE;
                }
                if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ")")) {
                    match(current_token);
                    return TRUE;
                } else {
                    char er[256];
                    sprintf(er, "syntax error in postfix-expression ::= postfix-expression ( argument-expression-list_opt ). Expected ), Found: %d:%s\n", current_token->type, current_token->value);
                    error(er, lineno);
                }
            } else if (0 == strcmp(current_token->value, "[")) {
                /* [ expression ] */
                match(current_token);
                if (!expression()) {
                    unmatch(new_token(TOKEN_OPERATOR, "["));
                    return FALSE;
                }
                if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "]")) {
                    match(current_token);
                    emit(new_token(TOKEN_OPERATOR, "+"));
                    emit(new_token(TOKEN_OPERATOR, "*U"));
                    return TRUE;
                } else {
                    char er[256];
                    sprintf(er, "syntax error in postfix-expression ::= postfix-expression [ expression ]. Expected ], Found: %d:%s\n", current_token->type, current_token->value);
                    error(er, lineno);
                }
            } 
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.2 Argument Expression List
 * 
 * argument-expression-list ::= assignment-expression
 *                           | argument-expression-list , assignment-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *    argument-expression-list ::= assignment-expression { , assignment-expression }
 */
bool argument_expression_list() {
    if (assignment_expression()) {
        while (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ",")) {
            match(current_token);
            if (!assignment_expression()) {
                char er[256];
                sprintf(er, "syntax error in argument-expression-list ::= argument-expression-list , assignment-expression. Expected assignment-expression after comma, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);
            }
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.3 Unary Expression
 * 
 * unary-expression ::= postfix-expression
 *                    | ++ unary-expression
 *                    | -- unary-expression
 *                    | unary-operator cast-expression
 *                    | sizeof unary-expression
 *                    | sizeof ( type-name )
 */
bool unary_expression() {
    /* postfix-expression */
    if (postfix_expression()) return TRUE;

    if (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_LEFT_UNARY_OPERATORS, current_token->value)) {
        /* ++ unary-expression */
        /* -- unary-expression */
        if (0 == strcmp(current_token->value, "++") || 0 == strcmp(current_token->value, "--")) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            unary_expression();
            emit(temp);
            FREE_TOKEN(temp);
            return TRUE;
        }
        if (0 == strcmp(current_token->value, "sizeof")) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);

            /* sizeof ( type-name ) */
            if (0 == strcmp(current_token->value, "(")) {
                match(current_token);
                type_name();
                if (0 == strcmp(current_token->value, ")")) {
                    match(current_token);
                    emit(temp);
                    FREE_TOKEN(temp);
                    return TRUE;
                } else {
                    char er[256];
                    sprintf(er, "syntax error in unary-expression ::= sizeof ( type-name ). Expected ), Found: %d:%s\n", current_token->type, current_token->value);
                    FREE_TOKEN(temp);
                    error(er, lineno);
                }
            } else {
                /* sizeof unary-expression */
                unary_expression();
                emit(temp);
                FREE_TOKEN(temp);
                return TRUE;    
            }
        }
        /* unary-operator cast-expression */
        Token *temp = malloc(sizeof(Token));
        temp->type = current_token->type;
        temp->value = malloc(strlen(current_token->value) + 2);
        strcpy(temp->value, current_token->value);
        int len = strlen(temp->value);
        temp->value[len] = 'U'; // mark as unary operator
        temp->value[len + 1] = EOS;
        match(current_token);
        cast_expression();
        emit(temp);
        FREE_TOKEN(temp);
        return TRUE;
    }

    return FALSE;
}


/**
 * 3.3.4 Cast Expression
 * 
 * cast-expression ::= unary-expression
 *                   | ( type-name ) cast-expression
 */
bool cast_expression() {
    /* unary-expression */
    if (unary_expression()) return TRUE;

    /* ( type-name ) cast-expression */
    if (0 == strcmp(current_token->value, "(")) {
        emit(new_token(TYPECAST, "("));
        match(current_token);
        type_name();
        if (0 == strcmp(current_token->value, ")")) {
            match(current_token);
        } else {
            char er[256];
            sprintf(er, "syntax error in cast-expression ::= ( type-name ) cast-expression. Expected ), Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);
        }
        emit(new_token(TYPECAST, ")"));
        return cast_expression();
    }

    return FALSE;
}


/**
 * 3.3.5 Multiplicative Expression
 * 
 * multiplicative-expression ::= cast-expression
 *                             | multiplicative-expression * cast-expression
 *                             | multiplicative-expression / cast-expression
 *                             | multiplicative-expression % cast-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *      multiplicative-expression ::= cast-expression { (*|/|%) cast-expression }
 */
bool multiplicative_expression() {
    if (cast_expression()) {
        /* multiplicative operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_MULTIPLICATIVE_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!cast_expression()) {
                char er[256];
                sprintf(er, "syntax error in multiplicative-expression ::= multiplicative-expression <op> cast-expression. Expected cast-expression after operator, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.3.6 Additive Expression
 * 
 * additive-expression ::= multiplicative-expression
 *                       | additive-expression + multiplicative-expression
 *                       | additive-expression - multiplicative-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *      additive-expression ::= multiplicative-expression { (+|-) multiplicative-expression }
 */
bool additive_expression() {
    if (multiplicative_expression()) {
        /* additive operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_ADDITIVE_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!multiplicative_expression()) {
                char er[256];
                sprintf(er, "syntax error in additive-expression ::= additive-expression <op> multiplicative-expression. Expected multiplicative-expression after operator, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.3.7 Shift Expression
 * 
 * shift-expression ::= additive-expression
 *                    | shift-expression << additive-expression
 *                    | shift-expression >> additive-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 *
 *      shift-expression ::= additive-expression { (<<|>>) additive-expression }
 */
bool shift_expression() {
    if (additive_expression()) {
        /* shift operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_SHIFT_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!additive_expression()) {
                char er[256];
                sprintf(er, "syntax error in shift-expression ::= shift-expression <op> additive-expression. Expected additive-expression after operator, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.3.8 Relational Expression
 * 
 * relational-expression ::= shift-expression
 *                         | relational-expression < shift-expression
 *                         | relational-expression > shift-expression
 *                         | relational-expression <= shift-expression
 *                         | relational-expression >= shift-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *    relational-expression ::= shift-expression { (<|>|<=|>=) shift-expression }
 */
bool relational_expression() {
    if (shift_expression()) {
        /* relational operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_RELATIONAL_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!shift_expression()) {
                char er[256];
                sprintf(er, "syntax error in relational-expression ::= relational-expression <op> shift-expression. Expected shift-expression after operator, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.9 Equality Expression
 * 
 * equality-expression ::= relational-expression
 *                       | equality-expression == relational-expression
 *                       | equality-expression != relational-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *   equality-expression ::= relational-expression { (==|!=) relational-expression }
 */
bool equality_expression() {
    if (relational_expression()){
        /* equality operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_EQUALITY_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!relational_expression()) {
                char er[256];
                sprintf(er, "syntax error in equality-expression ::= equality-expression <op> relational-expression. Expected relational-expression after operator, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.3.10 AND Expression
 * 
 * and-expression ::= equality-expression
 *                  | and-expression & equality-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 * and-expression ::= equality-expression { & equality-expression }
 */
bool and_expression() {
    if (equality_expression()) {
        /* and operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_AND_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!equality_expression()) {
                char er[256];
                sprintf(er, "syntax error in and-expression ::= and-expression & equality-expression. Expected equality-expression after &, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.11 Exclusive OR Expression
 * 
 * exclusive-or-expression ::= and-expression
 *                           | exclusive-or-expression ^ and-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *  exclusive-or-expression ::= and-expression { ^ and-expression }
 */
bool exclusive_or_expression() {
    if (and_expression()) {
        /* exclusive or operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_EXCLUSIVE_OR_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!and_expression()) {
                char er[256];
                sprintf(er, "syntax error in exclusive-or-expression ::= exclusive-or-expression ^ and-expression. Expected and-expression after ^, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.12 Inclusive OR Expression
 * 
 * inclusive-or-expression ::= exclusive-or-expression
 *                           | inclusive-or-expression | exclusive-or-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 *
 * inclusive-or-expression ::= exclusive-or-expression { | exclusive-or-expression }
 */
bool inclusive_or_expression() {
    if (exclusive_or_expression()) {
        /* inclusive or operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_INCLUSIVE_OR_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!exclusive_or_expression()) {
                char er[256];
                sprintf(er, "syntax error in inclusive-or-expression ::= inclusive-or-expression | exclusive-or-expression. Expected exclusive-or-expression after |, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.13 Logical AND Expression
 * 
 * logical-and-expression ::= inclusive-or-expression
 *                          | logical-and-expression && inclusive-or-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 * logical-and-expression ::= inclusive-or-expression { && inclusive-or-expression }
 */
bool logical_and_expression() {
    if (inclusive_or_expression()) {
        /* logical and operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_LOGICAL_AND_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!inclusive_or_expression()) {
                char er[256];
                sprintf(er, "syntax error in logical-and-expression ::= logical-and-expression && inclusive-or-expression. Expected inclusive-or-expression after &&, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.14 Logical OR Expression
 * 
 * logical-or-expression ::= logical-and-expression
 *                         | logical-or-expression || logical-and-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 *
 * logical-or-expression ::= logical-and-expression { || logical-and-expression }
 */
bool logical_or_expression() {
    if (logical_and_expression()){
        /* logical-or-operator */
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_LOGICAL_OR_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!logical_and_expression()) {
                char er[256];
                sprintf(er, "syntax error in logical-or-expression ::= logical-or-expression || logical-and-expression. Expected logical-and-expression after ||, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}



/**
 * 3.3.15 Conditional Expression
 * 
 * conditional-expression ::= logical-or-expression
 *                          | logical-or-expression ? expression : conditional-expression
 */
bool conditional_expression() {
    /* logical-or-expression */
    if (logical_or_expression()){
        /* logical-or-expression ? expression : conditional-expression */
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "?")) {
            emit(current_token);
            match(current_token);
            if (!expression()) {
                char er[256];
                sprintf(er, "syntax error in conditional-expression ::= logical-or-expression ? expression : conditional-expression. Expected expression after ?, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
            if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ":")) {
                emit(current_token);
                match(current_token);
                if (!conditional_expression()) {
                    char er[256];
                    sprintf(er, "syntax error in conditional-expression ::= logical-or-expression ? expression : conditional-expression. Expected conditional-expression after :, Found: %d:%s\n", current_token->type, current_token->value);
                    error(er, lineno);            
                }
            } else {
                char er[256];
                sprintf(er, "syntax error in conditional-expression ::= logical-or-expression ? expression : conditional-expression. Expected :, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
            emit(new_token(TOKEN_OPERATOR, "?"));
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.3.16 Assignment Expression
 * 
 * assignment-expression ::= conditional-expression
 *                       | unary-expression assignment-operator assignment-expression
 */
bool assignment_expression() {
    /* unary-expression assignment-operator assignment-expression */
    TokenStreamItem *marker = ts_get_marker(token_stream);
    TokenStreamItem *out_marker = emitter_get_marker(output_stream);
    if (unary_expression()) {
        if (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_ASSIGNMENT_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if(!assignment_expression()) {
                char er[256];
                sprintf(er, "syntax error in assignment-expression ::= unary-expression assignment-operator assignment-expression. Expected assignment-expression after assignment-operator, Found: %d:%s\n", current_token->type, current_token->value);
                FREE_TOKEN(temp);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
            return TRUE;
        } else {
            current_token = ts_rollback_to_marker(token_stream, marker);
            unemit_tokens_to_marker(output_stream, out_marker);
            if (debug_mode) printf("Rolled back to token: %d:%s\n", current_token->type, current_token->value);
        }
    }
    /* conditional-expression */
    if (conditional_expression()) return TRUE;    
    return FALSE;
}


/**
 * 3.3.17 Expression
 * 
 * expression ::= assignment-expression
 *              | expression , assignment-expression
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 * expression ::= assignment-expression { , assignment-expression }
 */
bool expression() {
    if (assignment_expression()) {
        while (current_token->type == TOKEN_OPERATOR && str_is_full_word_match(LANGUAGE_COMMA_OPERATORS, current_token->value)) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!assignment_expression()) {
                char er[256];
                sprintf(er, "syntax error in expression ::= expression , assignment-expression. Expected assignment-expression after ',', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
            emit(temp);
            FREE_TOKEN(temp);
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.4.1 Constant Expressions
 * 
 * constant-expression ::= conditional-expression
 */
bool constant_expression() {
    if (conditional_expression()) {
        return TRUE;
    }
    return FALSE;
}










