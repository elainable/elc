#include "elcc_main.h"

static void print_diag(Unit* unit, Diag diag);
static int print_width(char* s, char* end);
static void print_pad(char* s, char* end);
static char* header_of(char* file);
static int write_pair(Unit* unit, char* out, int lines);
static int print_diags(Unit* unit, Dynarr_Diag diags);
static String source_name(char* unit);
static int write_units(Unit* unit, char* dir, int lines);
static void print_usage(void);
static int take_flag(int argc, char** argv, int i);
static int load(char* path, Unit* unit);
static RunFlags Run_flags(int argc, char** argv);
static int Run_build(Unit* unit, char* source, char* program, Dynarr_charp flags);
static char* Run_temp_dir(void);
static void Run_clean(char* dir, char* source, char* program);
static char* Run_compiler(void);
static int Run_spawn(char* path, char** argv);
static void Dynarr_push_charp(Dynarr_charp* self, char* value);
static void Dynarr_extend_charp(Dynarr_charp* self, Slice_charp values);
static Slice_charp Dynarr_slice_charp(Dynarr_charp* self);
static void Dynarr_reserve_charp(Dynarr_charp* self, int cap);
static Slice_charp Slice_of_charp(char** data, int len);

static void print_diag(Unit* unit, Diag diag)
{
    String      msg = Diag_message(diag);
    const char *text = Unit_text(unit, diag.file);
    int         column = Diag_column(diag, (char *)text);
    int         tty = isatty(2);
    const char *red = tty ? "\033[1;31m" : "";
    const char *bold = tty ? "\033[1m" : "";
    const char *plain = tty ? "\033[0m" : "";

    if (column > 0)
    {
        fprintf(stderr, "%s%s:%d:%d:%s %serror:%s %s%.*s%s\n", bold, diag.file, diag.line, column, plain, red, plain, bold, msg.len, msg.data, plain);
    }
    else
    {
        fprintf(stderr, "%s%s:%d:%s %serror:%s %s%.*s%s\n", bold, diag.file, diag.line, plain, red, plain, bold, msg.len, msg.data, plain);
    }

    if (!tty || column == 0 || text == 0)
    {
        return;
    }

    char *start = diag.span.data - (column - 1);
    char *end = strchr(start, '\n');
    char *span_end = diag.span.data + diag.span.len;

    if (end == 0)
    {
        end = start + strlen(start);
    }

    if (span_end > end)
    {
        span_end = end;
    }

    fprintf(stderr, "%5d | %.*s\n      | ", diag.line, (int)(end - start), start);
    print_pad(start, diag.span.data);
    fprintf(stderr, "%s^", red);

    for (int i = 1; i < print_width(diag.span.data, span_end); i++)
    {
        fputc('~', stderr);
    }

    fprintf(stderr, "%s\n", plain);
}

static int print_width(char* s, char* end)
{
    static int locale;
    int width = 0;

    if (!locale)
    {
        setlocale(LC_CTYPE, "");
        locale = 1;
    }

    while (s < end)
    {
        wchar_t c;
        int     n = mbtowc(&c, s, end - s);

        if (n <= 0)
        {
            width++;
            s++;
            continue;
        }

        int w = wcwidth(c);

        width += w < 0 ? 1 : w;
        s += n;
    }

    return width;
}

static void print_pad(char* s, char* end)
{
    for (char *c = s; c < end; )
    {
        if (*c == '\t')
        {
            fputc('\t', stderr);
            c++;
            continue;
        }

        int n = 1;

        while (c + n < end && ((unsigned char)c[n] & 0xC0) == 0x80)
        {
            n++;
        }

        for (int w = print_width(c, c + n); w > 0; w--)
        {
            fputc(' ', stderr);
        }

        c += n;
    }
}

int main(int argc, char** argv)
{
    if (argc == 2 && String_is(String_from_c(argv[1]), "--version"))
    {
        printf("elcc %s\n", ELC_VERSION);
        return 0;
    }
    if (argc >= 2 && String_is(String_from_c(argv[1]), "run"))
    {
        return Run_main(argc - 2, argv + 2);
    }
    int lines = 0;
    Dynarr_charp files = (Dynarr_charp){ 0 };
    for (int i = 1; i < argc; i++)
    {
        String arg = String_from_c(argv[i]);
        if (String_is(arg, "-g"))
        {
            lines = 1;
        }
        else if (String_starts(arg, String_from_c("-")))
        {
            int used = take_flag(argc, argv, i);
            if (used <= 0)
            {
                print_usage();
                return 1;
            }
            i += used - 1;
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
    Unit unit = (Unit){ 0 };
    if (!load(files.data[0], &unit))
    {
        return 1;
    }
    if (String_ends(String_from_c(files.data[1]), "/"))
    {
        Unit_name_rest(&unit, header_of(files.data[0]));
        return write_units(&unit, files.data[1], lines);
    }
    if (!String_has(String_from_c(Path_base(files.data[1])), '.'))
    {
        return write_pair(&unit, files.data[1], lines);
    }
    Transpiler transpiler = Transpiler_new(&unit);
    transpiler.lines = lines;
    String c = Transpiler_run(&transpiler);
    if (print_diags(&unit, transpiler.diags))
    {
        return 1;
    }
    if (!File_write(files.data[1], c))
    {
        print_usage();
        return 1;
    }
    return 0;
}

static char* header_of(char* file)
{
    String name = String_from_c(Path_base(file));
    Buf out = (Buf){ 0 };
    if (String_ends(name, ".elc"))
    {
        name.len -= 4;
    }
    Buf_add_str(&out, name);
    Buf_add(&out, ".h");
    return out.data;
}

static int write_pair(Unit* unit, char* out, int lines)
{
    Transpiler transpiler = Transpiler_new(unit);
    Buf h = (Buf){ 0 };
    Buf c = (Buf){ 0 };
    char* name = Path_base(out);
    transpiler.lines = lines;
    Transpiler_write(&transpiler);
    if (print_diags(unit, transpiler.diags))
    {
        return 1;
    }
    Buf_add(&h, out);
    Buf_add(&h, ".h");
    Buf_add(&c, out);
    Buf_add(&c, ".c");
    Buf header = (Buf){ 0 };
    Buf_add(&header, name);
    Buf_add(&header, ".h");
    if (!File_write(h.data, Transpiler_header(&transpiler, header.data)) || !File_write(c.data, Transpiler_source(&transpiler, header.data)))
    {
        print_usage();
        return 1;
    }
    return 0;
}

static int print_diags(Unit* unit, Dynarr_Diag diags)
{
    for (int i = 0; i < diags.len; i++)
    {
        print_diag(unit, diags.data[i]);
    }
    return diags.len > 0;
}

static String source_name(char* unit)
{
    String name = String_from_c(unit);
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
        if (print_diags(unit, transpiler.diags))
        {
            return 1;
        }
        if (!File_write(Path_join(dir, String_from_c(name)), Transpiler_header(&transpiler, name)) || !File_write(Path_join(dir, source_name(name)), Transpiler_source(&transpiler, name)))
        {
            print_usage();
            return 1;
        }
    }
    return 0;
}

static void print_usage(void)
{
    fprintf(stderr, "usage: elcc [-g] [-I dir] [-D name[=value]] file.elc out.c, out for out.h and out.c,\n"
        "       or out/ for a .c and .h per #header\n"
        "       -g adds #line, -I dir is looked in first for C headers, -D defines a macro for them\n"
        "       elcc run [-I dir] [-D x] [cc flags] file.elc [args]: build with $CC (else tcc, else cc) and run\n"
        "       elcc --version\n");
}

static int take_flag(int argc, char** argv, int i)
{
    String arg = String_from_c(argv[i]);
    int is_dir = String_starts(arg, String_from_c("-I"));
    int is_define = String_starts(arg, String_from_c("-D"));
    if (!is_dir && !is_define)
    {
        return 0;
    }
    char* value = argv[i] + 2;
    int used = 1;
    if (arg.len == 2)
    {
        if (i + 1 >= argc)
        {
            return -1;
        }
        value = argv[i + 1];
        used = 2;
    }
    if (is_dir)
    {
        Pre_add_dir(value);
    }
    else
    {
        Pre_add_define(value);
    }
    return used;
}

static int load(char* path, Unit* unit)
{
    char* text = File_read(path);
    if (text == 0)
    {
        fprintf(stderr, "elcc: can't read %s\n", path);
        return 0;
    }
    (*unit) = Unit_check(path, text);
    for (int i = 0; i < unit->diags.len; i++)
    {
        print_diag(unit, unit->diags.data[i]);
    }
    return unit->diags.len == 0;
}

int Run_main(int argc, char** argv)
{
    RunFlags flags = Run_flags(argc, argv);
    if (flags.file < 0)
    {
        print_usage();
        return 1;
    }
    char* file = argv[flags.file];
    Unit unit = (Unit){ 0 };
    if (!load(file, &unit))
    {
        return 1;
    }
    if (file[0] != '/' && !load(Path_real(file), &unit))
    {
        return 1;
    }
    char* dir = Run_temp_dir();
    if (dir == 0)
    {
        fprintf(stderr, "elcc run: can't make a temporary folder\n");
        return 1;
    }
    char* source = Path_join(dir, String_from_c("main.c"));
    char* program = Path_join(dir, String_from_c("main"));
    int status = Run_build(&unit, source, program, flags.cc);
    if (status != 0)
    {
        {
            int elc_ret = status;
            Run_clean(dir, source, program);
            return elc_ret;
        }
    }
    Dynarr_charp args = (Dynarr_charp){ 0 };
    for (int i = flags.file; i < argc; i++)
    {
        Dynarr_push_charp(&args, argv[i]);
    }
    Dynarr_push_charp(&args, 0);
    {
        int elc_ret = Run_spawn(program, args.data);
        Run_clean(dir, source, program);
        return elc_ret;
    }
}

static RunFlags Run_flags(int argc, char** argv)
{
    RunFlags flags = (RunFlags){ .file = -1, };
    int i = 0;
    while (i < argc && argv[i][0] == '-')
    {
        if (String_is(String_from_c(argv[i]), "-g"))
        {
            i++;
            continue;
        }
        int used = take_flag(argc, argv, i);
        if (used < 0)
        {
            return flags;
        }
        if (used == 0)
        {
            used = 1;
        }
        for (int k = 0; k < used; k++)
        {
            Dynarr_push_charp(&flags.cc, argv[i + k]);
        }
        i += used;
    }
    if (i < argc)
    {
        flags.file = i;
    }
    return flags;
}

static int Run_build(Unit* unit, char* source, char* program, Dynarr_charp flags)
{
    Transpiler transpiler = Transpiler_new(unit);
    transpiler.lines = 1;
    if (!File_write(source, Transpiler_run(&transpiler)))
    {
        fprintf(stderr, "elcc run: can't write %s\n", source);
        return 1;
    }
    Dynarr_charp cc = (Dynarr_charp){ 0 };
    Dynarr_charp links = Unit_link_flags();
    Dynarr_push_charp(&cc, Run_compiler());
    Dynarr_push_charp(&cc, source);
    Dynarr_push_charp(&cc, "-o");
    Dynarr_push_charp(&cc, program);
    Dynarr_extend_charp(&cc, Dynarr_slice_charp(&flags));
    Dynarr_extend_charp(&cc, Dynarr_slice_charp(&links));
    Dynarr_push_charp(&cc, "-lm");
    Dynarr_push_charp(&cc, 0);
    return Run_spawn(cc.data[0], cc.data);
}

static char* Run_temp_dir(void)
{
    const char *base = getenv("TMPDIR");

    if (!base || !*base)
    {
        base = "/tmp";
    }

    char *dir = malloc(strlen(base) + sizeof("/elcc-run-XXXXXX"));

    sprintf(dir, "%s/elcc-run-XXXXXX", base);

    if (!mkdtemp(dir))
    {
        free(dir);
        return 0;
    }

    return dir;
}

static void Run_clean(char* dir, char* source, char* program)
{
    unlink(program);
    unlink(source);
    rmdir(dir);
}

static char* Run_compiler(void)
{
    const char *cc = getenv("CC");

    if (cc && *cc)
    {
        return (char *)cc;
    }

    const char *path = getenv("PATH");

    if (!path)
    {
        return "cc";
    }

    char *dirs = strdup(path);
    int  found = 0;

    for (char *dir = strtok(dirs, ":"); dir && !found; dir = strtok(0, ":"))
    {
        char tcc[4096];

        // an empty $PATH entry is the current folder
        snprintf(tcc, sizeof(tcc), "%s/tcc", *dir ? dir : ".");
        found = access(tcc, X_OK) == 0;
    }

    free(dirs);

    return found ? "tcc" : "cc";
}

static int Run_spawn(char* path, char** argv)
{
    struct sigaction ignore, old_int, old_quit;

    memset(&ignore, 0, sizeof(ignore));
    ignore.sa_handler = SIG_IGN;
    sigaction(SIGINT, &ignore, &old_int);
    sigaction(SIGQUIT, &ignore, &old_quit);

    pid_t pid = fork();

    if (pid == 0)
    {
        sigaction(SIGINT, &old_int, 0);
        sigaction(SIGQUIT, &old_quit, 0);
        execvp(path, argv);
        fprintf(stderr, "elcc run: can't run %s\n", path);
        _exit(127);
    }

    int status = 0;
    int waited = 0;

    if (pid > 0)
    {
        do
        {
            waited = waitpid(pid, &status, 0) == pid;
        } while (!waited && errno == EINTR);
    }

    sigaction(SIGINT, &old_int, 0);
    sigaction(SIGQUIT, &old_quit, 0);

    if (!waited)
    {
        return 127;
    }

    if (WIFSIGNALED(status))
    {
        return 128 + WTERMSIG(status);
    }

    return WEXITSTATUS(status);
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

static void Dynarr_extend_charp(Dynarr_charp* self, Slice_charp values)
{
    Dynarr_reserve_charp(self, self->len + values.len);
    for (int i = 0; i < values.len; i++)
    {
        Dynarr_push_charp(self, values.data[i]);
    }
}

static Slice_charp Dynarr_slice_charp(Dynarr_charp* self)
{
    return Slice_of_charp(self->data, self->len);
}

static void Dynarr_reserve_charp(Dynarr_charp* self, int cap)
{
    if (cap > self->cap)
    {
        self->data = Alloc_resize(self->alloc, self->data, sizeof(char*) * self->cap, sizeof(char*) * cap);
        self->cap = cap;
    }
}

static Slice_charp Slice_of_charp(char** data, int len)
{
    return (Slice_charp){ .data = data, .len = len, };
}

