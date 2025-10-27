#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symtab.h"

/*
 * Pseudo-assembly code generator for MiniPy
 * Emits human-readable instructions instead of real x86.
 * Output is written to out.s (text file).
 */

static FILE *out;

/* Forward declarations */
void gen_stmt(ASTNode *s);
void gen_expr(ASTNode *n);

/* Expression generator: result conceptually stays in ACC (accumulator) */
void gen_expr(ASTNode *n) {
    if (!n) return;

    switch (n->kind) {
        case AST_INT:
            fprintf(out, "LOAD_CONST %d\n", n->intval);
            break;

        case AST_VAR:
            fprintf(out, "LOAD %s\n", n->name);
            break;

        case AST_BINOP:
            gen_expr(n->left);
            fprintf(out, "PUSH\n");              // save left value
            gen_expr(n->right);
            fprintf(out, "POP R1\n");            // get left into R1
            switch (n->op) {
                case '+': fprintf(out, "ADD R1\n"); break;
                case '-': fprintf(out, "SUB R1\n"); break;
                case '*': fprintf(out, "MUL R1\n"); break;
                case '/': fprintf(out, "DIV R1\n"); break;
                case '%': fprintf(out, "MOD R1\n"); break;
                case '<': fprintf(out, "CMP_LT R1\n"); break;
                case '>': fprintf(out, "CMP_GT R1\n"); break;
                case TOK_EQ:  fprintf(out, "CMP_EQ R1\n"); break;
                case TOK_NEQ: fprintf(out, "CMP_NE R1\n"); break;
                case TOK_LE:  fprintf(out, "CMP_LE R1\n"); break;
                case TOK_GE:  fprintf(out, "CMP_GE R1\n"); break;
                default: fprintf(out, "/* unknown op %c */\n", n->op);
            }
            break;

        case AST_CALL:
            if (strcmp(n->name, "print") == 0) {
                if (n->args && n->args->node) {
                    gen_expr(n->args->node);
                    fprintf(out, "PRINT\n");
                } else {
                    fprintf(out, "PRINT\n");
                }
            } else {
                fprintf(out, "CALL %s\n", n->name);
            }
            break;

        default:
            fprintf(out, "/* expr kind %d */\n", n->kind);
    }
}

/* Statement generator */
void gen_stmt(ASTNode *s) {
    if (!s) return;

    switch (s->kind) {
        case AST_ASSIGN:
            gen_expr(s->left);
            fprintf(out, "STORE %s\n", s->name);
            break;

        case AST_PRINT:
            gen_expr(s->left);
            fprintf(out, "PRINT\n");
            break;

        case AST_IF: {
            static int label_id = 0;
            int id = label_id++;
            gen_expr(s->left);
            fprintf(out, "JZ else_%d\n", id);
            gen_stmt(s->right);          // then-block
            fprintf(out, "JMP endif_%d\n", id);
            fprintf(out, "LABEL else_%d\n", id);
            if (s->args && s->args->node)
                gen_stmt(s->args->node); // else-block
            fprintf(out, "LABEL endif_%d\n", id);
            break;
        }

        case AST_WHILE: {
            static int wid = 0;
            int id = wid++;
            fprintf(out, "LABEL while_start_%d\n", id);
            gen_expr(s->left);           // condition
            fprintf(out, "JZ while_end_%d\n", id);
            gen_stmt(s->right);          // body
            fprintf(out, "JMP while_start_%d\n", id);
            fprintf(out, "LABEL while_end_%d\n", id);
            break;
        }

        case AST_BLOCK: {
            ASTNodeList *p = s->args;
            for (; p && p->node; p = p->next) gen_stmt(p->node);
            break;
        }

        default:
            fprintf(out, "/* stmt kind %d */\n", s->kind);
    }
}

/* Program entry */
void codegen_program(ASTNode *prog, const char *outfilename) {
    out = fopen(outfilename, "w");
    if (!out) { perror("fopen"); exit(1); }

    fprintf(out, ";; ---- MiniPy Pseudo Assembly ----\n");

    symtab_init();
    ASTNodeList *p = prog->args;
    for (; p && p->node; p = p->next)
        gen_stmt(p->node);

    fprintf(out, "HALT\n");
    fclose(out);
}
