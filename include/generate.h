#ifndef _GENERATE_H_
#define _GENERATE_H_

#include "global.h"
#include "parser.h"

void generate_code(TokenStream *ts_in, FILE *out, FILE *debug);
int symbol_table_size_in_bytes(SymbolTable *st);
int bytesize(Symbol *symbol);

#endif /* _GENERATE_H_ */