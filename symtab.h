#ifndef SYMTAB_H
#define SYMTAB_H

typedef struct VarEntry {
    char *name;
    int offset; /* stack offset */
    struct VarEntry *next;
} VarEntry;

typedef struct FuncEntry {
    char *name;
    int nargs;
    struct FuncEntry *next;
} FuncEntry;

void symtab_init(void);
int symtab_add_var(const char *name);
int symtab_get_offset(const char *name);
void symtab_enter_func(const char *name, int nargs);
FuncEntry *symtab_find_func(const char *name);

#endif
