#include "elcc_main.h"

static void print_diag(Unit* unit, Diag diag);
static String source_name(char* unit);
static int write_units(Unit* unit, char* dir);
static void print_usage(void);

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
    if ((argc != 3))
    {
        print_usage();
        return 1;
    }
    char* text = File_read(argv[1]);
    if ((text == 0))
    {
        print_usage();
        return 1;
    }
    Unit unit = Unit_check(argv[1], text);
    for (int i = 0; (i < unit.diags.length); (i++))
    {
        print_diag((&unit), unit.diags.data[i]);
    }
    if ((unit.diags.length > 0))
    {
        return 1;
    }
    if (String_ends(String_from_c_string(argv[2]), "/"))
    {
        return write_units((&unit), argv[2]);
    }
    Transpiler transpiler = Transpiler_new((&unit));
    if ((!File_write(argv[2], Transpiler_run((&transpiler)))))
    {
        print_usage();
        return 1;
    }
    return 0;
}

static String source_name(char* unit)
{
    size_t  len = strlen(unit);
    char    *name = malloc(len + 3);

    strcpy(name, unit);

    if (len > 2 && strcmp(name + len - 2, ".h") == 0)
    {
        len -= 2;
    }

    strcpy(name + len, ".c");

    return (String){ .data = name, .len = strlen(name) };
}

static int write_units(Unit* unit, char* dir)
{
    Dynarr_charp names = Unit_names(unit);
    {
        mkdir(dir, 0777);
    }
    for (int i = 0; (i < names.length); (i++))
    {
        Transpiler transpiler = Transpiler_new(unit);
        char* name = names.data[i];
        transpiler.unit = name;
        transpiler.deps = Unit_deps(unit, name);
        Transpiler_write((&transpiler));
        if (((!File_write(Path_join(dir, String_from_c_string(name)), Transpiler_header((&transpiler)))) || (!File_write(Path_join(dir, source_name(name)), Transpiler_source((&transpiler))))))
        {
            print_usage();
            return 1;
        }
    }
    return 0;
}

static void print_usage(void)
{
    fprintf(stderr, "usage: elcc file.elc out.c, or elcc file.elc out/ for a .c and .h per #header\n");
}

