#include "elcl_string.h"

static int String_is_space(char c);
static Maybe_long Maybe_nothing_long(void);
static Maybe_long Maybe_just_long(long value);
static Maybe_double Maybe_nothing_double(void);
static Maybe_double Maybe_just_double(double value);

String String_from_c(char* text)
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

int String_cmp(String self, String other)
{
    int order = memcmp(self.data, other.data, self.len < other.len ? self.len : other.len);

    if (order != 0)
    {
        return order;
    }

    return (self.len > other.len) - (self.len < other.len);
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
    if (n < self.len)
    {
        self.len = n;
    }
    return self;
}

int String_starts(String self, String head)
{
    if (self.len < head.len)
    {
        return 0;
    }
    return String_eq(String_head(self, head.len), head);
}

int String_ends(String self, char* tail)
{
    String end = String_from_c(tail);
    if (self.len < end.len)
    {
        return 0;
    }
    String last = (String){ .data = self.data + self.len - end.len, .len = end.len, };
    return String_eq(last, end);
}

int String_has(String self, char c)
{
    int i = 0;
    while (i < self.len)
    {
        if (self.data[i] == c)
        {
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

int String_find(String self, String part)
{
    for (int i = 0; i + part.len <= self.len; i++)
    {
        if (String_eq(String_sub(self, i, i + part.len), part))
        {
            return i;
        }
    }
    return -1;
}

String String_sub(String self, int start, int end)
{
    return (String){ .data = self.data + start, .len = end - start, };
}

String String_trim(String self)
{
    while (self.len > 0 && String_is_space(self.data[0]))
    {
        self.data++;
        self.len--;
    }
    while (self.len > 0 && String_is_space(self.data[self.len - 1]))
    {
        self.len--;
    }
    return self;
}

static int String_is_space(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

String String_cut(String* rest, char sep)
{
    int i = 0;
    while (i < rest->len && rest->data[i] != sep)
    {
        i++;
    }
    String part = String_sub(*rest, 0, i);
    if (i < rest->len)
    {
        i++;
    }
    rest->data += i;
    rest->len -= i;
    return part;
}

int String_is_any(String self, char* words)
{
    String rest = String_from_c(words);
    while (rest.len > 0)
    {
        if (String_eq(String_cut(&rest, ' '), self))
        {
            return 1;
        }
    }
    return 0;
}

String String_dup(String self)
{
    return (String){ .data = String_to_c(self), .len = self.len, };
}

char* String_to_c(String self)
{
    char *text = malloc(self.len + 1);

    memcpy(text, self.data, self.len);
    text[self.len] = 0;

    return text;
}

Maybe_long String_to_long(String self)
{
    char* text = String_to_c(self);
    char* end = 0;
    long value = strtol(text, &end, 0);
    int ok = self.len > 0 && *end == 0;
    free(text);
    if (!ok)
    {
        return Maybe_nothing_long();
    }
    return Maybe_just_long(value);
}

Maybe_double String_to_double(String self)
{
    char* text = String_to_c(self);
    char* end = 0;
    double value = strtod(text, &end);
    int ok = self.len > 0 && *end == 0;
    free(text);
    if (!ok)
    {
        return Maybe_nothing_double();
    }
    return Maybe_just_double(value);
}

String String_format(char* format, ...)
{
    va_list args;
    va_list again;

    va_start(args, format);
    va_copy(again, args);

    int     n = vsnprintf(0, 0, format, args);
    char    *data = malloc(n + 1);

    va_end(args);
    vsnprintf(data, n + 1, format, again);
    va_end(again);

    return (String){ .data = data, .len = n };
}

static Maybe_long Maybe_nothing_long(void)
{
    return (Maybe_long){ .kind = MaybeKind_Nothing, };
}

static Maybe_long Maybe_just_long(long value)
{
    return (Maybe_long){ .kind = MaybeKind_Just, .value = value, };
}

static Maybe_double Maybe_nothing_double(void)
{
    return (Maybe_double){ .kind = MaybeKind_Nothing, };
}

static Maybe_double Maybe_just_double(double value)
{
    return (Maybe_double){ .kind = MaybeKind_Just, .value = value, };
}

