#ifndef _SYMBOLTABLE_H_
#define _SYMBOLTABLE_H_
#include "global.h"
#include "scope.h"

#define PRIME 211
#define EOS '\0'

#define SCOPE_LEN_LIMIT 5

typedef struct SpecifierFlags SpecifierFlags;


typedef struct {
    int scope_id;
    char *name;
    SpecifierFlags *flags;
} Symbol;

typedef struct SymbolTableEntry SymbolTableEntry;
struct SymbolTableEntry{
    Symbol *symbol;
    SymbolTableEntry *next;
} ;

typedef struct {
    SymbolTableEntry **entries;
    int size;
} SymbolTable;

struct SpecifierFlags {
    /* storage-class-specifiers */
    bool is_auto;
    bool is_static;
    bool is_extern;
    bool is_typedef;
    bool is_register;

    /* type-specifiers */
    bool is_int;
    bool is_char;
    bool is_void;
    bool is_long;
    bool is_short;
    bool is_float;
    bool is_double;
    bool is_signed;
    bool is_unsigned;

    /* type-qualifiers */
    bool is_const;
    bool is_volatile;
} ;



int hash(char *s);
SymbolTable *create_SymbolTable();

Symbol *new_symbol_from_token(Token *token, Scope *scope);
bool st_insert_symbol(SymbolTable *st, Token *token, Scope *scope, Symbol **return_symbol);
Symbol *st_lookup_symbol(SymbolTable *st, char *name, Scope *scope);
Symbol *st_get_exact_symbol_by_token(SymbolTable *st, Token *token);
Token *st_new_token_from_symbol(Symbol *symbol);
char *st_combine_scope_name(int scope_id, char *name);
void st_remove_symbol(SymbolTable *st, Symbol *symbol);

SpecifierFlags *new_SpecifierFlags();
SpecifierFlags *copy_SpecifierFlags(SpecifierFlags *flags);

Token *generate_type_name_token(SpecifierFlags *flags);

#define FREE_SYMBOL(s) { \
    if (s) { \
        if (s->name) { \
            free(s->name); \
            s->name = NULL; \
        } \
        if (s->flags) { \
            free(s->flags); \
            s->flags = NULL; \
        } \
        free(s); \
        s = NULL; \
    } \
}

#endif /* _SYMBOLTABLE_H_ */