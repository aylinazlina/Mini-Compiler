CC = gcc
CFLAGS = -g -Wall
BISON = bison
FLEX = flex

all: mini

parser.tab.c parser.tab.h: parser.y
	$(BISON) -d -o parser.tab.c parser.y

lex.yy.c: lexer.l parser.tab.h
	$(FLEX) lexer.l

mini: parser.tab.c lex.yy.c ast.c symtab.c codegen.c main.c
	$(CC) $(CFLAGS) -o mini parser.tab.c lex.yy.c ast.c symtab.c codegen.c main.c -lm

clean:
	rm -f mini parser.tab.c parser.tab.h lex.yy.c *.o *.s
