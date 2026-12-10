#include "elcc_main.h"

static void print_diag(Unit* unit, Diag diag);
static String source_name(char* unit);
static int write_units(Unit* unit, char* dir, int lines);
static void print_usage(void);
static void Dynarr_push_charp(Dynarr_charp* self, char* value);

static void print_diag(Unit* unit, Diag diag)
{
    String  msg = Diag_message(diag);
    int     column = Diag_column(diag, Unit_text(unit, diag.file));

    if (column > 0)
    {
        fprintf(stderr, "%s:%d:%d: error: %.*s\n", diag.file, diag.line, column, msg.len, msg.data);
    }
    else
    {
        fprintf(stderr, "%s:%d: error: %.*s\n", diag.file, diag.line, msg.len, msg.data);
    }
}

int main(int argc, char** argv)
{
    if (argc == 2 && String_is(String_from_cstr(argv[1]), "--version"))
    {
        printf("elcc %s\n", ELC_VERSION);
        return 0;
    }
    int lines = 0;
    Dynarr_charp files = (Dynarr_charp){ 0 };
    for (int i = 1; i < argc; i++)
    {
        String arg = String_from_cstr(argv[i]);
        if (String_is(arg, "-g"))
        {
            lines = 1;
        }
        else if (String_is(arg, "-I") && i + 1 < argc)
        {
            i++;
            Pre_add_dir(argv[i]);
        }
        else if (String_starts(arg, String_from_cstr("-I")) && arg.len > 2)
        {
            Pre_add_dir(argv[i] + 2);
        }
        else if (String_starts(arg, String_from_cstr("-")))
        {
            print_usage();
            return 1;
        }
        else
        {
            Dynarr_push_charp(&files, argv[i]);
        }
    }
    if (files.len != 2)
    {
        print_usage();
        return 1;
    }
    char* text = File_read(files.data[0]);
    if (text == 0)
    {
        print_usage();
        return 1;
    }
    Unit unit = Unit_check(files.data[0], text);
    for (int i = 0; i < unit.diags.len; i++)
    {
        print_diag(&unit, unit.diags.data[i]);
    }
    if (unit.diags.len > 0)
    {
        return 1;
    }
    if (String_ends(String_from_cstr(files.data[1]), "/"))
    {
        return write_units(&unit, files.data[1], lines);
    }
    Transpiler transpiler = Transpiler_new(&unit);
    transpiler.lines = lines;
    if (!File_write(files.data[1], Transpiler_run(&transpiler)))
    {
        print_usage();
        return 1;
    }
    return 0;
}

static String source_name(char* unit)
{
    String name = String_from_cstr(unit);
    Buf out = (Buf){ 0 };
    if (String_ends(name, ".h"))
    {
        name.len -= 2;
    }
    Buf_add_str(&out, name);
    Buf_add(&out, ".c");
    return Buf_text(out);
}

static int write_units(Unit* unit, char* dir, int lines)
{
    Dynarr_charp names = Unit_names(unit);
    {
        mkdir(dir, 0777);
    }
    for (int i = 0; i < names.len; i++)
    {
        Transpiler transpiler = Transpiler_new(unit);
        char* name = names.data[i];
        transpiler.unit = name;
        transpiler.lines = lines;
        transpiler.deps = Unit_deps(unit, name);
        Transpiler_write(&transpiler);
        if (!File_write(Path_join(dir, String_from_cstr(name)), Transpiler_header(&transpiler)) || !File_write(Path_join(dir, source_name(name)), Transpiler_source(&transpiler)))
        {
            print_usage();
            return 1;
        }
    }
    return 0;
}

static void print_usage(void)
{
    fprintf(stderr, "usage: elcc [-g] [-I dir] file.elc out.c, or out/ for a .c and .h per #header\n"
        "       -g adds #line, -I dir is looked in first for C headers\n"
        "       elcc --version\n");
}

static void Dynarr_push_charp(Dynarr_charp* self, char* value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(char*) * self->cap, sizeof(char*) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

