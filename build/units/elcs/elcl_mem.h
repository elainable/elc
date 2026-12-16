#ifndef ELC_ELCL_MEM_H
#define ELC_ELCL_MEM_H

#include <stdlib.h>
#include <stddef.h>
#include "elcp_maybe.h"
#include "elcp_result.h"

typedef struct Alloc Alloc;
#ifndef ELC_TYPEDEF_func_voidp_voidp_voidp_long_long
#define ELC_TYPEDEF_func_voidp_voidp_voidp_long_long
typedef void* (*func_voidp_voidp_voidp_long_long)(void*, void*, long, long);
#endif

struct Alloc
{
    func_voidp_voidp_voidp_long_long resize;
    void* ctx;
};

void* Alloc_resize(Alloc self, void* old, long old_size, long size);
void Mem_free(void* at);

#endif
