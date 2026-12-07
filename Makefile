CC	 = gcc 

VPATH 	 = src include build
CFLAGS = -I include
DEBUG_FLAGS = -fcolor-diagnostics -fansi-escape-codes -g

_SRCS 	= error.c \
		lexer.c \
		main.c \
		parser.c \
		parse_expressions.c \
		parse_declarations.c \
		parse_external_definitions.c \
		parse_statements.c \
		emitter.c \
		identifiers.c \
		symboltable.c \
		scope.c \
		generate.c 

_HEADS 	= global.h \
			language.h \
			lexan.h \
			parser.h \
			identifiers.h \
			symboltable.h \
			generate.h

SRCDIR = src
HEADIR = include

SRCS = $(patsubst %,$(SRCDIR)/%,$(_SRCS))
HEADS = $(patsubst %,$(HEADIR)/%,$(_HEADS))

build/parser: $(SRCS) $(HEADS)
	$(CC) $(CFLAGS) $(OUTPUT_OPTION) $(SRCS)

debug: build/debug

build/debug: $(SRCS) $(HEADS)
	$(CC) $(DEBUG_FLAGS) $(CFLAGS) -o build/parser-debug $(SRCS)

clean:
	rm -f build/parser build/parser-debug 
	rm -rf build/parser-debug.dSYM