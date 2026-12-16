#ifndef ELC_ELCL_STRING_H
#define ELC_ELCL_STRING_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_c.h"
#include "elcl_hash.h"
#include "elcl_eq.h"
#include "elcl_ord.h"

typedef struct String String;
#ifndef ELC_TYPEDEF_Maybe_long
#define ELC_TYPEDEF_Maybe_long
typedef struct Maybe_long Maybe_long;
#endif
#ifndef ELC_TYPEDEF_Maybe_double
#define ELC_TYPEDEF_Maybe_double
typedef struct Maybe_double Maybe_double;
#endif

struct String
{
    char* data;
    int len;
};

#ifndef ELC_STRUCT_Maybe_long
#define ELC_STRUCT_Maybe_long
struct Maybe_long
{
    MaybeKind kind;
    long value;
};
#endif

#ifndef ELC_STRUCT_Maybe_double
#define ELC_STRUCT_Maybe_double
struct Maybe_double
{
    MaybeKind kind;
    double value;
};
#endif

String String_from_c(char* text);
int String_is(String self, char* text);
int String_eq(String self, String other);
int String_cmp(String self, String other);
int String_hash(String self);
String String_head(String self, int n);
int String_starts(String self, String head);
int String_ends(String self, char* tail);
int String_has(String self, char c);
int String_find(String self, String part);
String String_sub(String self, int start, int end);
String String_trim(String self);
String String_cut(String* rest, char sep);
int String_is_any(String self, char* words);
String String_dup(String self);
char* String_to_c(String self);
Maybe_long String_to_long(String self);
Maybe_double String_to_double(String self);
String String_format(char* format, ...);

#endif
