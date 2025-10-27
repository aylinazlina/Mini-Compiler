#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

static VarEntry *vars = NULL;
static FuncEntry *funcs = NULL;
static int next_offset = -8; /* next free offset (negative), 8-byte aligned */

void symtab_init(void) {
    /* free previous entries (simple leak-avoidance) */
    VarEntry *v = vars;
    while (v) {
        VarEntry *t = v->next;
        free(v->name);
        free(v);
        v = t;
    }
    vars = NULL;
    /* funcs we keep (or clear) — for now clear them */
    FuncEntry *f = funcs;
    while (f) {
        FuncEntry *tf = f->next;
        free(f->name);
        free(f);
        f = tf;
    }
    funcs = NULL;

    next_offset = -8;
}

int symtab_has_var(const char *name) {
    VarEntry *p = vars;
    while (p) {
        if (strcmp(p->name, name) == 0) return 1;
        p = p->next;
    }
    return 0;
}

int symtab_add_var(const char *name) {
    /* if exists, return existing offset */
    VarEntry *p = vars;
    while (p) {
        if (strcmp(p->name, name) == 0) return p->offset;
        p = p->next;
    }
    VarEntry *v = malloc(sizeof(*v));
    v->name = strdup(name);
    v->offset = next_offset;
    next_offset -= 8;
    v->next = vars;
    vars = v;
    return v->offset;
}

int symtab_get_offset(const char *name) {
    VarEntry *p = vars;
    while (p) {
        if (strcmp(p->name, name) == 0) return p->offset;
        p = p->next;
    }
    return 0; /* caller must handle 0 (means not found) */
}

void symtab_enter_func(const char *name, int nargs) {
    FuncEntry *f = malloc(sizeof(*f));
    f->name = strdup(name);
    f->nargs = nargs;
    f->next = funcs;
    funcs = f;
}

FuncEntry *symtab_find_func(const char *name) {
    FuncEntry *p = funcs;
    while (p) {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    }
    return NULL;
}
