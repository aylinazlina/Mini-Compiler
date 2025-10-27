#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"

void codegen_program(ASTNode *prog, const char *outfilename);

#endif
