#ifndef ELC_ELCC_MAIN_H
#define ELC_ELCC_MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <locale.h>
#include <wchar.h>
#include <unistd.h>
#define ELC_VERSION "0.1.0"
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_mem.h"
#include "elcl_buf.h"
#include "elcl_file.h"
#include "elcl_dynarr.h"
#include "elcc_unit.h"
#include "elcc_transpiler.h"
#include "elcl_path.h"

#ifndef ELC_TYPEDEF_Dynarr_charp
#define ELC_TYPEDEF_Dynarr_charp
typedef struct Dynarr_charp Dynarr_charp;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
typedef struct RunFlags RunFlags;
#ifndef ELC_TYPEDEF_Slice_charp
#define ELC_TYPEDEF_Slice_charp
typedef struct Slice_charp Slice_charp;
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

#ifndef ELC_STRUCT_Dynarr_Diag
#define ELC_STRUCT_Dynarr_Diag
struct Dynarr_Diag
{
    Diag* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct RunFlags
{
    Dynarr_charp cc;
    int file;
};

#ifndef ELC_STRUCT_Slice_charp
#define ELC_STRUCT_Slice_charp
struct Slice_charp
{
    char** data;
    int len;
};
#endif

int main(int argc, char** argv);
int Run_main(int argc, char** argv);

#endif
