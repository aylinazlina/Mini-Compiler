#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

ASTNodeList *ast_nodelist_create(void) {
    ASTNodeList *l = malloc(sizeof(*l));
    l->node = NULL; l->next = NULL; return l;
}
void ast_nodelist_append(ASTNodeList *list, ASTNode *n) {
    if(!list->node) { list->node = n; return; }
    ASTNodeList *p = list;
    while(p->next) p = p->next;
    p->next = malloc(sizeof(*p->next));
    p->next->node = n; p->next->next = NULL;
}

ASTNode *make_node(ASTKind kind) {
    ASTNode *n = calloc(1,sizeof(*n));
    n->kind = kind; return n;
}

ASTNode *ast_program(ASTNodeList *stmts) { ASTNode *n=make_node(AST_PROGRAM); n->args=stmts; return n; }
ASTNode *ast_int(int v){ ASTNode *n=make_node(AST_INT); n->intval=v; return n;}
ASTNode *ast_var(char *name){ ASTNode *n=make_node(AST_VAR); n->name=strdup(name); return n;}
ASTNode *ast_binop(int op, ASTNode *a, ASTNode *b){ ASTNode *n=make_node(AST_BINOP); n->op=op; n->left=a; n->right=b; return n;}
ASTNode *ast_assign(char *name, ASTNode *expr){ ASTNode *n=make_node(AST_ASSIGN); n->name=strdup(name); n->left=expr; return n;}
ASTNode *ast_block(ASTNodeList *stmts){ ASTNode *n=make_node(AST_BLOCK); n->args=stmts; return n;}
ASTNode *ast_if(ASTNode *cond, ASTNode *thenb, ASTNode *elseb){ ASTNode *n=make_node(AST_IF); n->left=cond; n->right=thenb; if(elseb) n->args = calloc(1,sizeof(*n->args)), n->args->node = elseb; return n;}
ASTNode *ast_while(ASTNode *cond, ASTNode *body){ ASTNode *n=make_node(AST_WHILE); n->left=cond; n->right=body; return n;}
ASTNode *ast_return(ASTNode *expr){ ASTNode *n=make_node(AST_RETURN); n->left=expr; return n;}
ASTNode *ast_funcdef(char *name, ASTNodeList *params, ASTNodeList *body){ ASTNode *n=make_node(AST_FUNCDEF); n->name=strdup(name); n->args = params; n->left = body->node? body->node : NULL; /* store body in left for simplicity */ n->right = (ASTNode*)body; return n;}
ASTNode *ast_call(char *name, ASTNodeList *args){ ASTNode *n=make_node(AST_CALL); n->name=strdup(name); n->args=args; return n;}
ASTNode *ast_print(ASTNode *expr){ ASTNode *n=make_node(AST_PRINT); n->left=expr; return n;}
ASTNode *ast_param(char *name){ ASTNode *n=make_node(AST_PARAM); n->name=strdup(name); return n; }

/* Very small debug printer (prints kinds) */
void ast_print_dot(ASTNode *prog) {
    /* optional - keep small: notify parse succeeded */
    fprintf(stderr, "Parsed program (AST root kind=%d)\n", prog->kind);
}
