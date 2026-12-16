#ifndef ELC_ELCC_DIAG_H
#define ELC_ELCC_DIAG_H

#include <string.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_buf.h"
#include "elcl_dynarr.h"

typedef struct Diag Diag;

struct Diag
{
    char* file;
    int line;
    String span;
    char* msg;
    String name;
    char* join;
    String other;
};

String Diag_message(Diag self);
int Diag_where(char* text, char* at, int* line, int* column);
int Diag_column(Diag self, char* text);

#endif
