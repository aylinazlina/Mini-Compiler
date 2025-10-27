#ifndef AST_H
#define AST_H
/* comparison op codes */
#define TOK_EQ  256
#define TOK_NEQ 257
#define TOK_LE  258
#define TOK_GE  259


typedef enum { AST_PROGRAM, AST_INT, AST_VAR, AST_BINOP, AST_ASSIGN,
               AST_BLOCK, AST_IF, AST_WHILE, AST_RETURN, AST_FUNCDEF,
               AST_CALL, AST_PRINT, AST_PARAM } ASTKind;

typedef struct ASTNode {
    ASTKind kind;
    int intval;            // for constants
    char *name;            // for identifiers / func names
    int op;                // operator char or token
    struct ASTNode *left, *right; // generic children
    struct ASTNodeList *args;     // for calls/params/stmtlists
} ASTNode;

typedef struct ASTNodeList {
    ASTNode *node;
    struct ASTNodeList *next;
} ASTNodeList;

/* constructors */
ASTNode *ast_program(ASTNodeList *stmts);
ASTNodeList *ast_nodelist_create(void);
void ast_nodelist_append(ASTNodeList *list, ASTNode *n);
ASTNode *ast_int(int v);
ASTNode *ast_var(char *name);
ASTNode *ast_binop(int op, ASTNode *a, ASTNode *b);
ASTNode *ast_assign(char *name, ASTNode *expr);
ASTNode *ast_block(ASTNodeList *stmts);
ASTNode *ast_if(ASTNode *cond, ASTNode *thenb, ASTNode *elseb);
ASTNode *ast_while(ASTNode *cond, ASTNode *body);
ASTNode *ast_return(ASTNode *expr);
ASTNode *ast_funcdef(char *name, ASTNodeList *params, ASTNodeList *body);
ASTNode *ast_call(char *name, ASTNodeList *args);
ASTNode *ast_print(ASTNode *expr);
ASTNode *ast_param(char *name);

/* debug print (optional) */
void ast_print_dot(ASTNode *prog);

#endif
