#ifndef _SYMBOLTABLE_H_
#define _SYMBOLTABLE_H_

#define PRIME 211
#define EOS '\0'

typedef struct {
    char *name;
    int token;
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

int hash(char *s);
SymbolTable *create_SymbolTable();

#define FREE_SYMBOL(s) { \
    if (s) { \
        if (s->name) { \
            free(s->name); \
            s->name = NULL; \
        } \
        free(s); \
        s = NULL; \
    } \
}

#endif /* _SYMBOLTABLE_H_ */