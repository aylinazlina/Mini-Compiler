#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "symtab.h"
#include "codegen.h"

extern int yyparse(void);
extern FILE *yyin;
extern ASTNode *root;

int main(int argc, char **argv) {
    if(argc < 2) {
        fprintf(stderr, "Usage: %s <source.mpy>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if(!yyin) { perror("fopen"); return 1; }

    if(yyparse() == 0) {
        fprintf(stderr, "Parsing complete. Generating assembly...\n");
        codegen_program(root, "out.s");
        fprintf(stderr, "Assembly written to out.s\n");
    } else {
        fprintf(stderr, "Parsing failed.\n");
    }
    fclose(yyin);
    return 0;
}
