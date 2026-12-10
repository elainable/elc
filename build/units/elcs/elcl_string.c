#include "elcl_string.h"


String String_from_c_string(char* text)
{
    return (String){ .data = text, .len = (strlen(text)), };
}

int String_is(String self, char* text)
{
    return strlen(text) == (size_t)self.len && memcmp(self.data, text, self.len) == 0;
}

int String_eq(String self, String other)
{
    return self.len == other.len && memcmp(self.data, other.data, self.len) == 0;
}

int String_hash(String self)
{
    unsigned h = 2166136261u;

    for (int i = 0; i < self.len; i++)
    {
        h = (h ^ (unsigned char)self.data[i]) * 16777619u;
    }

    return (int)(h & 0x7fffffff);
}

String String_head(String self, int n)
{
    if ((n < self.len))
    {
        self.len = n;
    }
    return self;
}

int String_starts(String self, String head)
{
    if ((self.len < head.len))
    {
        return 0;
    }
    return String_eq(String_head(self, head.len), head);
}

int String_ends(String self, char* tail)
{
    String end = String_from_c_string(tail);
    if ((self.len < end.len))
    {
        return 0;
    }
    String last = (String){ .data = ((self.data + self.len) - end.len), .len = end.len, };
    return String_eq(last, end);
}

int String_has(String self, char c)
{
    int i = 0;
    while ((i < self.len))
    {
        if ((self.data[i] == c))
        {
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

