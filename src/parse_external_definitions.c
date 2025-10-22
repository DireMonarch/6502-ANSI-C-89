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
    Symbol *current_symbol = NULL;
    SpecifierFlags *flags = new_SpecifierFlags();
    /* declaration-specifiers_{opt} */
    declaration_specifiers(flags); // optional
    if ((current_symbol = declarator(flags))) {
        declaration_list(); // optional
        if (compound_statement()) {
            free(flags);  // Done with flags here
            return TRUE;
        }
    }
    st_remove_symbol(symbol_table, current_symbol);
    current_token = ts_rollback_to_marker(token_stream, marker);
    unemit_tokens_to_marker(output_stream, out_marker);
    free(flags);
    return FALSE;
}