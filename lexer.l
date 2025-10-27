%{
#include "parser.tab.h"
#include <stdlib.h>
#include <string.h>
%}

digit   [0-9]
id      [A-Za-z_][A-Za-z0-9_]*
ws      [ \t\r\n]+

%%

"def"           { return DEF; }
"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
"return"        { return RETURN; }
"print"         { return PRINT; }

"=="            { return EQ; }
"!="            { return NEQ; }
"<="            { return LE; }
">="            { return GE; }
"<"             { return '<'; }
">"             { return '>'; }

"+"             { return '+'; }
"-"             { return '-'; }
"*"             { return '*'; }
"/"             { return '/'; }
"%"             { return '%'; }
"="             { return '='; }
"("             { return '('; }
")"             { return ')'; }
"{"             { return '{'; }
"}"             { return '}'; }
","             { return ','; }
";"             { return ';'; }

{digit}+        {
                    yylval.intval = atoi(yytext);
                    return INT_LITERAL;
                }

{id}            {
                    yylval.str = strdup(yytext);
                    return IDENT;
                }

{ws}            { /* skip whitespace */ }

.               { /* ignore unknown char for now */ }

%%

int yywrap(void) { return 1; }
