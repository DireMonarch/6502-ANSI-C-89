#include "parser.h"

/** 
 * 3.5 Declaration
 * 
 * declaration ::= declaration-specifiers init-declarator-list_{opt} ;
 */
bool declaration() {
    SpecifierFlags *flags = new_SpecifierFlags();
    /* declaration-specifiers */
    if (declaration_specifiers(flags)) {
        /* init-declarator-list_{opt} */
        init_declarator_list(flags); // optional
        free(flags);  // Done with flags here
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ";")) {
            emit(current_token);
            match(current_token);
            return TRUE;
        } else {
            char er[256];
            sprintf(er, "syntax error in declaration ::= declaration-specifiers init-declarator-list_{opt} ;. Expected ; at end of declaration, Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
    }
    free(flags);
    return FALSE;
}

/**
 * 3.5 Declaration Specifiers
 * 
 * declaration-specifiers ::= storage-class-specifier declaration-specifiers_{opt}
 *                        | type-specifier declaration-specifiers_{opt}
 *                        | type-qualifier declaration-specifiers_{opt}
 */
bool declaration_specifiers(SpecifierFlags *flags) {
    /* storage-class-specifier */
    if (storage_class_specifier(flags)) {
        declaration_specifiers(flags);
        return TRUE;
    }
    if (type_specifier(flags)) {
        declaration_specifiers(flags);
        return TRUE;
    }
    if (type_qualifier(flags)) {
        declaration_specifiers(flags);
        return TRUE;
    }
    return FALSE;   
}

/**
 * 3.5 Init Declarator List
 * 
 * init-declarator-list ::= init-declarator
 *                       | init-declarator , init-declarator-list 
 */
bool init_declarator_list(SpecifierFlags *flags) {
    if (init_declarator(flags)) {
        while (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (!init_declarator(flags)) {
                char er[256];
                sprintf(er, "syntax error in init-declarator-list ::= init-declarator , init-declarator-list. Expected init-declarator after ',', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5 Init Declarator
 * 
 * init-declarator ::= declarator
 *                 | declarator = initializer
 */
bool init_declarator(SpecifierFlags *flags) {
    /* declarator */
    if (declarator(flags)) {
        /* declarator = initializer */
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "=")) {
            Token *temp = malloc(sizeof(Token));
            temp->type = current_token->type;
            temp->value = malloc(strlen(current_token->value) + 1);
            strcpy(temp->value, current_token->value);
            match(current_token);
            if (!initializer()) {
                char er[256];
                sprintf(er, "syntax error in init-declarator ::= declarator = initializer. Expected initializer after '=', Found: %d:%s\n", current_token->type, current_token->value);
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
 * 3.5.1 Storage-Class Specifier
 * storage-class-specifier ::= auto | register | static | extern | typedef
 */
bool storage_class_specifier(SpecifierFlags *flags ) {
    if (current_token->type == TOKEN_KEYWORD && str_is_full_word_match(LANGUAGE_STORAGE_CLASS_SPECIFIERS, current_token->value)) {

        if (0 == strcmp(current_token->value, "auto")) {
            flags->is_auto = TRUE;
        } else if (0 == strcmp(current_token->value, "register")) {
            flags->is_register = TRUE;
        } else if (0 == strcmp(current_token->value, "static")) {
            flags->is_static = TRUE;
        } else if (0 == strcmp(current_token->value, "extern")) {
            flags->is_extern = TRUE;
        } else if (0 == strcmp(current_token->value, "typedef")) {
            flags->is_typedef = TRUE;
        }
        // emit(current_token);
        match(current_token);
        return TRUE;
    }
    return FALSE;
}   




/**
 * 3.5.2 Type Specifier
 * 
 * type-specifier ::= void | char | short | int | long | float | double | signed | unsigned | struct | union | enum
 *                  | struct-or-union-specifier
 *                  | enum-specifier
 *                  | typedef-name
 */
bool type_specifier(SpecifierFlags *flags) {
    /* void | char | short | int | long | float | double | signed | unsigned | struct | union | enum */
    if (current_token->type == TOKEN_KEYWORD && str_is_full_word_match(LANGUAGE_TYPE_SPECIFIERS, current_token->value)) {
        if (0 == strcmp(current_token->value, "void")) {
            flags->is_void = TRUE;
        } else if (0 == strcmp(current_token->value, "char")) {
            flags->is_char = TRUE;
        } else if (0 == strcmp(current_token->value, "short")) {
            flags->is_short = TRUE;
        } else if (0 == strcmp(current_token->value, "int")) {
            flags->is_int = TRUE;
        } else if (0 == strcmp(current_token->value, "long")) {
            flags->is_long = TRUE;
        } else if (0 == strcmp(current_token->value, "float")) {
            flags->is_float = TRUE;
        } else if (0 == strcmp(current_token->value, "double")) {
            flags->is_double = TRUE;
        } else if (0 == strcmp(current_token->value, "signed")) {
            flags->is_signed = TRUE;
        } else if (0 == strcmp(current_token->value, "unsigned")) {
            flags->is_unsigned = TRUE;
        }
        // emit(current_token);
        match(current_token);        
        return TRUE;
    }
    /* struct-or-union-specifier */
    if (struct_or_union_specifier()) {
        return TRUE;
    }

    /* enum-specifier */
    if (enum_specifier()) {
        return TRUE;
    }

    /* typedef-name */
    if (typedef_name()) {
        return TRUE;
    }

    return FALSE;
}



/**
 * 3.5.2.1 Struct or Union Specifier
 * 
 * struct-or-union-specifier ::= struct-or-union identifier_{opt} { struct-declaration-list }
 *                            | struct-or-union identifier
 */
bool struct_or_union_specifier() {
    if (current_token->type == TOKEN_KEYWORD && str_is_full_word_match(LANGUAGE_STRUCT_UNION, current_token->value)) {
        emit(current_token);
        match(current_token);
        if (current_token->type == TOKEN_IDENTIFIER) {
            emit(current_token);
            match(current_token);
        }
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "{")) {
            emit(current_token);
            match(current_token);
            // struct-declaration-list
            if (!struct_declaration_list()) {
                char er[256];
                sprintf(er, "syntax error in struct-or-union-specifier ::= struct-or-union identifier_{opt} { struct-declaration-list }. Expected struct-declaration-list, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);
            }
            if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "}")) {
                emit(current_token);
                match(current_token);
                return TRUE;
            } else {
                char er[256];
                sprintf(er, "syntax error in struct-or-union-specifier ::= struct-or-union identifier_{opt} { struct-declaration-list }. Expected }, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.5.2.1 Struct Declarator
 * 
 * struct-declarator ::= declarator
 *                    | declarator_{opt} : constant-expression
 */
bool struct_declarator(SpecifierFlags *flags) {
    /* declarator */
    if (declarator(flags)) {
        /* declarator_{opt} : constant-expression */
        if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ":")) {
            emit(current_token);
            match(current_token);
            if (!constant_expression()) {
                char er[256];
                sprintf(er, "syntax error in struct-declarator ::= declarator_{opt} : constant-expression. Expected constant-expression after ':', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        }
        return TRUE;
    }
    /* : constant-expression */
    if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ":")) {
        emit(current_token);
        match(current_token);
        if (!constant_expression()) {
            char er[256];
            sprintf(er, "syntax error in struct-declarator ::= : constant-expression. Expected constant-expression after ':', Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5.2.1 Struct Declarator List
 * 
 * struct-declarator-list ::= struct-declarator
 *                          | struct-declarator , struct-declarator-list 
 */
bool struct_declarator_list(SpecifierFlags *flags) {
    if (struct_declarator(flags)) {
        while (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (!struct_declarator(flags)) {
                char er[256];
                sprintf(er, "syntax error in struct-declarator-list ::= struct-declarator , struct-declarator-list. Expected struct-declarator after ',', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);
            }
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5.2.1 Specifier Qualifier List
 * 
 * specifier-qualifier-list ::= type-specifier specifier-qualifier-list_{opt}
 *                          | type-qualifier specifier-qualifier-list_{opt}
 */
bool specifier_qualifier_list(SpecifierFlags *flags) {
    if (type_specifier(flags)) {
        specifier_qualifier_list(flags);
        return TRUE;
    }
    if (type_qualifier(flags)) {
        specifier_qualifier_list(flags);
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5.2.1 Struct Declaration
 * 
 * struct-declaration ::= specifier-qualifier-list struct-declarator-list ;
 */
bool struct_declaration() {
    SpecifierFlags *flags = new_SpecifierFlags();
    if (specifier_qualifier_list(flags)) {
        if (struct_declarator_list(flags)) {
            free(flags);  // Done with flags here
            if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ";")) {
                emit(current_token);
                match(current_token);
                return TRUE;
            } else {
                char er[256];
                sprintf(er, "syntax error in struct-declaration ::= specifier-qualifier-list struct-declarator-list ;. Expected ; after struct-declarator-list, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        } else {
            free(flags); //errored out, free flags
            char er[256];
            sprintf(er, "syntax error in struct-declaration ::= specifier-qualifier-list struct-declarator-list ;. Expected struct-declarator-list after specifier-qualifier-list, Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
    }
    free(flags);
    return FALSE;
}

/**
 * 3.5.2.1 Struct Declaration List
 * 
 * struct-declaration-list ::= struct-declaration
 *                           | struct-declaration struct-declaration-list 
 */
bool struct_declaration_list() {
    if (struct_declaration()) {
        struct_declaration_list();
        return TRUE;
    }
    return FALSE;
}



/** 3.5.2.2 Enumeration Specifiers */

/**
 * 3.5.2.2 Enumerator
 * 
 * enumerator ::= enumeration-constant
 *              | enumeration-constant = constant-expression
 */
bool enumerator() {
    /* enumeration-constant */
    if (enumeration_constant()) {
        /* enumeration-constant = constant-expression */
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "=")) {
            emit(current_token);
            match(current_token);
            if (!constant_expression()) {
                char er[256];
                sprintf(er, "syntax error in enumerator ::= enumeration-constant = constant-expression. Expected constant-expression after '=', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5.2.2 Enumerator List
 * 
 * enumerator-list ::= enumerator
 *                   | enumerator , enumerator-list
 */
bool enumerator_list() {
    if (enumerator()) {
        while (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (!enumerator()) {
                char er[256];
                sprintf(er, "syntax error in enumerator-list ::= enumerator , enumerator-list. Expected enumerator after ',', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);
            }
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.5.2.2 Enum Specifier
 * 
 * enum-specifier ::= enum identifier_{opt} { enumerator-list }
 *                  | enum identifier
 */
bool enum_specifier() {
    if (current_token->type == TOKEN_KEYWORD && 0 == str_is_full_word_match(LANGUAGE_ENUM, current_token->value)) {
        emit(current_token);
        match(current_token);
        bool has_identifier = FALSE;
        if (current_token->type == TOKEN_IDENTIFIER) {
            emit(current_token);
            match(current_token);
            has_identifier = TRUE;
        }
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "{")) {
            emit(current_token);
            match(current_token);
            // enumerator-list
            if (!enumerator_list()) {
                char er[256];
                sprintf(er, "syntax error in enum-specifier ::= enum identifier_{opt} { enumerator-list }. Expected enumerator-list, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);
            }
            if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "}")) {
                emit(current_token);
                match(current_token);
                return TRUE;
            } else {
                char er[256];
                sprintf(er, "syntax error in enum-specifier ::= enum identifier_{opt} { enumerator-list }. Expected }, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
            return TRUE;
        }
        if (has_identifier) return TRUE;
        char er[256];
        sprintf(er, "syntax error in enum-specifier ::= enum identifier_{opt} { enumerator-list } | enum identifier. Expected { after enum identifier, Found: %d:%s\n", current_token->type, current_token->value);
        error(er, lineno); 
    }
    return FALSE;
}


/**
 * 3.5.3 Type Qualifier
 * 
 * type-qualifier ::= const | volatile
 */
bool type_qualifier(SpecifierFlags *flags) {
    if (current_token->type == TOKEN_KEYWORD && str_is_full_word_match(LANGUAGE_TYPE_QUALIFIERS, current_token->value)) {
        if (0 == strcmp(current_token->value, "const")) {
            flags->is_const = TRUE;
        } else if (0 == strcmp(current_token->value, "volatile")) {
            flags->is_volatile = TRUE;
        }
        // emit(current_token);
        match(current_token);
        return TRUE;
    }
    return FALSE;
}



/**
 * 3.5.4 Identifier List
 *  
 * identifier-list ::= identifier
 *                   | identifier , identifier-list
 */
bool identifier_list() {
    if (identifier()) {
        while (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (!identifier()) {
                char er[256];
                sprintf(er, "syntax error in identifier-list ::= identifier , identifier-list. Expected identifier after ',', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5.4 Parameter Declaration
 * 
 * parameter-declaration ::= declaration-specifiers declarator
 *                         | declaration-specifiers abstract-declarator_{opt}
 */
bool parameter_declaration() {
    SpecifierFlags *flags = new_SpecifierFlags();
    if (declaration_specifiers(flags)) {
        if (declarator(flags)) {
            free(flags);
            return TRUE;
        }
        abstract_declarator(flags); // optional
        free(flags);
        return TRUE;
    }
    free(flags);
    return FALSE;
}

/**
 * 3.5.4 Parameter List
 *  
 * parameter-list ::= parameter-declaration
 *                    | parameter-declaration , parameter-list
 */
bool parameter_list() {
    if (parameter_declaration()) {
        while (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (!parameter_declaration()) {
                char er[256];
                sprintf(er, "syntax error in parameter-list ::= parameter-declaration , parameter-list. Expected parameter-declaration after ',', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);
            }
        }
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5.4 Parameter Type List
 * 
 * parameter-type-list ::= parameter-list
 *                       | parameter-list , ...
 */
bool parameter_type_list() {
    if (parameter_list()) {
        if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, "...")) {
                emit(current_token);
                match(current_token);
                return TRUE;
            } else {
                char er[256];
                sprintf(er, "syntax error in parameter-type-list ::= parameter-list , '...'. Expected '...', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        }
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.5.4 Type Qualifier List
 * 
 * type-qualifier-list ::= type-qualifier
 *                       | type-qualifier type-qualifier-list
 */
bool type_qualifier_list(SpecifierFlags *flags) {
    if (type_qualifier(flags)) {
        while (type_qualifier(flags));
        return TRUE;
    }
    return FALSE;
}

/**
 * 3.5.4 Pointer
 * 
 * pointer ::= * type-qualifier-list_{opt} 
 *          | * type-qualifier-list_{opt} pointer
 */
bool pointer(SpecifierFlags *flags) {
    if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "*")) {
        emit(current_token);
        match(current_token);
        type_qualifier_list(flags);
        pointer(flags);
        return TRUE;
    }
    return FALSE;
}

/** 
 * 3.5.4 Direct Declarator
 * 
 * direct-declarator ::= identifier
 *                    | ( declarator )
 *                    | direct-declarator [ constant-expression_{opt} ]
 *                    | direct-declarator ( parameter-type-list_{opt} )
 *                    | direct-declarator ( identifier-list )
 * 
 * Note: This is a left recursive grammar rule that has been rewritten to be right recursive
 * 
 *     direct-declarator ::= identifier | ( declarator ) { [ constant-expression_{opt} ] | ( parameter-type-list_{opt} ) | ( identifier-list ) }
 */
Symbol *direct_declarator(SpecifierFlags *flags) {
    bool valid_direct_declarator = FALSE;
    Symbol *current_symbol = NULL;

    /* identifier */
    if (is_identifier()) {
        // TODO: Figure out proper scope
        if (st_insert_symbol(symbol_table, current_token, current_scope, &current_symbol)) {
            // Successfully inserted symbol
            emit(st_new_token_from_symbol(current_symbol));
            match(current_token);
        } else {
            char er[256];
            sprintf(er, "semantic error: redeclaration of identifier '%s' in direct-declarator at %d\n", current_token->value, lineno);
            error(er, lineno);            
        }
        valid_direct_declarator = TRUE;
    }

    /* ( declarator ) */
    if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "(")) {
        //TODO: This is probably not good enough, to understand this is a declarator it must be surrounded by parentheses
        match(current_token);
        if (!declarator(flags)) {
            unmatch(new_token(TOKEN_OPERATOR, "("));
        } else if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ")")) {
            match(current_token);
            valid_direct_declarator = TRUE;
        } else {
            char er[256];
            sprintf(er, "syntax error in direct-declarator ::= ( declarator ). Expected ), Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
    }

    if(valid_direct_declarator) {
        while(1) {
        /* direct-declarator [ constant-expression_{opt} ] */
        // TODO: implement

        /* direct-declarator ( parameter-type-list_{opt} ) */
            if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "(")) {
                emit(current_token);
                match(current_token);
                /* parameter-type-list_{opt} */
                parameter_type_list(); // optional
                if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ")")) {
                    emit(current_token);
                    match(current_token);
                } else {
                    char er[256];
                    sprintf(er, "syntax error in direct-declarator ::= direct-declarator ( parameter-type-list_{opt} ). Expected ), Found: %d:%s\n", current_token->type, current_token->value);
                    error(er, lineno);            
                }
                continue;
            }
        /* direct-declarator ( identifier-list ) */
        // TODO: implement
            break;
        }
        return current_symbol;
    }


    return NULL;
}

/**
 * 3.5.4 Declarator
 * 
 * declarator ::= pointer_{opt} direct-declarator
 */
Symbol *declarator(SpecifierFlags *flags) {
    Symbol *current_symbol = NULL;
    /* pointer_{opt} direct-declarator */
    if (pointer(flags)) {
        if ((current_symbol = direct_declarator(flags))) {
            current_symbol->flags = copy_SpecifierFlags(flags);
            return current_symbol;
        } else {
            char er[256];
            sprintf(er, "syntax error in declarator ::= pointer_{opt} direct-declarator. Expected direct-declarator after pointer, Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
    }
    if ((current_symbol = direct_declarator(flags))) {
        current_symbol->flags = copy_SpecifierFlags(flags);
        return current_symbol;
    }
    return NULL;
}



/**
 * 3.5.5 Direct Abstract Declarator
 * 
 * direct-abstract-declarator ::= ( abstract-declarator )
 *                             | direct-abstract-declarator_{opt} [ constant-expression_{opt} ]
 *                             | direct-abstract-declarator_{opt} ( parameter-type-list_{opt} )
 */
bool direct_abstract_declarator(SpecifierFlags *flags) {
    /* ( abstract-declarator ) */
    if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "(")) {
        match(current_token);
        if (!abstract_declarator(flags)) {
            unmatch(new_token(TOKEN_OPERATOR, "("));
            return FALSE;
        }
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, ")")) {
            match(current_token);
            return TRUE;
        } else {
            char er[256];
            sprintf(er, "syntax error in direct-abstract-declarator ::= ( abstract-declarator ). Expected ), Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
    }
    /* direct-abstract-declarator_{opt} [ constant-expression_{opt} ] */
//TODO: implement
    /* direct-abstract-declarator_{opt} ( parameter-type-list_{opt} ) */
//TODO: implement
    return FALSE;
}

/**
 * 3.5.5 Abstract Declarator
 * 
 * abstract-declarator ::= pointer
 *                       | pointer_{opt} direct-abstract-declarator
 */
bool abstract_declarator(SpecifierFlags *flags) {
    /* pointer */
    if (pointer(flags)) {
        direct_abstract_declarator(flags);
        return TRUE;
    }
    /* direct-abstract-declarator */
    if (direct_abstract_declarator(flags)) {
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.5.5 Type Name
 * 
 * type-name ::= specifier-qualifier-list abstract-declarator_{opt}
 */
bool type_name() {
    SpecifierFlags *flags = new_SpecifierFlags();
    /* specifier-qualifier-list */
    if (specifier_qualifier_list(flags)){
        /* abstract-declarator_{opt} */
        abstract_declarator(flags);
        emit(generate_type_name_token(flags));
        free(flags);
        return TRUE;
    }
    free(flags);
    return FALSE;
}


/**
 * 3.5.6 Typedef Name
 * 
 * typedef-name ::= identifier
 */
bool typedef_name() {
    if (current_token->type == TOKEN_IDENTIFIER && identifier_is_typedef_name(current_token->value)) {
        return TRUE;
    }
    return FALSE;
}


/**
 * 3.5.7 Initializer
 * 
 * initializer ::= assignment-expression
 *               | { initializer-list }
 *               | { initializer-list , }
 */
bool initializer() {
    /* assignment-expression */
    if (assignment_expression()) return TRUE;

    /* { initializer-list } */
    if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "{")) {
        emit(current_token);
        match(current_token);
        if (!initializer_list()) {
            char er[256];
            sprintf(er, "syntax error in initializer ::= { initializer-list }. Expected initializer-list, Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
        if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "}")) {
            emit(current_token);
            match(current_token);
            return TRUE;
        }
        if (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (current_token->type == TOKEN_OPERATOR && 0 == strcmp(current_token->value, "}")) {
                emit(current_token);
                match(current_token);
                return TRUE;
            } else {
                char er[256];
                sprintf(er, "syntax error in initializer ::= { initializer-list , }. Expected }, Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        } else {
            char er[256];
            sprintf(er, "syntax error in initializer ::= { initializer-list }. Expected } or , , Found: %d:%s\n", current_token->type, current_token->value);
            error(er, lineno);            
        }
    }
    return FALSE;
}

/**
 * 3.5.7 Initializer List
 * 
 * initializer-list ::= initializer
 *                    | initializer , initializer-list
 */
bool initializer_list() {
    if (initializer()) {
        while (current_token->type == TOKEN_PUNCTUATOR && 0 == strcmp(current_token->value, ",")) {
            emit(current_token);
            match(current_token);
            if (!initializer()) {
                char er[256];
                sprintf(er, "syntax error in initializer-list ::= initializer , initializer-list. Expected initializer after ',', Found: %d:%s\n", current_token->type, current_token->value);
                error(er, lineno);            
            }
        }
        return TRUE;
    }   
    return FALSE;
}

