#ifndef ELC_ELCC_MAIN_H
#define ELC_ELCC_MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#define ELC_VERSION "0.1.0"
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_mem.h"
#include "elcl_maybe.h"
#include "elcl_buf.h"
#include "elcl_file.h"
#include "elcl_dynarr.h"
#include "elcc_unit.h"
#include "elcc_transpiler.h"

#ifndef ELC_TYPEDEF_Dynarr_charp
#define ELC_TYPEDEF_Dynarr_charp
typedef struct Dynarr_charp Dynarr_charp;
#endif

#ifndef ELC_STRUCT_Dynarr_charp
#define ELC_STRUCT_Dynarr_charp
struct Dynarr_charp
{
    char** data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

int main(int argc, char** argv);

#endif
