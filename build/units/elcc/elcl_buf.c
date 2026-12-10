#include "elcl_buf.h"

static void Buf_grow(Buf* self, int n);

static void Buf_grow(Buf* self, int n)
{
    if (self->len + n + 1 > self->cap)
    {
        int cap = (self->len + n + 1) * 2;

        self->data = Alloc_resize(self->alloc, self->data, self->cap, cap);
        self->cap = cap;
    }
}

void Buf_add_char(Buf* self, char c)
{
    Buf_grow(self, 1);
    self->data[self->len] = c;
    self->len = self->len + 1;
    self->data[self->len] = 0;
}

void Buf_add_str(Buf* self, String text)
{
    int i = 0;
    while (i < text.len)
    {
        Buf_add_char(self, text.data[i]);
        i = i + 1;
    }
}

void Buf_add(Buf* self, char* text)
{
    Buf_add_str(self, String_from_cstr(text));
}

void Buf_add_int(Buf* self, int value)
{
    char digits[32];

    snprintf(digits, sizeof(digits), "%d", value);
    Buf_add(self, digits);
}

void Buf_addf(Buf* self, char* format, ...)
{
    va_list args;
    va_list again;

    va_start(args, format);
    va_copy(again, args);

    int n = vsnprintf(0, 0, format, args);

    va_end(args);
    Buf_grow(self, n);
    vsnprintf(self->data + self->len, n + 1, format, again);
    va_end(again);
    self->len += n;
}

String Buf_text(Buf self)
{
    return (String){ .data = self.data, .len = self.len, };
}

void Buf_clear(Buf* self)
{
    self->len = 0;
    if (self->cap > 0)
    {
        self->data[0] = 0;
    }
}

void Buf_free(Buf* self)
{
    Alloc_resize(self->alloc, self->data, self->cap, 0);
    self->data = 0;
    self->len = 0;
    self->cap = 0;
}

void Buf_add_json(Buf* self, String text)
{
    int i = 0;
    Buf_add_char(self, '"');
    while (i < text.len)
    {
        char c = text.data[i];
        if (c == '"' || c == '\\')
        {
            Buf_add_char(self, '\\');
            Buf_add_char(self, c);
        }
        else if (c == '\n')
        {
            Buf_add(self, "\\n");
        }
        else if (c == '\t')
        {
            Buf_add(self, "\\t");
        }
        else if (c >= 0 && c < 32)
        {
            Buf_add_char(self, ' ');
        }
        else
        {
            Buf_add_char(self, c);
        }
        i++;
    }
    Buf_add_char(self, '"');
}

