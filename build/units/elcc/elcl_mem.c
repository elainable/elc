#include "elcl_mem.h"


void* Alloc_resize(Alloc self, void* old, long old_size, long size)
{
    if (self.resize)
    {
        return self.resize(self.ctx, old, old_size, size);
    }

    if (size == 0)
    {
        free(old);

        return 0;
    }

    return realloc(old, size);
}

void Mem_free(void* at)
{
    free(at);
}

