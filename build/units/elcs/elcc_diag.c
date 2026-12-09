#include "elcc_diag.h"


String Diag_message(Diag self)
{
    Buf msg = (Buf){ 0 };
    Buf_add((&msg), self.msg);
    if ((self.name.len > 0))
    {
        Buf_add((&msg), " `");
        Buf_add_str((&msg), self.name);
        Buf_add((&msg), "`");
    }
    if (((self.join != 0) && (self.other.len > 0)))
    {
        Buf_add((&msg), " ");
        Buf_add((&msg), self.join);
        Buf_add((&msg), " `");
        Buf_add_str((&msg), self.other);
        Buf_add((&msg), "`");
    }
    else if ((self.join != 0))
    {
        Buf_add((&msg), " ");
        Buf_add((&msg), self.join);
        Buf_add((&msg), " the end of the file");
    }
    return (String){ .data = msg.data, .len = msg.len, };
}

int Diag_where(char* text, char* at, int* line, int* column)
{
    if (!text || !at || at < text || at > text + strlen(text))
    {
        return 0;
    }

    *line = 1;
    *column = 1;

    for (char *c = text; c < at; c++)
    {
        *column = *c == '\n' ? 1 : *column + 1;
        *line += *c == '\n';
    }

    return 1;
}

int Diag_column(Diag self, char* text)
{
    int line = 0;
    int column = 0;
    if (((!Diag_where(text, self.span.data, (&line), (&column))) || (line != self.line)))
    {
        return 0;
    }
    return column;
}

