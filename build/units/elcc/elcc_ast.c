#include "elcc_ast.h"


int Decl_is_c_header(Decl* self)
{
    return self->kind == DeclKind_Include && self->path.len == 0 && String_starts(self->name, String_from_c("<")) && !String_ends(self->name, ".elc>");
}

