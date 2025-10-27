%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"   /* make ASTNode visible before %union */

/* forward declarations */
int yylex(void);
void yyerror(const char *s);
ASTNode *root = NULL;
extern int yylineno;
%}

/* Tell Bison to put the same include into parser.tab.h */
%code requires {
    #include "ast.h"
}

%union {
    int intval;
    char *str;
    ASTNode *node;
    ASTNodeList *nodelist;
}


/* Tokens */
%token <intval> INT_LITERAL
%token <str> IDENT
%token DEF IF ELSE WHILE RETURN PRINT
%token EQ NEQ LE GE

/* Nonterminals */
%type <node> program stmt expr funcdef
%type <nodelist> stmt_list param_list param_list_maybe arg_list arg_list_maybe

%%

program:
    stmt_list
    {
        root = ast_program($1);
        $$ = root;
    }
    ;

stmt_list:
      /* empty */            { $$ = ast_nodelist_create(); }
    | stmt_list stmt         { ast_nodelist_append($1, $2); $$ = $1; }
    ;

stmt:
      expr ';'               { $$ = $1; }
    | IDENT '=' expr ';'     { $$ = ast_assign($1, $3); free($1); }
    | IF '(' expr ')' stmt               { $$ = ast_if($3, $5, NULL); }
    | IF '(' expr ')' stmt ELSE stmt     { $$ = ast_if($3, $5, $7); }
    | WHILE '(' expr ')' stmt            { $$ = ast_while($3, $5); }
    | '{' stmt_list '}'                  { $$ = ast_block($2); }
    | RETURN expr ';'                    { $$ = ast_return($2); }
    | PRINT '(' expr ')' ';'             { $$ = ast_print($3); }
    | funcdef                            { $$ = $1; }
    ;

funcdef:
    DEF IDENT '(' param_list_maybe ')' '{' stmt_list '}'
    {
        $$ = ast_funcdef($2, $4, $7);
        free($2);
    }
    ;

param_list_maybe:
      /* empty */            { $$ = ast_nodelist_create(); }
    | param_list             { $$ = $1; }
    ;

param_list:
      IDENT                  { ASTNode *n = ast_param($1); free($1);
                               $$ = ast_nodelist_create(); ast_nodelist_append($$, n); }
    | param_list ',' IDENT   { ASTNode *n = ast_param($3); free($3);
                               $$ = $1; ast_nodelist_append($$, n); }
    ;

expr:
      INT_LITERAL            { $$ = ast_int($1); }
    | IDENT                  { $$ = ast_var($1); free($1); }
    | expr '+' expr          { $$ = ast_binop('+', $1, $3); }
    | expr '-' expr          { $$ = ast_binop('-', $1, $3); }
    | expr '*' expr          { $$ = ast_binop('*', $1, $3); }
    | expr '/' expr          { $$ = ast_binop('/', $1, $3); }
    | expr '%' expr          { $$ = ast_binop('%', $1, $3); }
    | expr EQ expr           { $$ = ast_binop(TOK_EQ, $1, $3); }
    | expr NEQ expr          { $$ = ast_binop(TOK_NEQ, $1, $3); }
    | expr '<' expr          { $$ = ast_binop('<', $1, $3); }
    | expr '>' expr          { $$ = ast_binop('>', $1, $3); }
    | expr LE expr           { $$ = ast_binop(TOK_LE, $1, $3); }
    | expr GE expr           { $$ = ast_binop(TOK_GE, $1, $3); }
    | IDENT '(' arg_list_maybe ')' { $$ = ast_call($1, $3); free($1); }
    | '(' expr ')'           { $$ = $2; }
    ;

arg_list_maybe:
      /* empty */            { $$ = ast_nodelist_create(); }
    | arg_list               { $$ = $1; }
    ;

arg_list:
      expr                   { $$ = ast_nodelist_create(); ast_nodelist_append($$, $1); }
    | arg_list ',' expr      { $$ = $1; ast_nodelist_append($$, $3); }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Parse error at line %d: %s\n", yylineno, s);
}
