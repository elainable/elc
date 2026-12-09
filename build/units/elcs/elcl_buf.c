#include "elcl_buf.h"

static void Buf_grow(Buf* self, int n);

static void Buf_grow(Buf* self, int n)
{
    if (self->len + n + 1 > self->cap)
    {
        self->cap = (self->len + n + 1) * 2;
        self->data = realloc(self->data, self->cap);
    }
}

void Buf_add_char(Buf* self, char c)
{
    Buf_grow(self, 1);
    self->data[self->len] = c;
    self->len = (self->len + 1);
    self->data[self->len] = 0;
}

void Buf_add_str(Buf* self, String text)
{
    int i = 0;
    while ((i < text.len))
    {
        Buf_add_char(self, text.data[i]);
        i = (i + 1);
    }
}

void Buf_add(Buf* self, char* text)
{
    Buf_add_str(self, String_from_c_string(text));
}

void Buf_add_int(Buf* self, int value)
{
    char digits[32];

    snprintf(digits, sizeof(digits), "%d", value);
    Buf_add(self, digits);
}

String Buf_text(Buf self)
{
    return (String){ .data = self.data, .len = self.len, };
}

void Buf_add_json(Buf* self, String text)
{
    int i = 0;
    Buf_add_char(self, '"');
    while ((i < text.len))
    {
        char c = text.data[i];
        if (((c == '"') || (c == '\\')))
        {
            Buf_add_char(self, '\\');
            Buf_add_char(self, c);
        }
        else if ((c == '\n'))
        {
            Buf_add(self, "\\n");
        }
        else if ((c == '\t'))
        {
            Buf_add(self, "\\t");
        }
        else if (((c >= 0) && (c < 32)))
        {
            Buf_add_char(self, ' ');
        }
        else
        {
            Buf_add_char(self, c);
        }
        (i++);
    }
    Buf_add_char(self, '"');
}

