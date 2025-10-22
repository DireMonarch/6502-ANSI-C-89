#ifndef _PARSER_H_
#define _PARSER_H_

#include "global.h"
#include "language.h"
#include "identifiers.h"
#include "scope.h"
#include "symboltable.h"

extern int lineno;
extern int tokenval;
extern Scope *global_scope;
extern Scope *current_scope;
extern SymbolTable *symbol_table;

/* Globals */
extern FILE *target;


extern Token *current_token;
extern TokenStream *token_stream;
extern TokenStream *output_stream;

extern Token semi;

/* parser.c  */
void parse(TokenStream *ts_in, TokenStream *ts_out, FILE *fp);
// bool operand();
// bool binary_operator(bool consume);
// bool right_unary_operator(bool consume);
// bool left_unary_operator(bool consume);
void match(Token *token);
void unmatch(Token *token);
void emit(Token *token);


/* parse_expressions.c */
bool keyword();
bool identifier();
bool is_identifier();
bool constant();
bool enumeration_constant();
bool literal();
bool primary_expression();
bool postfix_expression();
bool argument_expression_list();
bool unary_expression();
bool cast_expression();
bool multiplicative_expression();
bool additive_expression();
bool shift_expression();
bool relational_expression();
bool equality_expression();
bool and_expression();
bool exclusive_or_expression();
bool inclusive_or_expression();
bool logical_and_expression();
bool logical_or_expression();
bool conditional_expression();
bool assignment_expression();
bool expression();
bool constant_expression();



/* parse_declarations.c */
bool declaration();
bool declaration_specifiers(SpecifierFlags *flags);
bool init_declarator_list(SpecifierFlags *flags);
bool init_declarator(SpecifierFlags *flags);
bool storage_class_specifier(SpecifierFlags *flags);
bool type_specifier(SpecifierFlags *flags);
bool struct_or_union_specifier();
bool struct_declarator(SpecifierFlags *flags);
bool struct_declarator_list(SpecifierFlags *flags);
bool specifier_qualifier_list(SpecifierFlags *flags);
bool struct_declaration();
bool struct_declaration_list();
bool enumerator();
bool enumerator_list();
bool enum_specifier();
bool type_qualifier(SpecifierFlags *flags);
bool identifier_list();
bool parameter_declaration();
bool parameter_list();
bool parameter_type_list();
bool type_qualifier_list(SpecifierFlags *flags);
bool pointer(SpecifierFlags *flags);
Symbol *direct_declarator(SpecifierFlags *flags);
Symbol *declarator(SpecifierFlags *flags);
bool direct_abstract_declarator(SpecifierFlags *flags);
bool abstract_declarator(SpecifierFlags *flags);
bool type_name();
bool typedef_name();
bool initializer();
bool initializer_list();


/* parse_external_definitions.c */
bool translation_unit();
bool external_declaration();
bool function_definition();


/* parse_statements.c */
bool statement();
bool labeled_statement();
bool compound_statement();
bool declaration_list();
bool statement_list();
bool expression_statement();
bool selection_statement();
bool iteration_statement();
bool jump_statement();

#endif /* _PARSER_H_ */