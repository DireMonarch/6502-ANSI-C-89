#include "parser.h"

/**
 * 3.6 Statement
 * 
 * statement ::= labeled-statement
 *            | compound-statement
 *            | expression-statement
 *            | selection-statement
 *            | iteration-statement
 *            | jump-statement
 */
bool statement() {
    /* labeled-statement */
    if (labeled_statement()) {
        return TRUE;
    }
    /* compound-statement */
    if (compound_statement()) {
        return TRUE;
    }
    /* expression-statement */
    if (expression_statement()) {
        return TRUE;
    }
    /* selection-statement */
    if (selection_statement()) {
        return TRUE;
    }
    /* iteration-statement */
    if (iteration_statement()) {
        return TRUE;
    }
    /* jump-statement */
    if (jump_statement()) {
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.6.1 Labeled Statement
 * 
 * labeled-statement ::= identifier : statement
 *                   | case constant-expression : statement
 *                   | default : statement
 */
bool labeled_statement() {
    // TODO: implement
    return FALSE;
}

/**
 * 3.6.2 Compound Statement
 * 
 * compound-statement ::= { declaration-list_{opt} statement-list_{opt} }
 */
bool compound_statement() {
    if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, "{")) {
        current_scope = create_child_scope(current_scope);
        emit(current_token);
        match(current_token);
        /* declaration-list_{opt} */
        declaration_list(); // optional
        /* statement-list_{opt} */
        statement_list(); // optional
        if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, "}")) {
            emit(current_token);
            match(current_token);
            Scope *temp_scope = current_scope;
            current_scope = current_scope->parent;
            free(temp_scope);
            return TRUE;
        } else {
            char er[256];
            sprintf(er, "syntax error in compound-statement ::= { declaration-list_{opt} statement-list_{opt} }. Expected }, Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);  
        }
    }
    return FALSE;
}

/**
 * 3.6.2 Declaration List
 * 
 * declaration-list ::= declaration
 *                   | declaration-list declaration
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *  declaration-list ::= declaration { declaration }
 */
bool declaration_list() {
    if (declaration()) {
        while (declaration());
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.6.2 Statement List
 * 
 * statement-list ::= statement
 *                 | statement-list statement
 */
bool statement_list() {
    if (statement()) {
        while (statement());
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.6.3 Expression Statement
 * 
 * expression-statement ::= expression_{opt} ;
 */
bool expression_statement() {
    expression(); // optional
    if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ";")) {
        emit(current_token);
        match(current_token);
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.6.4 Selection Statement
 * 
 * selection-statement ::= if ( expression ) statement
 */
bool selection_statement() {
    // TODO: implement
    return FALSE;
}

// TODO: implement

/**
 * 3.6.5 Iteration Statement
 * 
 * iteration-statement ::= while ( expression ) statement
 *                       | do statement while ( expression ) ;
 *                       | for ( expression_{opt} ; expression_{opt} ; expression_{opt} ) statement
 */
bool iteration_statement() {
    // TODO: implement
    return FALSE;
}

/**
 * 3.6.6 Jump Statement
 * 
 * jump-statement ::= goto identifier ;
 *                 | continue ;
 *                 | break ;
 *                 | return expression_{opt} ;
 */
bool jump_statement() {
    // TODO: implement
    return FALSE;
}