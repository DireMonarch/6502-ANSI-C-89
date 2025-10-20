#include "global.h"



char lexemes[STRMAX];
int lastchar = -1;
int lastentry = 0;

int lookup(char *symbol) {
    for (int i = lastentry; i > 0; --i) {
        if (0 == strcmp(symtable[i].lexptr, s)) {
            return i;
        }
    }    
    return 0;
}

int insert (char *symbol, int tok) {
    int len = strlen(s);
    if (lastentry + 1 >= SYMMAX) {
        error("compiler error: symtable overflow\n");
    }
    if (lastchar + len + 1 >= STRMAX) {
        error("compiler error: lexemes overflow\n");
    }
    ++lastentry;
    symtable[lastentry].token = tok;
    symtable[lastentry].lexptr = &lexemes[lastchar + 1];
    lastchar += len + 1;
    strcpy(symtable[lastentry].lexptr, s);
    return lastentry;
}