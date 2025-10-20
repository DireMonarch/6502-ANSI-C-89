#include "parser.h"

/**
 * 3.7 Translation Unit
 * 
 * translation-unit ::= external-declaration
 *                    | translation-unit external-declaration
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *   translation-unit ::= external-declaration { external-declaration }
 */
bool translation_unit() {
    if (external_declaration()) {
        while(external_declaration());
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.7 External Declaration
 * 
 * external-declaration ::= function-definition
 *                        | declaration
 */
bool external_declaration() {
    if (function_definition()) {
        return TRUE;
    }
    if (declaration()) {
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.7.1 Function Definition
 * 
 * function-definition ::= declaration-specifiers_{opt} declarator declaration-list_{opt} compound-statement
 */
bool function_definition() {
    TokenStreamItem *marker = ts_get_marker(token_stream);
    TokenStreamItem *out_marker = emitter_get_marker(output_stream);
    /* declaration-specifiers_{opt} */
    declaration_specifiers(); // optional
    if (declarator()) {
        declaration_list(); // optional
        if (compound_statement()) {
            return TRUE;
        }
    }
    current_token = ts_rollback_to_marker(token_stream, marker);
    unemit_tokens_to_marker(output_stream, out_marker);
    return FALSE;
}