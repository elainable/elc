#ifndef ELC_ELCL_STRING_H
#define ELC_ELCL_STRING_H

#include <string.h>
#include "elcl_c.h"
#include "elcl_hash.h"
#include "elcl_eq.h"

typedef struct String String;

struct String
{
    char* data;
    int len;
};

String String_from_c_string(char* text);
int String_is(String self, char* text);
int String_eq(String self, String other);
int String_hash(String self);
String String_head(String self, int n);
int String_starts(String self, String head);
int String_ends(String self, char* tail);
int String_has(String self, char c);

#endif
