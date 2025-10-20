#ifndef __LANGUAGE_H__
#define __LANGUAGE_H__

#define LANGUAGE_KEYWORDS   " do if " \
                            "int for "\
                            "auto else long case enum char void goto " \
                            "break union const float short while " \
                            "double struct switch extern return signed sizeof static " \
                            "typedef default" \
                            "register unsigned continue volatile"

#define LANGUAGE_TYPE_SPECIFIERS " int char void long short float double signed unsigned "

#define LANGUAGE_TYPE_QUALIFIERS " const volatile "

#define LANGUAGE_STRUCT_UNION " union struct "

#define LANGUAGE_ENUM " enum "

#define LANGUAGE_STORAGE_CLASS_SPECIFIERS " auto static extern typedef register "

#define LANGUAGE_NONDIGIT   "abcdefghijklm" \
                            "nopqrstuvwxyz" \
                            "ABCDEFGHIJKLM" \
                            "NOPQRSTUVWXYZ" \
                            "_"

#define LANGUAGE_DIGIT      "0123456789"

#define LANGUAGE_OPERATORS  " [ ] ( ) . & * + - ~ ! / % ^ | ? ; = < > , # " \
                            "-> ++ -- << >> <= >= == !=  && || *= /= %= += -=  &= ^= |= ## " \
                            "<<= >>= " \
                            "sizeof " 

#define LANGUAGE_POSTFIX_OPERATORS " ( [ . -> ++ -- "

#define LANGUAGE_STRUCT_OR_UNION_MEMBER_OPERATORS " . -> "

#define LANGUAGE_BINARY_OPERATORS " + - * / % < > ^ | << >> <= >= == != && || "

#define LANGUAGE_RIGHT_UNARY_OPERATORS " ++ -- "

#define LANGUAGE_LEFT_UNARY_OPERATORS " + - * & ~ ! ++ -- sizeof  "

#define LANGUAGE_MULTIPLICATIVE_OPERATORS " * / % "

#define LANGUAGE_ADDITIVE_OPERATORS " + - "

#define LANGUAGE_SHIFT_OPERATORS " << >> "

#define LANGUAGE_RELATIONAL_OPERATORS " < > <= >= "

#define LANGUAGE_EQUALITY_OPERATORS " == != "

#define LANGUAGE_AND_OPERATORS " & "

#define LANGUAGE_EXCLUSIVE_OR_OPERATORS " ^ "

#define LANGUAGE_INCLUSIVE_OR_OPERATORS " | "

#define LANGUAGE_LOGICAL_AND_OPERATORS " && "

#define LANGUAGE_LOGICAL_OR_OPERATORS " || "

#define LANGUAGE_COMMA_OPERATORS " , "

#define LANGUAGE_ASSIGNMENT_OPERATORS " = *= /= %= += -= &= ^= |= <<= >>= "

#define LANGUAGE_PUNCTUATORS    " [ ] ( ) { } * , : = ; # ... "

#define LANGUAGE_WHITESPACE " \t\n\v\r "

#define LANGUAGE_SOURCE_CARACTER_SET    "ABCDEFGHIJKLMNOPQRSTUVWXYZ" \
                                        "abcdefghijklmnopqrstuvwxyz" \
                                        "0123456789" \
                                        "!\"#%&'()*+,-./:" \
                                        ";<=>?t\\]^_{|}~" \
                                        " \t\v\r"

#define LANGUAGE_OCTAL_DIGITS "01234567"

#define LANGUAGE_HEX_DIGITS "0123456789ABCDEF"

#define LANGUAGE_INT_SUFFIXES_U "uU"
#define LANGUAGE_INT_SUFFIXES_L "lL"

#define LANGUAGE_FLOAT_SUFFIXES "flFL"

#endif  /* __LANGUAGE_H__ */