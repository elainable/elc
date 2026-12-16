#ifndef ELC_ELCL_BUF_H
#define ELC_ELCL_BUF_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_string.h"
#include "elcl_mem.h"

typedef struct Buf Buf;

struct Buf
{
    char* data;
    int len;
    int cap;
    Alloc alloc;
};

void Buf_add_char(Buf* self, char c);
void Buf_add_str(Buf* self, String text);
void Buf_add(Buf* self, char* text);
void Buf_add_int(Buf* self, int value);
void Buf_addf(Buf* self, char* format, ...);
String Buf_text(Buf self);
void Buf_clear(Buf* self);
void Buf_free(Buf* self);
void Buf_add_json(Buf* self, String text);

#endif
