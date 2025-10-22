#include "symboltable.h"

int hash(char *s) {
    char *p;
    unsigned h = 0, g;
    for (p = s; *p != EOS; ++p) {
        h = (h << 4) + (*p);
        if ((g = h & 0xF0000000)) {
            h ^= g >> 24;
            h ^= g;
        }
    }
    return h % PRIME;
}

SymbolTable *create_SymbolTable() {
    SymbolTable *st = (SymbolTable *)malloc(sizeof(SymbolTable));
    st->size = PRIME;
    st->entries = (SymbolTableEntry **)malloc(sizeof(SymbolTableEntry *) * st->size);
    for (int i = 0; i < st->size; ++i) {
        st->entries[i] = NULL;
    }
    return st;
}

bool st_insert_symbol(SymbolTable *st, Token *token, Scope *scope, Symbol **return_symbol) {
    int index = hash(token->value);
    SymbolTableEntry *entry = st->entries[index];

    while (entry != NULL) {
        if (strcmp(entry->symbol->name, token->value) == 0 && entry->symbol->scope_id == scope->id) {
            return FALSE; // Symbol already exists
        }
        entry = entry->next;
    }

    // Create new symbol
    Symbol *new_symbol = new_symbol_from_token(token, scope);

    // Insert into symbol table
    SymbolTableEntry *new_entry = (SymbolTableEntry *)malloc(sizeof(SymbolTableEntry));
    new_entry->symbol = new_symbol;
    new_entry->next = st->entries[index];
    st->entries[index] = new_entry;

    *return_symbol = new_symbol;
    return TRUE;
}

Symbol *new_symbol_from_token(Token *token, Scope *scope) {
    Symbol *sym = (Symbol *)malloc(sizeof(Symbol));
    sym->name = strdup(token->value);
    sym->flags = NULL;
    sym->scope_id = scope->id;
    return sym;
}

Symbol *st_lookup_symbol(SymbolTable *st, char *name, Scope *scope) {
    int index = hash(name);
    Scope *current_scope = scope;

    while (current_scope != NULL) {
        SymbolTableEntry *entry = st->entries[index];
        while (entry != NULL) {
            if (strcmp(entry->symbol->name, name) == 0) {
                return entry->symbol; // Symbol found
            }
            entry = entry->next;
        }
        current_scope = current_scope->parent;
    }
    return NULL; // Symbol not found
}

Symbol *st_get_exact_symbol_by_token(SymbolTable *st, Token *token){
    if (token == NULL) return NULL;
    if (token->type != TOKEN_SYMBOL) return NULL;

    char *name = token->value + SCOPE_LEN_LIMIT + 2; // Skip scope id and separator
    int index = hash(name);

    char scope_id_str[SCOPE_LEN_LIMIT + 1];
    strncpy(scope_id_str, token->value, SCOPE_LEN_LIMIT);
    scope_id_str[SCOPE_LEN_LIMIT] = '\0';
    int scope_id = atoi(scope_id_str);

    SymbolTableEntry *entry = st->entries[index];

    while (entry != NULL) {
        if (strcmp(entry->symbol->name, name) == 0 && entry->symbol->scope_id == scope_id) {
            return entry->symbol; // Symbol found
        }
        entry = entry->next;
    }
    return NULL; // Symbol not found
}


char *st_combine_scope_name(int scope_id, char *name){
    char *combined_name = malloc(strlen(name) + SCOPE_LEN_LIMIT + 3); // extra space for scope id and separator

    sprintf(combined_name, "%05d::%s", scope_id, name);
    return combined_name;
}

Token *st_new_token_from_symbol(Symbol *symbol){
    if (symbol == NULL) return NULL;
    return new_token(TOKEN_SYMBOL, st_combine_scope_name(symbol->scope_id, symbol->name));
}

void st_remove_symbol(SymbolTable *st, Symbol *symbol) {
    if (symbol == NULL) return;

    int index = hash(symbol->name);
    SymbolTableEntry *entry = st->entries[index];
    SymbolTableEntry *prev = NULL;

    while (entry != NULL) {
        if (entry->symbol == symbol) {
            if (prev == NULL) {
                st->entries[index] = entry->next;
            } else {
                prev->next = entry->next;
            }
            FREE_SYMBOL(entry->symbol);
            free(entry);
            return;
        }
        prev = entry;
        entry = entry->next;
    }
}

SpecifierFlags *new_SpecifierFlags() {
    SpecifierFlags *flags = (SpecifierFlags *)malloc(sizeof(SpecifierFlags));
    flags->is_auto = FALSE;
    flags->is_static = FALSE;
    flags->is_extern = FALSE;
    flags->is_typedef = FALSE;
    flags->is_register = FALSE;

    flags->is_int = FALSE;
    flags->is_char = FALSE;
    flags->is_void = FALSE;
    flags->is_long = FALSE;
    flags->is_short = FALSE;
    flags->is_float = FALSE;
    flags->is_double = FALSE;
    flags->is_signed = FALSE;
    flags->is_unsigned = FALSE;

    flags->is_const = FALSE;
    flags->is_volatile = FALSE;

    return flags;
}

SpecifierFlags *copy_SpecifierFlags(SpecifierFlags *flags) {
    SpecifierFlags *new_flags = new_SpecifierFlags();
    new_flags->is_auto = flags->is_auto;
    new_flags->is_static = flags->is_static;
    new_flags->is_extern = flags->is_extern;
    new_flags->is_typedef = flags->is_typedef;
    new_flags->is_register = flags->is_register;

    new_flags->is_int = flags->is_int;
    new_flags->is_char = flags->is_char;
    new_flags->is_void = flags->is_void;
    new_flags->is_long = flags->is_long;
    new_flags->is_short = flags->is_short;
    new_flags->is_float = flags->is_float;
    new_flags->is_double = flags->is_double;
    new_flags->is_signed = flags->is_signed;
    new_flags->is_unsigned = flags->is_unsigned;

    new_flags->is_const = flags->is_const;
    new_flags->is_volatile = flags->is_volatile;

    return new_flags;
}

Token *generate_type_name_token(SpecifierFlags *flags) {
    if (flags == NULL) return NULL;

    char buffer[256];
    buffer[0] = EOS;

    if (flags->is_auto) strcat(buffer, "auto ");
    if (flags->is_register) strcat(buffer, "register ");
    if (flags->is_static) strcat(buffer, "static ");
    if (flags->is_extern) strcat(buffer, "extern ");
    if (flags->is_typedef) strcat(buffer, "typedef ");

    if (flags->is_const) strcat(buffer, "const ");
    if (flags->is_volatile) strcat(buffer, "volatile ");

    if (flags->is_unsigned) strcat(buffer, "unsigned ");
    if (flags->is_signed) strcat(buffer, "signed ");
    if (flags->is_short) strcat(buffer, "short ");
    if (flags->is_long) strcat(buffer, "long ");
    if (flags->is_int) strcat(buffer, "int ");
    if (flags->is_char) strcat(buffer, "char ");
    if (flags->is_void) strcat(buffer, "void ");
    if (flags->is_float) strcat(buffer, "float ");
    if (flags->is_double) strcat(buffer, "double ");

    // Remove trailing space
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == ' ') {
        buffer[len - 1] = EOS;
    }

    return new_token(TOKEN_TYPE_NAME, strdup(buffer));
}