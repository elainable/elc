#include "elcc_unit.h"

static char* Unit_lib(char* path);
static char* Unit_prelude_dir(char* path);
static char* Unit_installed_prelude(void);
static char* Unit_installed(void);
static int Unit_is_dir(char* path);
static char* Unit_header_name(Unit* self, String name);
static void Unit_header(Unit* self, char* from, Decl* decl);
static void Unit_open_or_tell(Unit* self, char* from, Decl* decl, char* path);
static void Unit_include(Unit* self, char* from, Decl* decl);
static void Unit_open_part(Unit* self, char* from, Decl* decl, char* path);
static char* Unit_module(Unit* self, char* from, Decl* decl);
static char* Unit_header_key(Decl* decl);
static int Unit_seen_at(Unit* self, char* path);
static void Unit_open_in(Unit* self, char* from, Decl* decl, char* path);
static void Unit_alias(Unit* self, String name, String target, char* path);
static void Unit_rehome(Unit* self, String ns);
static String Unit_module_ns(Unit* self, char* from, Decl* decl, String ns);
static void Unit_alias_names(Unit* self, NsAlias* alias);
static void Unit_mark_alias(Unit* self, Decl* decl);
static String NsPass_unalias(NsPass* self, String name);
static String NsPass_use_key(String ns, String name);
static String NsPass_seen(NsPass* self, String name);
static String NsPass_seen_type(NsPass* self, String name);
static String NsPass_c_first_name(NsPass* self, String name);
static NsNames* NsPass_space(NsPass* self, String ns);
static int NsPass_is_type(Decl* decl);
static void NsPass_add(NsPass* self, Decl* decl);
static int NsPass_is_generic(NsPass* self, String name);
static int NsPass_own_type(NsPass* self, String name);
static String NsPass_name(NsPass* self, String name);
static String NsPass_c_type(NsPass* self, String name);
static Type NsPass_type(NsPass* self, Type type);
static Dynarr_String NsPass_path(NsPass* self, Dynarr_String path);
static void NsPass_decl(NsPass* self, Decl* decl);
static void NsPass_rename(NsPass* self, Decl* decl);
static void NsPass_exprs(NsPass* self, Dynarr_Expr exprs);
static void NsPass_expr(NsPass* self, Expr* expr);
static void NsPass_stat(NsPass* self, Stat* stat);
static char* Unit_prelude_name(int i);
static int Unit_is_prelude(String name);
static void Unit_use_prelude(Unit* self, char* path);
static void Unit_module_file(Unit* self, char* from, Decl* decl);
static char* Unit_installed_modules(void);
static int Unit_has(Dynarr_charp list, char* name);
static void Unit_link(Unit* self, char* from, Decl* decl);
static void Unit_add_pkg_flags(String output);
static void Unit_add_link_flag(char* flag);
static void Unit_link_error(Unit* self, char* from, Decl* decl, char* msg);
static char* Unit_pkg_config(String name);
static int Unit_plain_name(String name);
static char* Unit_run_pkg_config(String name);
static void CLex_push(Dynarr_PTok* toks, PTok tok);
static void Pre_split_dirs(Dynarr_charp* dirs, char* text);
static char* Pre_gcc_dir(void);
static void Pre_add_flags(char* dir, String text);
static void Pre_add_flag_dir(char* dir, String name);
static int Pre_file(Pre* self, char* path, int dir);
static String Pre_guard(Dynarr_PTok toks);
static void Pre_run_file(Pre* self, char* path, int dir);
static int Pre_active(Dynarr_Cond conds);
static void Pre_run(Pre* self, int at);
static Dynarr_PTok Pre_rest(Dynarr_PTok line, int start);
static void Pre_directive(Pre* self, int at, Dynarr_PTok line, Dynarr_Cond* conds);
static int Pre_test(Pre* self, String name, Dynarr_PTok line);
static void Pre_include_line(Pre* self, int at, Dynarr_PTok line, int is_next);
static String Pre_header_name(Dynarr_PTok line);
static int Pre_is_noise(String word);
static int Pre_is_wrapper(String word);
static TokenKind Pre_token_kind(PTok tok);
static void Pre_flush(Pre* self, Dynarr_PTok* text, char* file);
static void Pre_add(Pre* self, Macro macro);
static void Pre_builtins(Pre* self);
static void Pre_command_line(Pre* self);
static int Pre_has(Dynarr_String names, String name);
static Dynarr_String Pre_with(Dynarr_String names, String name);
static Dynarr_PTok Pre_at_line(Dynarr_PTok body, int line);
static int Pre_args(Dynarr_PTok toks, int open, Dynarr_Dynarr_PTok* args);
static int Pre_param(Macro macro, String name);
static Dynarr_PTok Pre_arg(Macro macro, Dynarr_Dynarr_PTok args, int param);
static Dynarr_PTok Pre_subst(Pre* self, Macro macro, Dynarr_Dynarr_PTok args, Dynarr_String active);
static Dynarr_PTok Pre_paste(Dynarr_PTok toks);
static PTok Pre_stringify(Dynarr_PTok toks);
static int Pre_found(Pre* self, String name);
static PTok Pre_number(int value);
static int If_is(Dynarr_PTok toks, int at, char* text);
static int If_precedence(String op);
static long If_binary(Dynarr_PTok toks, int* at, int min);
static long If_apply(String op, long a, long b);
static long If_unary(Dynarr_PTok toks, int* at);
static long If_number(String text);
static long If_char_value(String text);
static int CReader_is_open(CReader* self, int i);
static int CReader_is_close(CReader* self, int i);
static int C_is_number_word(String word);
static int C_is_tag_word(String word);
static void CReader_var(CReader* self, int start, int end);
static int CReader_field_end(CReader* self, int start, int end);
static void CReader_nested(CReader* self, int start, int end, int index);
static void CReader_field(CReader* self, int start, int end, int index);
static void CReader_params(CReader* self, int start, int end, Decl* decl);
static void CReader_param(CReader* self, int start, int end, Decl* decl);
static void CReader_typedef_body(CReader* self, int start, int open, int name);
static Maybe_Type C_macro_type(Dynarr_PTok body);
static Dynarr_String C_params(Macro macro);
static int CReader_is_path(Dynarr_PTok body);
static Maybe_Type CReader_path_type(CReader* self, int index, Dynarr_PTok path);
static Maybe_Type CReader_field_type(Decl* decl, String name);
static void Dynarr_push_charp(Dynarr_charp* self, char* value);
static void Dynarr_push_String(Dynarr_String* self, String value);
static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value);
static void Dynarr_push_Decl(Dynarr_Decl* self, Decl value);
static void Dynarr_push_Use(Dynarr_Use* self, Use value);
static void Dynarr_push_NsAlias(Dynarr_NsAlias* self, NsAlias value);
static void HashSet_add_String(HashSet_String* self, String key);
static void HashMap_set_String_String(HashMap_String_String* self, String key, String value);
static int HashSet_has_String(HashSet_String* self, String key);
static Maybe_String HashMap_get_String_String(HashMap_String_String* self, String key);
static void Dynarr_push_NsNames(Dynarr_NsNames* self, NsNames value);
static int HashMap_has_String_String(HashMap_String_String* self, String key);
static int Slice_has_String(Slice_String self, String value);
static Slice_String Dynarr_slice_String(Dynarr_String* self);
static void Dynarr_push_Type(Dynarr_Type* self, Type value);
static Type* Mem_box_Type(Type value);
static void Dynarr_push_Field(Dynarr_Field* self, Field value);
static void Dynarr_push_Bound(Dynarr_Bound* self, Bound value);
static Maybe_charp HashMap_get_String_charp(HashMap_String_charp* self, String key);
static void HashMap_set_String_charp(HashMap_String_charp* self, String key, char* value);
static Maybe_CReader HashMap_get_String_CReader(HashMap_String_CReader* self, String key);
static void HashMap_set_String_CReader(HashMap_String_CReader* self, String key, CReader value);
static void Dynarr_push_PTok(Dynarr_PTok* self, PTok value);
static Dynarr_charp Dynarr_clone_charp(Dynarr_charp* self);
static void Dynarr_push_CFile(Dynarr_CFile* self, CFile value);
static void Dynarr_push_Cond(Dynarr_Cond* self, Cond value);
static void Dynarr_push_CToken(Dynarr_CToken* self, CToken value);
static Maybe_int HashMap_get_String_int(HashMap_String_int* self, String key);
static void Dynarr_push_Macro(Dynarr_Macro* self, Macro value);
static void HashMap_set_String_int(HashMap_String_int* self, String key, int value);
static void Dynarr_push_Dynarr_PTok(Dynarr_Dynarr_PTok* self, Dynarr_PTok value);
static Maybe_PTok Dynarr_pop_PTok(Dynarr_PTok* self);
static void Dynarr_extend_PTok(Dynarr_PTok* self, Slice_PTok values);
static Slice_PTok Dynarr_slice_PTok(Dynarr_PTok* self);
static void Dynarr_push_int(Dynarr_int* self, int value);
static void Dynarr_push_CDeclarator(Dynarr_CDeclarator* self, CDeclarator value);
static Maybe_Type Maybe_nothing_Type(void);
static Maybe_Type Maybe_just_Type(Type value);
static void HashMap_set_String_char(HashMap_String_char* self, String key, char value);
static int HashMap_find_String_String(HashMap_String_String* self, String key);
static void HashMap_grow_String_String(HashMap_String_String* self);
static int HashMap_has_String_char(HashMap_String_char* self, String key);
static Maybe_String Maybe_nothing_String(void);
static Maybe_String Maybe_just_String(String value);
static int Slice_find_String(Slice_String self, String value);
static Slice_String Slice_of_String(String* data, int len);
static Type* Mem_alloc_Type(int count);
static int HashMap_find_String_charp(HashMap_String_charp* self, String key);
static Maybe_charp Maybe_nothing_charp(void);
static Maybe_charp Maybe_just_charp(char* value);
static void HashMap_grow_String_charp(HashMap_String_charp* self);
static int HashMap_find_String_CReader(HashMap_String_CReader* self, String key);
static Maybe_CReader Maybe_nothing_CReader(void);
static Maybe_CReader Maybe_just_CReader(CReader value);
static void HashMap_grow_String_CReader(HashMap_String_CReader* self);
static void Dynarr_push_CReader(Dynarr_CReader* self, CReader value);
static void Dynarr_extend_charp(Dynarr_charp* self, Slice_charp values);
static Slice_charp Dynarr_slice_charp(Dynarr_charp* self);
static int HashMap_find_String_int(HashMap_String_int* self, String key);
static Maybe_int Maybe_nothing_int(void);
static Maybe_int Maybe_just_int(int value);
static void HashMap_grow_String_int(HashMap_String_int* self);
static Maybe_PTok Maybe_nothing_PTok(void);
static Maybe_PTok Maybe_just_PTok(PTok value);
static void Dynarr_reserve_PTok(Dynarr_PTok* self, int cap);
static Slice_PTok Slice_of_PTok(PTok* data, int len);
static int HashMap_find_String_char(HashMap_String_char* self, String key);
static void HashMap_grow_String_char(HashMap_String_char* self);
static void Dynarr_push_char(Dynarr_char* self, char value);
static void Dynarr_free_int(Dynarr_int* self);
static void Dynarr_reserve_charp(Dynarr_charp* self, int cap);
static Slice_charp Slice_of_charp(char** data, int len);

static Dynarr_charp link_flags;
static HashMap_String_charp pkg_outputs;
static HashMap_String_CReader readers;
static Dynarr_charp include_dirs;
static Buf command_defines;
static char* Unit_lib(char* path)
{
    char* env = (getenv("ELCL_PATH"));
    Buf lib = (Buf){ 0 };
    if (env != 0)
    {
        return env;
    }
    Buf_add(&lib, Path_dir(path));
    Buf_add(&lib, "/../elc_library");
    if (!Unit_is_dir(lib.data) && Unit_installed() != 0)
    {
        return Unit_installed();
    }
    return lib.data;
}

static char* Unit_prelude_dir(char* path)
{
    char* env = (getenv("ELCP_PATH"));
    Buf dir = (Buf){ 0 };
    if (env != 0)
    {
        return env;
    }
    Buf_add(&dir, Path_dir(path));
    Buf_add(&dir, "/../elc_prelude");
    if (!Unit_is_dir(dir.data) && Unit_installed_prelude() != 0)
    {
        return Unit_installed_prelude();
    }
    return dir.data;
}

static char* Unit_installed_prelude(void)
{
#ifdef ELCP_DEFAULT
    return ELCP_DEFAULT;
#else
    return 0;
#endif
}

static char* Unit_installed(void)
{
#ifdef ELCL_DEFAULT
    return ELCL_DEFAULT;
#else
    return 0;
#endif
}

static int Unit_is_dir(char* path)
{
    struct stat info;

    return stat(path, &info) == 0 && S_ISDIR(info.st_mode);
}

char* Unit_text(Unit* self, char* path)
{
    char* real = Path_real(path);
    for (int i = 0; i < self->seen.len; i++)
    {
        if (Path_same(self->seen.data[i], real))
        {
            return self->texts.data[i];
        }
    }
    return 0;
}

Unit Unit_check(char* path, char* text)
{
    Unit unit = (Unit){ .lib = Unit_lib(path), .prelude = Unit_prelude_dir(path), };
    Unit_load(&unit, path, text, 1);
    Unit_name_spaces(&unit);
    unit.names = Names_new(unit.decls);
    if (unit.diags.len > 0)
    {
        return unit;
    }
    Eval eval = Eval_new(unit.decls, unit.decls.len, unit.names);
    Eval_run(&eval);
    unit.diags = eval.diags;
    unit.diags.len = eval.diags.len;
    return unit;
}

char* Unit_lower(String name)
{
    char *out = malloc(name.len + 1);

    for (int i = 0; i < name.len; i++)
    {
        out[i] = tolower((unsigned char)name.data[i]);
    }

    out[name.len] = 0;

    return out;
}

void Unit_load(Unit* self, char* path, char* text, int is_main)
{
    Parser parser = Parser_new(text);
    Dynarr_Decl decls = (Dynarr_Decl){ 0 };
    int i = 0;
    char* outer = self->unit;
    int at = self->seen.len;
    String ns = self->ns;
    self->ns = (String){ 0 };
    Dynarr_push_charp(&self->seen, Path_real(path));
    Dynarr_push_charp(&self->texts, text);
    Dynarr_push_charp(&self->units, outer);
    Dynarr_push_String(&self->spaces, ns);
    Parser_file(&parser, &decls);
    while (i < decls.len)
    {
        Decl* decl = &decls.data[i];
        if (decl->kind == DeclKind_Header)
        {
            self->unit = Unit_header_name(self, decl->name);
            self->units.data[at] = self->unit;
        }
        else if (decl->kind == DeclKind_Module && decl->name.len > 0)
        {
            self->unit = Unit_module(self, path, decl);
            self->units.data[at] = self->unit;
            ns = Unit_module_ns(self, path, decl, ns);
            self->spaces.data[at] = ns;
        }
        i++;
    }
    i = 0;
    while (i < decls.len)
    {
        decls.data[i].file = path;
        decls.data[i].unit = self->unit;
        decls.data[i].ns = ns;
        if (decls.data[i].kind == DeclKind_Include && decls.data[i].import.len > 0 && ns.len > 0)
        {
            decls.data[i].import = Ns_name(ns, decls.data[i].import);
        }
        i++;
    }
    i = 0;
    while (i < parser.diags.len)
    {
        parser.diags.data[i].file = path;
        Dynarr_push_Diag(&self->diags, parser.diags.data[i]);
        i++;
    }
    i = 0;
    if (is_main)
    {
        self->parsed = parser.diags.len == 0;
    }
    else if (parser.diags.len > 0)
    {
        self->unit = outer;
        return;
    }
    while (i < decls.len)
    {
        Dynarr_push_Decl(&self->decls, decls.data[i]);
        i++;
    }
    if (is_main)
    {
        self->main_len = self->decls.len;
    }
    i = 0;
    while (i < decls.len)
    {
        if (decls.data[i].kind == DeclKind_Link || decls.data[i].kind == DeclKind_Pkg)
        {
            Unit_link(self, path, &decls.data[i]);
        }
        i++;
    }
    Unit_use_prelude(self, path);
    i = 0;
    while (i < decls.len)
    {
        if (decls.data[i].kind == DeclKind_Include)
        {
            self->from_ns = ns;
            Unit_include(self, path, &decls.data[i]);
        }
        i++;
    }
    self->unit = outer;
}

static char* Unit_header_name(Unit* self, String name)
{
    name.data++;
    name.len -= 2;
    for (int i = 0; i < self->units.len; i++)
    {
        char* unit = self->units.data[i];
        if (unit != 0 && String_is(name, unit))
        {
            return unit;
        }
    }
    Buf out = (Buf){ 0 };
    Buf_add_str(&out, name);
    return out.data;
}

int Unit_open(Unit* self, char* path)
{
    char* real = Path_real(path);
    int i = 0;
    while (i < self->seen.len && !Path_same(self->seen.data[i], real))
    {
        i++;
    }
    if (i == self->seen.len)
    {
        char* text = File_read(path);
        if (text == 0)
        {
            return -1;
        }
        Unit_load(self, path, text, 0);
    }
    Use use = (Use){ .from = self->unit, .to = self->units.data[i], };
    Dynarr_push_Use(&self->uses, use);
    return i;
}

static void Unit_header(Unit* self, char* from, Decl* decl)
{
    String name = decl->name;
    char* key = Unit_header_key(decl);
    for (int i = 0; i < self->seen.len; i++)
    {
        if ((strcmp(self->seen.data[i], key) == 0))
        {
            return;
        }
    }
    Dynarr_push_charp(&self->seen, key);
    Dynarr_push_charp(&self->texts, 0);
    Dynarr_push_charp(&self->units, 0);
    Dynarr_push_String(&self->spaces, decl->import);
    CReader reader = CReader_header(name);
    if (!reader.found)
    {
        Diag diag = (Diag){ .file = from, .line = decl->line, .msg = "no such C header", .name = name, };
        Dynarr_push_Diag(&self->diags, diag);
    }
    for (int i = 0; i < reader.decls.len; i++)
    {
        Decl c = reader.decls.data[i];
        c.ns = decl->import;
        Dynarr_push_Decl(&self->decls, c);
    }
}

static void Unit_open_or_tell(Unit* self, char* from, Decl* decl, char* path)
{
    if (Unit_open(self, path) >= 0)
    {
        return;
    }
    Diag diag = (Diag){ .file = from, .line = decl->line, .msg = "no such file", .name = String_from_c(path), };
    Dynarr_push_Diag(&self->diags, diag);
}

static void Unit_include(Unit* self, char* from, Decl* decl)
{
    if (Decl_is_c_header(decl))
    {
        Unit_header(self, from, decl);
        return;
    }
    if (String_starts(decl->name, String_from_c("<")))
    {
        Unit_module_file(self, from, decl);
        return;
    }
    String name = (String){ .data = decl->name.data + 1, .len = decl->name.len - 2, };
    char* path = Path_join(Path_dir(from), name);
    if (decl->import.len == 0 && self->from_ns.len > 0)
    {
        Unit_open_part(self, from, decl, path);
        return;
    }
    Unit_open_in(self, from, decl, path);
}

static void Unit_open_part(Unit* self, char* from, Decl* decl, char* path)
{
    if (Unit_seen_at(self, path) >= 0)
    {
        return;
    }
    String outer = self->ns;
    self->ns = self->from_ns;
    Unit_open_or_tell(self, from, decl, path);
    self->ns = outer;
}

static char* Unit_module(Unit* self, char* from, Decl* decl)
{
    String name = (String){ .data = decl->name.data + 1, .len = decl->name.len - 2, };
    int at = Unit_open(self, Path_join(Path_dir(from), name));
    char* unit = 0;
    if (at >= 0)
    {
        unit = self->units.data[at];
    }
    if (unit == 0)
    {
        Diag diag = (Diag){ .file = from, .line = decl->line, .msg = "#module needs a #header file, not", .name = name, };
        Dynarr_push_Diag(&self->diags, diag);
    }
    return unit;
}

static char* Unit_header_key(Decl* decl)
{
    Buf key = (Buf){ 0 };
    if (decl->import.len > 0)
    {
        Buf_add_str(&key, decl->import);
        Buf_add(&key, " ");
    }
    Buf_add_str(&key, decl->name);
    return key.data;
}

static int Unit_seen_at(Unit* self, char* path)
{
    char* real = Path_real(path);
    for (int i = 0; i < self->seen.len; i++)
    {
        if (Path_same(self->seen.data[i], real))
        {
            return i;
        }
    }
    return -1;
}

static void Unit_open_in(Unit* self, char* from, Decl* decl, char* path)
{
    int at = Unit_seen_at(self, path);
    if (at >= 0 && !String_eq(self->spaces.data[at], decl->import))
    {
        String old = self->spaces.data[at];
        if (decl->import.len == 0)
        {
            Unit_rehome(self, old);
            Unit_alias(self, old, (String){ 0 }, path);
        }
        else
        {
            Unit_alias(self, decl->import, old, path);
        }
        return;
    }
    String outer = self->ns;
    self->ns = decl->import;
    Unit_open_or_tell(self, from, decl, path);
    self->ns = outer;
}

static void Unit_alias(Unit* self, String name, String target, char* path)
{
    for (int i = 0; i < self->aliases.len; i++)
    {
        if (String_eq(self->aliases.data[i].name, name))
        {
            return;
        }
    }
    Dynarr_push_NsAlias(&self->aliases, (NsAlias){ .name = name, .target = target, .file = Path_real(path), });
}

static void Unit_rehome(Unit* self, String ns)
{
    for (int i = 0; i < self->seen.len; i++)
    {
        if (self->texts.data[i] != 0 && String_eq(self->spaces.data[i], ns))
        {
            self->spaces.data[i] = (String){ 0 };
        }
    }
    for (int i = 0; i < self->decls.len; i++)
    {
        if (!self->decls.data[i].is_c && String_eq(self->decls.data[i].ns, ns))
        {
            self->decls.data[i].ns = (String){ 0 };
        }
    }
    for (int i = 0; i < self->aliases.len; i++)
    {
        if (String_eq(self->aliases.data[i].target, ns))
        {
            self->aliases.data[i].target = (String){ 0 };
        }
    }
}

static String Unit_module_ns(Unit* self, char* from, Decl* decl, String ns)
{
    String name = (String){ .data = decl->name.data + 1, .len = decl->name.len - 2, };
    int at = Unit_seen_at(self, Path_join(Path_dir(from), name));
    if (at >= 0 && self->spaces.data[at].len > 0)
    {
        return self->spaces.data[at];
    }
    return ns;
}

void Unit_name_spaces(Unit* self)
{
    NsPass pass = (NsPass){ .aliases = self->aliases, };
    for (int i = 0; i < self->decls.len; i++)
    {
        Decl* decl = &self->decls.data[i];
        if (decl->kind == DeclKind_Include && decl->import.len > 0)
        {
            HashSet_add_String(&pass.imports, decl->import);
            Unit_mark_alias(self, decl);
            for (int k = 0; k < decl->names.len; k++)
            {
                HashMap_set_String_String(&pass.uses, NsPass_use_key(decl->ns, decl->names.data[k]), Ns_name(decl->import, decl->names.data[k]));
            }
        }
    }
    if (pass.imports.map.keys.len == 0)
    {
        return;
    }
    for (int i = 0; i < pass.aliases.len; i++)
    {
        Unit_alias_names(self, &pass.aliases.data[i]);
    }
    for (int i = 0; i < self->decls.len; i++)
    {
        NsPass_add(&pass, &self->decls.data[i]);
    }
    for (int i = 0; i < self->decls.len; i++)
    {
        NsPass_decl(&pass, &self->decls.data[i]);
    }
}

static void Unit_alias_names(Unit* self, NsAlias* alias)
{
    char* unit = 0;
    for (int i = 0; i < self->decls.len && unit == 0; i++)
    {
        Decl* decl = &self->decls.data[i];
        if (decl->file != 0 && !decl->is_c && Path_same(Path_real(decl->file), alias->file))
        {
            unit = decl->unit;
        }
    }
    for (int i = 0; i < self->decls.len; i++)
    {
        Decl* decl = &self->decls.data[i];
        if (decl->is_c || decl->file == 0 || !((unit != 0 && decl->unit == unit) || Path_same(Path_real(decl->file), alias->file)))
        {
            continue;
        }
        if (decl->kind == DeclKind_Func || (decl->kind == DeclKind_Macro && decl->path.len > 0))
        {
            HashSet_add_String(&alias->names, decl->path.data[0]);
        }
        else if (decl->name.len > 0)
        {
            HashSet_add_String(&alias->names, decl->name);
        }
    }
}

static void Unit_mark_alias(Unit* self, Decl* decl)
{
    for (int i = 0; i < self->aliases.len; i++)
    {
        if (String_eq(self->aliases.data[i].name, decl->import))
        {
            decl->is_alias = 1;
            decl->alias_ns = self->aliases.data[i].target;
            decl->alias_file = self->aliases.data[i].file;
        }
    }
}

static String NsPass_unalias(NsPass* self, String name)
{
    int at = String_find(name, String_from_c("::"));
    if (at < 0)
    {
        return name;
    }
    for (int i = 0; i < self->aliases.len; i++)
    {
        NsAlias alias = self->aliases.data[i];
        if (alias.name.len == at && String_eq(String_head(name, at), alias.name))
        {
            String rest = String_sub(name, at + 2, name.len);
            if (!HashSet_has_String(&alias.names, rest))
            {
                return name;
            }
            return alias.target.len == 0 ? rest : Ns_name(alias.target, rest);
        }
    }
    return name;
}

static String NsPass_use_key(String ns, String name)
{
    return String_format("%.*s|%.*s", ns.len, ns.data, name.len, name.data);
}

static String NsPass_seen(NsPass* self, String name)
{
    String ns = self->decl != 0 ? self->decl->ns : (String){ 0 };
    Maybe_String used = HashMap_get_String_String(&self->uses, NsPass_use_key(ns, name));
    if (used.kind == MaybeKind_Just)
    {
        return used.value;
    }
    if (ns.len > 0 && HashSet_has_String(&self->imports, Ns_name(ns, name)))
    {
        return Ns_name(ns, name);
    }
    return name;
}

static String NsPass_seen_type(NsPass* self, String name)
{
    int at = String_find(name, String_from_c("::"));
    if (at < 0)
    {
        return NsPass_own_type(self, name) ? name : NsPass_seen(self, name);
    }
    String head = String_head(name, at);
    String full = NsPass_seen(self, head);
    if (String_eq(full, head))
    {
        return name;
    }
    return Ns_name(full, String_sub(name, at + 2, name.len));
}

static String NsPass_c_first_name(NsPass* self, String name)
{
    int at = -1;
    for (int i = 0; i + 1 < name.len; i++)
    {
        if (name.data[i] == ':' && name.data[i + 1] == ':')
        {
            at = i;
        }
    }
    if (at < 0)
    {
        return name;
    }
    String ns = String_head(name, at);
    String rest = String_sub(name, at + 2, name.len);
    Maybe_String first = HashMap_get_String_String(&self->c_first, rest);
    if (first.kind == MaybeKind_Nothing || String_eq(first.value, ns) || !NsPass_space(self, ns)->is_c)
    {
        return name;
    }
    return Ns_name(first.value, rest);
}

static NsNames* NsPass_space(NsPass* self, String ns)
{
    for (int i = 0; i < self->spaces.len; i++)
    {
        if (String_eq(self->spaces.data[i].ns, ns))
        {
            return &self->spaces.data[i];
        }
    }
    Dynarr_push_NsNames(&self->spaces, (NsNames){ .ns = ns, });
    return &self->spaces.data[self->spaces.len - 1];
}

static int NsPass_is_type(Decl* decl)
{
    return decl->kind == DeclKind_Struct || decl->kind == DeclKind_Enum || decl->kind == DeclKind_Alias || decl->kind == DeclKind_Trait;
}

static void NsPass_add(NsPass* self, Decl* decl)
{
    if (decl->ns.len == 0)
    {
        if (decl->is_c && NsPass_is_type(decl) && decl->kind != DeclKind_Trait)
        {
            HashSet_add_String(&self->c_types, decl->name);
        }
        return;
    }
    NsNames* own = NsPass_space(self, decl->ns);
    own->is_c = own->is_c || decl->is_c;
    if (decl->is_c && NsPass_is_type(decl) && decl->kind != DeclKind_Trait && !HashMap_has_String_String(&self->c_first, decl->name))
    {
        HashMap_set_String_String(&self->c_first, decl->name, decl->ns);
    }
    if (NsPass_is_type(decl))
    {
        HashSet_add_String(&own->types, decl->name);
    }
    else if (decl->kind == DeclKind_Var || (decl->kind == DeclKind_Macro && decl->path.len == 0))
    {
        HashSet_add_String(&own->values, decl->name);
    }
    else if (decl->kind == DeclKind_Func && decl->path.len == 1)
    {
        HashSet_add_String(&own->values, decl->path.data[0]);
    }
}

static int NsPass_is_generic(NsPass* self, String name)
{
    return Slice_has_String(Dynarr_slice_String(&self->decl->generics), name);
}

static int NsPass_own_type(NsPass* self, String name)
{
    return self->own != 0 && HashSet_has_String(&self->own->types, name) && !NsPass_is_generic(self, name) && !(self->decl->is_c && HashSet_has_String(&self->c_types, name));
}

static String NsPass_name(NsPass* self, String name)
{
    return Ns_name(self->own->ns, name);
}

static String NsPass_c_type(NsPass* self, String name)
{
    int at = String_find(name, String_from_c("::"));
    if (at < 0)
    {
        return name;
    }
    String ns = String_head(name, at);
    String rest = String_sub(name, at + 2, name.len);
    for (int i = 0; i < self->spaces.len; i++)
    {
        if (self->spaces.data[i].is_c && String_eq(self->spaces.data[i].ns, ns) && HashSet_has_String(&self->c_types, rest))
        {
            return rest;
        }
    }
    return name;
}

static Type NsPass_type(NsPass* self, Type type)
{
    Dynarr_Type args = (Dynarr_Type){ 0 };
    type.name = NsPass_unalias(self, NsPass_seen_type(self, type.name));
    if (NsPass_own_type(self, type.name))
    {
        type.name = NsPass_name(self, type.name);
    }
    else
    {
        type.name = NsPass_c_type(self, type.name);
    }
    type.name = NsPass_c_first_name(self, type.name);
    for (int i = 0; i < type.args.len; i++)
    {
        Dynarr_push_Type(&args, NsPass_type(self, type.args.data[i]));
    }
    type.args = args;
    return type;
}

static Dynarr_String NsPass_path(NsPass* self, Dynarr_String path)
{
    Dynarr_String out = (Dynarr_String){ 0 };
    String head = path.data[0];
    int from = 1;
    if ((path.len >= 2 || !HashSet_has_String(&self->locals, head)) && !NsPass_own_type(self, head) && !(self->own != 0 && HashSet_has_String(&self->own->values, head)))
    {
        String seen = NsPass_seen(self, head);
        if (!String_eq(seen, head) && !HashSet_has_String(&self->imports, seen))
        {
            Dynarr_push_String(&out, seen);
            for (int i = 1; i < path.len; i++)
            {
                Dynarr_push_String(&out, path.data[i]);
            }
            return out;
        }
        head = seen;
    }
    if (path.len >= 2 && HashSet_has_String(&self->imports, head) && !String_eq(NsPass_unalias(self, Ns_name(head, path.data[1])), Ns_name(head, path.data[1])))
    {
        head = NsPass_unalias(self, Ns_name(head, path.data[1]));
        from = 2;
    }
    else if (path.len >= 2 && HashSet_has_String(&self->imports, head))
    {
        head = Ns_name(head, path.data[1]);
        from = 2;
    }
    else if (NsPass_own_type(self, head) || (self->own != 0 && HashSet_has_String(&self->own->values, head) && (path.len >= 2 || !HashSet_has_String(&self->locals, head))))
    {
        head = NsPass_name(self, head);
    }
    Dynarr_push_String(&out, head);
    for (int i = from; i < path.len; i++)
    {
        Dynarr_push_String(&out, path.data[i]);
    }
    return out;
}

static void NsPass_decl(NsPass* self, Decl* decl)
{
    self->decl = decl;
    self->own = 0;
    self->locals = (HashSet_String){ 0 };
    if (decl->ns.len > 0)
    {
        self->own = NsPass_space(self, decl->ns);
    }
    if (decl->kind == DeclKind_Header || decl->kind == DeclKind_Module || decl->kind == DeclKind_Include || decl->kind == DeclKind_Inline || decl->kind == DeclKind_Link || decl->kind == DeclKind_Pkg)
    {
        return;
    }
    NsPass_rename(self, decl);
    if (decl->type != 0)
    {
        decl->type = Mem_box_Type(NsPass_type(self, decl->type[0]));
    }
    Dynarr_Field fields = (Dynarr_Field){ 0 };
    for (int i = 0; i < decl->fields.len; i++)
    {
        Field field = decl->fields.data[i];
        field.type = NsPass_type(self, field.type);
        Dynarr_push_Field(&fields, field);
        if (decl->kind == DeclKind_Func)
        {
            HashSet_add_String(&self->locals, field.name);
        }
    }
    decl->fields = fields;
    if (decl->is_c)
    {
        return;
    }
    for (int i = 0; i < decl->fields.len; i++)
    {
        NsPass_exprs(self, decl->fields.data[i].sizes);
    }
    NsPass_exprs(self, decl->sizes);
    NsPass_expr(self, decl->body);
}

static void NsPass_rename(NsPass* self, Decl* decl)
{
    if (decl->kind == DeclKind_Func || (decl->kind == DeclKind_Macro && decl->path.len > 0))
    {
        decl->path = NsPass_path(self, decl->path);
    }
    else if (self->own != 0)
    {
        decl->name = NsPass_name(self, decl->name);
    }
    decl->trait = NsPass_unalias(self, decl->trait);
    if (NsPass_own_type(self, decl->trait))
    {
        decl->trait = NsPass_name(self, decl->trait);
    }
    Dynarr_Bound bounds = (Dynarr_Bound){ 0 };
    for (int i = 0; i < decl->bounds.len; i++)
    {
        Bound bound = decl->bounds.data[i];
        bound.trait = NsPass_unalias(self, bound.trait);
        if (NsPass_own_type(self, bound.trait))
        {
            bound.trait = NsPass_name(self, bound.trait);
        }
        Dynarr_push_Bound(&bounds, bound);
    }
    decl->bounds = bounds;
}

static void NsPass_exprs(NsPass* self, Dynarr_Expr exprs)
{
    for (int i = 0; i < exprs.len; i++)
    {
        NsPass_expr(self, &exprs.data[i]);
    }
}

static void NsPass_expr(NsPass* self, Expr* expr)
{
    if (expr == 0)
    {
        return;
    }
    if (expr->kind == ExprKind_Path)
    {
        expr->path = NsPass_path(self, expr->path);
    }
    for (int i = 0; i < expr->types.len; i++)
    {
        expr->types.data[i] = NsPass_type(self, expr->types.data[i]);
    }
    NsPass_expr(self, expr->lhs);
    NsPass_expr(self, expr->rhs);
    NsPass_expr(self, expr->other);
    NsPass_exprs(self, expr->args);
    for (int i = 0; i < expr->fields.len; i++)
    {
        NsPass_expr(self, expr->fields.data[i].value);
    }
    for (int i = 0; i < expr->stats.len; i++)
    {
        NsPass_stat(self, &expr->stats.data[i]);
    }
}

static void NsPass_stat(NsPass* self, Stat* stat)
{
    if (stat == 0)
    {
        return;
    }
    if (stat->kind == StatKind_Decl)
    {
        Decl* var = stat->decl;
        HashSet_add_String(&self->locals, var->name);
        var->type = Mem_box_Type(NsPass_type(self, var->type[0]));
        NsPass_exprs(self, var->sizes);
        NsPass_expr(self, var->body);
    }
    NsPass_expr(self, stat->expr);
    NsPass_expr(self, stat->body);
    NsPass_stat(self, stat->init);
    NsPass_expr(self, stat->step);
    NsPass_stat(self, stat->other);
}

static char* Unit_prelude_name(int i)
{
    if (i == 0)
    {
        return "Maybe";
    }
    if (i == 1)
    {
        return "Result";
    }
    return 0;
}

static int Unit_is_prelude(String name)
{
    for (int i = 0; Unit_prelude_name(i) != 0; i++)
    {
        if (String_is(name, Unit_prelude_name(i)))
        {
            return 1;
        }
    }
    return 0;
}

static void Unit_use_prelude(Unit* self, char* path)
{
    char* real = Path_real(path);
    for (int i = 0; Unit_prelude_name(i) != 0; i++)
    {
        Buf part = (Buf){ 0 };
        Buf_add(&part, self->prelude);
        Buf_add(&part, "/elcp_");
        Buf_add(&part, Unit_lower(String_from_c(Unit_prelude_name(i))));
        Buf_add(&part, ".elc");
        if (Path_same(Path_real(part.data), real))
        {
            return;
        }
        if (Unit_open(self, part.data) < 0)
        {
            Diag diag = (Diag){ .file = path, .line = 1, .msg = "no prelude file", .name = String_from_c(part.data), };
            Dynarr_push_Diag(&self->diags, diag);
            return;
        }
    }
}

Dynarr_charp Unit_module_dirs(void)
{
    Dynarr_charp dirs = (Dynarr_charp){ 0 };
    char* env = (getenv("ELCM_PATH"));
    char* home = (getenv("HOME"));
    if (env != 0)
    {
        Pre_split_dirs(&dirs, env);
    }
    if (home != 0)
    {
        Dynarr_push_charp(&dirs, Path_join(home, String_from_c(".local/share/elc/elc_modules")));
    }
    if (Unit_installed_modules() != 0)
    {
        Dynarr_push_charp(&dirs, Unit_installed_modules());
    }
    return dirs;
}

static void Unit_module_file(Unit* self, char* from, Decl* decl)
{
    String name = (String){ .data = decl->name.data + 1, .len = decl->name.len - 2, };
    char* path = Unit_module_path(self->lib, name);
    if (path != 0)
    {
        Unit_open_in(self, from, decl, path);
        return;
    }
    Diag diag = (Diag){ .file = from, .line = decl->line, .msg = "no such elc module", .name = decl->name, };
    Dynarr_push_Diag(&self->diags, diag);
}

char* Unit_module_path(char* lib, String name)
{
    if (String_starts(name, String_from_c("elcl/")))
    {
        Buf path = (Buf){ 0 };
        Buf_add(&path, lib);
        Buf_add(&path, "/elcl_");
        Buf_add_str(&path, String_sub(name, 5, name.len));
        return Pre_exists(path.data) ? path.data : 0;
    }
    Dynarr_charp dirs = Unit_module_dirs();
    for (int i = 0; i < dirs.len; i++)
    {
        char* path = Path_join(dirs.data[i], name);
        if (Pre_exists(path))
        {
            return path;
        }
    }
    return 0;
}

static char* Unit_installed_modules(void)
{
#ifdef ELCM_DEFAULT
    return ELCM_DEFAULT;
#else
    return 0;
#endif
}

static int Unit_has(Dynarr_charp list, char* name)
{
    for (int i = 0; i < list.len; i++)
    {
        if (list.data[i] == name)
        {
            return 1;
        }
    }
    return 0;
}

Dynarr_charp Unit_names(Unit* self)
{
    Dynarr_charp names = (Dynarr_charp){ 0 };
    for (int i = 0; i < self->units.len; i++)
    {
        char* name = self->units.data[i];
        if (name != 0 && !Unit_has(names, name))
        {
            Dynarr_push_charp(&names, name);
        }
    }
    return names;
}

Dynarr_charp Unit_deps(Unit* self, char* unit)
{
    Dynarr_charp deps = (Dynarr_charp){ 0 };
    for (int i = 0; i < self->uses.len; i++)
    {
        Use use = self->uses.data[i];
        if (use.from == unit && use.to != 0 && use.to != unit && !Unit_has(deps, use.to))
        {
            Dynarr_push_charp(&deps, use.to);
        }
    }
    return deps;
}

void Unit_name_rest(Unit* self, char* name)
{
    for (int i = 0; i < self->decls.len; i++)
    {
        if (self->decls.data[i].unit == 0 && !self->decls.data[i].is_c)
        {
            self->decls.data[i].unit = name;
        }
    }
    for (int i = 0; i < self->units.len; i++)
    {
        if (self->units.data[i] == 0 && self->texts.data[i] != 0)
        {
            self->units.data[i] = name;
        }
    }
    for (int i = 0; i < self->uses.len; i++)
    {
        if (self->uses.data[i].from == 0)
        {
            self->uses.data[i].from = name;
        }
    }
}

Dynarr_charp Unit_link_flags(void)
{
    return link_flags;
}

static void Unit_link(Unit* self, char* from, Decl* decl)
{
    if (decl->name.len < 2)
    {
        return;
    }
    String name = String_sub(decl->name, 1, decl->name.len - 1);
    if (!Unit_plain_name(name))
    {
        Unit_link_error(self, from, decl, "not a library name");
        return;
    }
    if (decl->kind == DeclKind_Link)
    {
        Buf flag = (Buf){ 0 };
        Buf_add(&flag, "-l");
        Buf_add_str(&flag, name);
        Unit_add_link_flag(String_to_c(Buf_text(flag)));
        return;
    }
    char* output = Unit_pkg_config(name);
    if (output == 0)
    {
        Unit_link_error(self, from, decl, "no such pkg-config package");
        return;
    }
    Unit_add_pkg_flags(String_from_c(output));
}

static void Unit_add_pkg_flags(String output)
{
    while (output.len > 0)
    {
        String word = String_trim(String_cut(&output, ' '));
        if (word.len == 0)
        {
            continue;
        }
        char* flag = String_to_c(word);
        if (word.len > 2 && String_starts(word, String_from_c("-I")))
        {
            Pre_add_dir(flag + 2);
        }
        else if (word.len > 2 && String_starts(word, String_from_c("-D")))
        {
            Pre_add_define(flag + 2);
        }
        Unit_add_link_flag(flag);
    }
}

static void Unit_add_link_flag(char* flag)
{
    for (int i = 0; i < link_flags.len; i++)
    {
        if ((strcmp(link_flags.data[i], flag) == 0))
        {
            return;
        }
    }
    Dynarr_push_charp(&link_flags, flag);
}

static void Unit_link_error(Unit* self, char* from, Decl* decl, char* msg)
{
    Diag diag = (Diag){ .file = from, .line = decl->line, .msg = msg, .name = decl->name, };
    Dynarr_push_Diag(&self->diags, diag);
}

static char* Unit_pkg_config(String name)
{
    Maybe_charp cached = HashMap_get_String_charp(&pkg_outputs, name);
    if (cached.kind == MaybeKind_Just)
    {
        return cached.value;
    }
    char* output = Unit_run_pkg_config(name);
    HashMap_set_String_charp(&pkg_outputs, String_from_c(String_to_c(name)), output);
    return output;
}

static int Unit_plain_name(String name)
{
    if (name.len == 0)
    {
        return 0;
    }
    for (int i = 0; i < name.len; i++)
    {
        char c = name.data[i];
        int letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        int digit = c >= '0' && c <= '9';
        if (!letter && !digit && c != '-' && c != '_' && c != '.' && c != '+')
        {
            return 0;
        }
    }
    return 1;
}

static char* Unit_run_pkg_config(String name)
{
    char cmd[512];

    snprintf(cmd, sizeof(cmd), "pkg-config --cflags --libs '%.*s' 2>/dev/null", name.len, name.data);

    FILE *p = popen(cmd, "r");

    if (!p)
    {
        return 0;
    }

    char    *output = malloc(8192);
    size_t  n = fread(output, 1, 8191, p);

    output[n] = 0;

    if (pclose(p) != 0)
    {
        free(output);
        return 0;
    }

    // spaces only, so Unit::add_pkg_flags can split on ' '
    for (size_t i = 0; i < n; i++)
    {
        if (output[i] == '\n' || output[i] == '\t')
        {
            output[i] = ' ';
        }
    }

    return output;
}

CReader CReader_header(String name)
{
    Maybe_CReader cached = HashMap_get_String_CReader(&readers, name);
    CReader reader = (CReader){ 0 };
    if (cached.kind == MaybeKind_Just)
    {
        return cached.value;
    }
    Pre pre = Pre_new();
    reader.found = Pre_include_name(&pre, name, 0, -1);
    reader.tokens = pre.out;
    CReader_read(&reader);
    CReader_macros(&reader, &pre);
    CReader_macro_fields(&reader, &pre);
    if (reader.found)
    {
        HashMap_set_String_CReader(&readers, String_from_c(String_to_c(name)), reader);
    }
    return reader;
}

void CReader_add(CReader* self, Decl decl)
{
    decl.is_c = 1;
    Dynarr_push_Decl(&self->decls, decl);
}

int CReader_find(CReader* self, DeclKind kind, String name)
{
    for (int i = 0; i < self->decls.len; i++)
    {
        if (self->decls.data[i].kind == kind && String_eq(self->decls.data[i].name, name))
        {
            return i;
        }
    }
    return -1;
}

static void CLex_push(Dynarr_PTok* toks, PTok tok)
{
    Dynarr_push_PTok(toks, tok);
}

Dynarr_PTok CLex_all(char* text)
{
    static const char   *three[] = { "...", "<<=", ">>=" };
    static const char   *two[] = { "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&",
                                   "||", "*=", "/=", "%=", "+=", "-=", "&=", "^=", "|=", "##" };
    Dynarr_PTok         toks = { 0 };
    char                *p = text;
    int                 line = 1;

    while (*p)
    {
        char    *s = p;
        PKind   kind = PKind_Punct;

        if (p[0] == '\\' && (p[1] == '\n' || (p[1] == '\r' && p[2] == '\n')))
        {
            p += p[1] == '\n' ? 2 : 3;
            line++;
            continue;
        }

        if (*p == '\n')
        {
            CLex_push(&toks, (PTok){ PKind_Newline, { p, 1 }, line, 0 });
            p++;
            line++;
            continue;
        }

        if (isspace((unsigned char)*p))
        {
            p++;
            continue;
        }

        if (p[0] == '/' && p[1] == '*')
        {
            for (p += 2; *p && !(p[0] == '*' && p[1] == '/'); p++)
            {
                line += *p == '\n';
            }

            p += *p ? 2 : 0;
            continue;
        }

        if (p[0] == '/' && p[1] == '/')
        {
            while (*p && *p != '\n')
            {
                p++;
            }

            continue;
        }

        if (isalpha((unsigned char)*p) || *p == '_')
        {
            kind = PKind_Ident;

            while (isalnum((unsigned char)*p) || *p == '_')
            {
                p++;
            }
        }
        else if (isdigit((unsigned char)*p) || (*p == '.' && isdigit((unsigned char)p[1])))
        {
            kind = PKind_Number;

            for (p++; isalnum((unsigned char)*p) || *p == '.' || *p == '_'
                || ((*p == '+' || *p == '-') && strchr("eEpP", p[-1])); p++)
            {
            }
        }
        else if (*p == '"' || *p == '\'')
        {
            char quote = *p++;

            kind = quote == '"' ? PKind_Str : PKind_Char;

            while (*p && *p != quote && *p != '\n')
            {
                p += p[0] == '\\' && p[1] ? 2 : 1;
            }

            p += *p == quote;
        }
        else
        {
            int len = 1;

            for (int i = 0; i < 3 && len == 1; i++)
            {
                len = strncmp(p, three[i], 3) == 0 ? 3 : 1;
            }

            for (int i = 0; i < 20 && len == 1; i++)
            {
                len = strncmp(p, two[i], 2) == 0 ? 2 : 1;
            }

            p += len;
        }

        CLex_push(&toks, (PTok){ kind, { s, (int)(p - s) }, line, 0 });
    }

    CLex_push(&toks, (PTok){ PKind_Newline, { p, 0 }, line, 0 });

    return toks;
}

PTok CLex_make(String text, int line)
{
    Dynarr_PTok toks = CLex_all(String_to_c(text));
    if (toks.len > 1)
    {
        PTok tok = toks.data[0];
        tok.line = line;
        return tok;
    }
    return (PTok){ .kind = PKind_Punct, .text = text, .line = line, };
}

void Pre_add_dir(char* dir)
{
    Dynarr_push_charp(&include_dirs, dir);
}

Dynarr_charp Pre_dirs(void)
{
    Dynarr_charp dirs = Dynarr_clone_charp(&include_dirs);
    char* env = (getenv("ELC_INCLUDE"));
    if (env != 0)
    {
        Pre_split_dirs(&dirs, env);
        return dirs;
    }
    char* gcc = Pre_gcc_dir();
    if (gcc != 0)
    {
        Dynarr_push_charp(&dirs, gcc);
    }
    Dynarr_push_charp(&dirs, "/usr/local/include");
    Dynarr_push_charp(&dirs, "/usr/include/x86_64-linux-gnu");
    Dynarr_push_charp(&dirs, "/usr/include");
    return dirs;
}

static void Pre_split_dirs(Dynarr_charp* dirs, char* text)
{
    String rest = String_from_c(text);
    while (rest.len > 0)
    {
        String dir = String_cut(&rest, ':');
        if (dir.len > 0)
        {
            Dynarr_push_charp(dirs, String_to_c(dir));
        }
    }
}

static char* Pre_gcc_dir(void)
{
    glob_t  found;
    char    *dir = 0;

    if (glob("/usr/lib/gcc/*/*/include", 0, 0, &found) == 0 && found.gl_pathc > 0)
    {
        dir = strdup(found.gl_pathv[found.gl_pathc - 1]);
    }

    globfree(&found);

    return dir;
}

int Pre_exists(char* path)
{
    return access(path, R_OK) == 0;
}

void Pre_flags(char* path)
{
    char* dir = Path_real(Path_dir(path));
    include_dirs.len = 0;
    Pre_clear_defines();
    for (;;)
    {
        char* text = File_read(Path_join(dir, String_from_c("compile_flags.txt")));
        if (text != 0)
        {
            Pre_add_flags(dir, String_from_c(text));
            return;
        }
        if (dir[0] == 0 || String_is(String_from_c(dir), "/"))
        {
            return;
        }
        dir = Path_dir(dir);
    }
}

static void Pre_add_flags(char* dir, String text)
{
    int next_is_dir = 0;
    int next_is_define = 0;
    while (text.len > 0)
    {
        String line = String_trim(String_cut(&text, '\n'));
        if (next_is_dir)
        {
            Pre_add_flag_dir(dir, line);
            next_is_dir = 0;
        }
        else if (next_is_define)
        {
            Pre_add_define(String_to_c(line));
            next_is_define = 0;
        }
        else if (String_is(line, "-I"))
        {
            next_is_dir = 1;
        }
        else if (String_is(line, "-D"))
        {
            next_is_define = 1;
        }
        else if (String_starts(line, String_from_c("-I")))
        {
            Pre_add_flag_dir(dir, String_sub(line, 2, line.len));
        }
        else if (String_starts(line, String_from_c("-D")))
        {
            Pre_add_define(String_to_c(String_sub(line, 2, line.len)));
        }
    }
}

static void Pre_add_flag_dir(char* dir, String name)
{
    if (String_starts(name, String_from_c("/")))
    {
        Pre_add_dir(String_to_c(name));
        return;
    }
    Pre_add_dir(Path_join(dir, name));
}

Pre Pre_new(void)
{
    Pre pre = (Pre){ .dirs = Pre_dirs(), };
    Pre_builtins(&pre);
    Pre_command_line(&pre);
    return pre;
}

int Pre_include_name(Pre* self, String name, char* from, int next)
{
    int quoted = name.data[0] == '"';
    String inner = (String){ .data = name.data + 1, .len = name.len - 2, };
    int start = next + 1;
    if (quoted && from != 0 && next < 0)
    {
        char* path = Path_join(from, inner);
        if (Pre_exists(path))
        {
            Pre_run_file(self, path, -1);
            return 1;
        }
    }
    for (int i = start; i < self->dirs.len; i++)
    {
        char* path = Path_join(self->dirs.data[i], inner);
        if (Pre_exists(path))
        {
            Pre_run_file(self, path, i);
            return 1;
        }
    }
    return 0;
}

static int Pre_file(Pre* self, char* path, int dir)
{
    for (int i = 0; i < self->files.len; i++)
    {
        if ((strcmp(self->files.data[i].path, path) == 0))
        {
            return i;
        }
    }
    char* text = File_read(path);
    if (text == 0)
    {
        text = "";
    }
    CFile file = (CFile){ .path = path, .dir = dir, .toks = CLex_all(text), };
    file.guard = Pre_guard(file.toks);
    Dynarr_push_CFile(&self->files, file);
    return self->files.len - 1;
}

static String Pre_guard(Dynarr_PTok toks)
{
    int i = 0;
    while (i < toks.len && toks.data[i].kind == PKind_Newline)
    {
        i++;
    }
    if (i + 6 < toks.len && String_is(toks.data[i].text, "#") && String_is(toks.data[i + 1].text, "ifndef") && String_is(toks.data[i + 4].text, "#") && String_is(toks.data[i + 5].text, "define") && String_eq(toks.data[i + 2].text, toks.data[i + 6].text))
    {
        return toks.data[i + 2].text;
    }
    return (String){ 0 };
}

static void Pre_run_file(Pre* self, char* path, int dir)
{
    int at = Pre_file(self, path, dir);
    if (self->depth > 200 || self->files.data[at].once > 1 || (self->files.data[at].guard.len > 0 && Pre_macro(self, self->files.data[at].guard) >= 0))
    {
        return;
    }
    if (self->files.data[at].once == 1)
    {
        self->files.data[at].once = 2;
    }
    self->depth++;
    Pre_run(self, at);
    self->depth--;
}

static int Pre_active(Dynarr_Cond conds)
{
    return conds.len == 0 || conds.data[conds.len - 1] == Cond_On;
}

static void Pre_run(Pre* self, int at)
{
    Dynarr_PTok toks = self->files.data[at].toks;
    Dynarr_PTok text = (Dynarr_PTok){ 0 };
    Dynarr_Cond conds = (Dynarr_Cond){ 0 };
    int start = 1;
    int i = 0;
    while (i < toks.len)
    {
        PTok tok = toks.data[i];
        if (tok.kind == PKind_Newline)
        {
            start = 1;
            i++;
            continue;
        }
        if (start && tok.kind == PKind_Punct && String_is(tok.text, "#"))
        {
            Dynarr_PTok line = (Dynarr_PTok){ 0 };
            Pre_flush(self, &text, self->files.data[at].path);
            for (i++; toks.data[i].kind != PKind_Newline; i++)
            {
                Dynarr_push_PTok(&line, toks.data[i]);
            }
            Pre_directive(self, at, line, &conds);
            continue;
        }
        start = 0;
        if (Pre_active(conds))
        {
            Dynarr_push_PTok(&text, tok);
        }
        i++;
    }
    Pre_flush(self, &text, self->files.data[at].path);
}

static Dynarr_PTok Pre_rest(Dynarr_PTok line, int start)
{
    Dynarr_PTok rest = (Dynarr_PTok){ 0 };
    for (int i = start; i < line.len; i++)
    {
        Dynarr_push_PTok(&rest, line.data[i]);
    }
    return rest;
}

static void Pre_directive(Pre* self, int at, Dynarr_PTok line, Dynarr_Cond* conds)
{
    if (line.len == 0)
    {
        return;
    }
    String name = line.data[0].text;
    int on = Pre_active(conds[0]);
    int top = conds->len - 1;
    if (String_is(name, "if") || String_is(name, "ifdef") || String_is(name, "ifndef"))
    {
        Cond state = Cond_Off;
        if (on)
        {
            state = Pre_test(self, name, line) ? Cond_On : Cond_Waiting;
        }
        Dynarr_push_Cond(conds, state);
        return;
    }
    if (String_is(name, "elif") && top >= 0)
    {
        if (conds->data[top] == Cond_On)
        {
            conds->data[top] = Cond_Done;
        }
        else if (conds->data[top] == Cond_Waiting && Pre_eval(self, Pre_rest(line, 1)))
        {
            conds->data[top] = Cond_On;
        }
        return;
    }
    if (String_is(name, "else") && top >= 0)
    {
        if (conds->data[top] == Cond_On)
        {
            conds->data[top] = Cond_Done;
        }
        else if (conds->data[top] == Cond_Waiting)
        {
            conds->data[top] = Cond_On;
        }
        return;
    }
    if (String_is(name, "endif") && top >= 0)
    {
        conds->len--;
        return;
    }
    if (!on)
    {
        return;
    }
    if (String_is(name, "define"))
    {
        Pre_define(self, Pre_rest(line, 1), self->files.data[at].path);
    }
    else if (String_is(name, "undef") && line.len > 1)
    {
        Pre_undef(self, line.data[1].text);
    }
    else if (String_is(name, "include") || String_is(name, "include_next"))
    {
        Pre_include_line(self, at, Pre_rest(line, 1), String_is(name, "include_next"));
    }
    else if (String_is(name, "pragma") && line.len > 1 && String_is(line.data[1].text, "once"))
    {
        self->files.data[at].once = 1;
    }
}

static int Pre_test(Pre* self, String name, Dynarr_PTok line)
{
    if (String_is(name, "if"))
    {
        return Pre_eval(self, Pre_rest(line, 1));
    }
    int defined = line.len > 1 && Pre_macro(self, line.data[1].text) >= 0;
    return String_is(name, "ifdef") ? defined : !defined;
}

static void Pre_include_line(Pre* self, int at, Dynarr_PTok line, int is_next)
{
    if (line.len > 0 && line.data[0].kind == PKind_Ident)
    {
        line = Pre_expand(self, line, (Dynarr_String){ 0 });
    }
    String name = Pre_header_name(line);
    if (name.len < 3)
    {
        return;
    }
    int next = -1;
    if (is_next)
    {
        next = self->files.data[at].dir;
    }
    Pre_include_name(self, name, Path_dir(self->files.data[at].path), next);
}

static String Pre_header_name(Dynarr_PTok line)
{
    Buf name = (Buf){ 0 };
    if (line.len == 0)
    {
        return (String){ 0 };
    }
    if (line.data[0].kind == PKind_Str)
    {
        return line.data[0].text;
    }
    for (int i = 0; i < line.len; i++)
    {
        Buf_add_str(&name, line.data[i].text);
        if (String_is(line.data[i].text, ">"))
        {
            break;
        }
    }
    return Buf_text(name);
}

static int Pre_is_noise(String word)
{
    return String_is(word, "extern") || String_is(word, "static") || String_is(word, "inline") || String_is(word, "__inline") || String_is(word, "__inline__") || String_is(word, "volatile") || String_is(word, "__volatile__") || String_is(word, "restrict") || String_is(word, "__restrict") || String_is(word, "__restrict__") || String_is(word, "__extension__") || String_is(word, "register") || String_is(word, "_Noreturn") || String_is(word, "_Nullable") || String_is(word, "_Nonnull");
}

static int Pre_is_wrapper(String word)
{
    return String_is(word, "__attribute__") || String_is(word, "__asm__") || String_is(word, "__asm") || String_is(word, "asm") || String_is(word, "__declspec");
}

static TokenKind Pre_token_kind(PTok tok)
{
    switch (tok.kind)
    {
        case PKind_Ident:
        return TokenKind_Ident;
        case PKind_Number:
        return Lexer_is_float(tok.text) ? TokenKind_FloatLit : TokenKind_IntLit;
        case PKind_Str:
        return TokenKind_StringLit;
        case PKind_Char:
        return TokenKind_CharLit;
        default:
        return TokenKind_Symbol;
    }
}

static void Pre_flush(Pre* self, Dynarr_PTok* text, char* file)
{
    Dynarr_PTok toks = Pre_expand(self, text[0], (Dynarr_String){ 0 });
    for (int i = 0; i < toks.len; i++)
    {
        PTok tok = toks.data[i];
        if (tok.kind == PKind_Ident && Pre_is_noise(tok.text))
        {
            continue;
        }
        if (tok.kind == PKind_Ident && Pre_is_wrapper(tok.text))
        {
            int depth = 0;
            for (i++; i < toks.len; i++)
            {
                if (String_is(toks.data[i].text, "("))
                {
                    depth++;
                }
                else if (String_is(toks.data[i].text, ")"))
                {
                    depth--;
                }
                if (depth == 0)
                {
                    break;
                }
            }
            continue;
        }
        CToken ctoken = (CToken){ .token = (Token){ .kind = Pre_token_kind(tok), .text = tok.text, .line = tok.line, }, .file = file, .line = tok.line, };
        Dynarr_push_CToken(&self->out, ctoken);
    }
    text->len = 0;
}

int Pre_macro(Pre* self, String name)
{
    Maybe_int at = HashMap_get_String_int(&self->names, name);
    if (at.kind == MaybeKind_Nothing || self->macros.data[at.value].gone)
    {
        return -1;
    }
    return at.value;
}

static void Pre_add(Pre* self, Macro macro)
{
    Dynarr_push_Macro(&self->macros, macro);
    HashMap_set_String_int(&self->names, macro.name, self->macros.len - 1);
}

void Pre_undef(Pre* self, String name)
{
    int i = Pre_macro(self, name);
    if (i >= 0)
    {
        self->macros.data[i].gone = 1;
    }
}

void Pre_define(Pre* self, Dynarr_PTok line, char* file)
{
    if (line.len == 0 || line.data[0].kind != PKind_Ident)
    {
        return;
    }
    Macro macro = (Macro){ .name = line.data[0].text, .file = file, .line = line.data[0].line, };
    int i = 1;
    if (line.len > 1 && String_is(line.data[1].text, "(") && line.data[1].text.data == macro.name.data + macro.name.len)
    {
        macro.has_params = 1;
        for (i = 2; i < line.len && !String_is(line.data[i].text, ")"); i++)
        {
            if (String_is(line.data[i].text, "..."))
            {
                macro.is_variadic = 1;
                Dynarr_push_String(&macro.params, String_from_c("__VA_ARGS__"));
            }
            else if (line.data[i].kind == PKind_Ident)
            {
                Dynarr_push_String(&macro.params, line.data[i].text);
            }
        }
        i++;
    }
    macro.body = Pre_rest(line, i);
    Pre_add(self, macro);
}

static void Pre_builtins(Pre* self)
{
    CFile file = (CFile){ .path = "<built-in>", .dir = -1, .toks = CLex_all(("#define __STDC__ 1\n"
            "#define __STDC_VERSION__ 199901L\n"
            "#define __STDC_HOSTED__ 1\n"
            "#define __x86_64__ 1\n"
            "#define __x86_64 1\n"
            "#define __amd64__ 1\n"
            "#define __linux__ 1\n"
            "#define __linux 1\n"
            "#define __unix__ 1\n"
            "#define __unix 1\n"
            "#define __ELF__ 1\n"
            "#define __LP64__ 1\n"
            "#define _LP64 1\n"
            "#define __CHAR_BIT__ 8\n"
            "#define __SIZEOF_SHORT__ 2\n"
            "#define __SIZEOF_INT__ 4\n"
            "#define __SIZEOF_LONG__ 8\n"
            "#define __SIZEOF_LONG_LONG__ 8\n"
            "#define __SIZEOF_POINTER__ 8\n"
            "#define __SIZEOF_FLOAT__ 4\n"
            "#define __SIZEOF_DOUBLE__ 8\n"
            "#define __SIZEOF_SIZE_T__ 8\n"
            "#define __SIZEOF_WCHAR_T__ 4\n"
            "#define __SIZE_TYPE__ long unsigned int\n"
            "#define __PTRDIFF_TYPE__ long int\n"
            "#define __WCHAR_TYPE__ int\n"
            "#define __WINT_TYPE__ unsigned int\n"
            "#define __INTMAX_TYPE__ long int\n"
            "#define __UINTMAX_TYPE__ long unsigned int\n"
            "#define __SCHAR_MAX__ 0x7f\n"
            "#define __SHRT_MAX__ 0x7fff\n"
            "#define __INT_MAX__ 0x7fffffff\n"
            "#define __LONG_MAX__ 0x7fffffffffffffffL\n"
            "#define __LONG_LONG_MAX__ 0x7fffffffffffffffLL\n"
            "#define __WCHAR_MAX__ 0x7fffffff\n"
            "#define __WCHAR_MIN__ (-__WCHAR_MAX__ - 1)\n"
            "#define __SIZE_MAX__ 0xffffffffffffffffUL\n"
            "#define __PTRDIFF_MAX__ 0x7fffffffffffffffL\n"
            "#define __ORDER_LITTLE_ENDIAN__ 1234\n"
            "#define __ORDER_BIG_ENDIAN__ 4321\n"
            "#define __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__\n")), };
    Dynarr_push_CFile(&self->files, file);
    Pre_run(self, self->files.len - 1);
}

void Pre_add_define(char* def)
{
    int i = 0;
    Buf_add(&command_defines, "#define ");
    while (def[i] != 0 && def[i] != '=')
    {
        Buf_add_char(&command_defines, def[i]);
        i++;
    }
    Buf_add_char(&command_defines, ' ');
    if (def[i] == '=')
    {
        Buf_add(&command_defines, def + i + 1);
    }
    else
    {
        Buf_add(&command_defines, "1");
    }
    Buf_add_char(&command_defines, '\n');
}

void Pre_clear_defines(void)
{
    Buf_clear(&command_defines);
}

static void Pre_command_line(Pre* self)
{
    if (command_defines.len == 0)
    {
        return;
    }
    CFile file = (CFile){ .path = "<command line>", .dir = -1, .toks = CLex_all(String_to_c(Buf_text(command_defines))), };
    Dynarr_push_CFile(&self->files, file);
    Pre_run(self, self->files.len - 1);
}

static int Pre_has(Dynarr_String names, String name)
{
    for (int i = 0; i < names.len; i++)
    {
        if (String_eq(names.data[i], name))
        {
            return 1;
        }
    }
    return 0;
}

static Dynarr_String Pre_with(Dynarr_String names, String name)
{
    Dynarr_String more = (Dynarr_String){ 0 };
    for (int i = 0; i < names.len; i++)
    {
        Dynarr_push_String(&more, names.data[i]);
    }
    Dynarr_push_String(&more, name);
    return more;
}

Dynarr_PTok Pre_expand(Pre* self, Dynarr_PTok toks, Dynarr_String active)
{
    Dynarr_PTok out = (Dynarr_PTok){ 0 };
    int i = 0;
    while (i < toks.len)
    {
        PTok tok = toks.data[i];
        int at = -1;
        if (tok.kind == PKind_Ident && !tok.painted)
        {
            at = Pre_macro(self, tok.text);
        }
        if (at >= 0 && Pre_has(active, tok.text))
        {
            tok.painted = 1;
            at = -1;
        }
        if (at < 0)
        {
            Dynarr_push_PTok(&out, tok);
            i++;
            continue;
        }
        Macro macro = self->macros.data[at];
        Dynarr_PTok body = (Dynarr_PTok){ 0 };
        if (!macro.has_params)
        {
            body = Pre_at_line(macro.body, tok.line);
            i++;
        }
        else if (i + 1 < toks.len && String_is(toks.data[i + 1].text, "("))
        {
            Dynarr_Dynarr_PTok args = (Dynarr_Dynarr_PTok){ 0 };
            i = Pre_args(toks, i + 1, &args);
            body = Pre_at_line(Pre_subst(self, macro, args, active), tok.line);
        }
        else
        {
            Dynarr_push_PTok(&out, tok);
            i++;
            continue;
        }
        Dynarr_PTok done = Pre_expand(self, body, Pre_with(active, macro.name));
        for (int k = 0; k < done.len; k++)
        {
            Dynarr_push_PTok(&out, done.data[k]);
        }
    }
    return out;
}

static Dynarr_PTok Pre_at_line(Dynarr_PTok body, int line)
{
    Dynarr_PTok out = (Dynarr_PTok){ 0 };
    for (int i = 0; i < body.len; i++)
    {
        PTok tok = body.data[i];
        tok.line = line;
        Dynarr_push_PTok(&out, tok);
    }
    return out;
}

static int Pre_args(Dynarr_PTok toks, int open, Dynarr_Dynarr_PTok* args)
{
    Dynarr_PTok arg = (Dynarr_PTok){ 0 };
    int depth = 0;
    int i = open + 1;
    for (; i < toks.len; i++)
    {
        String text = toks.data[i].text;
        if (depth == 0 && (String_is(text, ",") || String_is(text, ")")))
        {
            Dynarr_push_Dynarr_PTok(args, arg);
            arg = (Dynarr_PTok){ 0 };
            if (String_is(text, ")"))
            {
                return i + 1;
            }
            continue;
        }
        if (String_is(text, "("))
        {
            depth++;
        }
        else if (String_is(text, ")"))
        {
            depth--;
        }
        Dynarr_push_PTok(&arg, toks.data[i]);
    }
    return i;
}

static int Pre_param(Macro macro, String name)
{
    for (int i = 0; i < macro.params.len; i++)
    {
        if (String_eq(macro.params.data[i], name))
        {
            return i;
        }
    }
    return -1;
}

static Dynarr_PTok Pre_arg(Macro macro, Dynarr_Dynarr_PTok args, int param)
{
    Dynarr_PTok arg = (Dynarr_PTok){ 0 };
    if (param >= args.len)
    {
        return arg;
    }
    if (!(macro.is_variadic && param == macro.params.len - 1))
    {
        return args.data[param];
    }
    for (int i = param; i < args.len; i++)
    {
        if (i > param)
        {
            PTok comma = CLex_make(String_from_c(","), 0);
            Dynarr_push_PTok(&arg, comma);
        }
        for (int k = 0; k < args.data[i].len; k++)
        {
            Dynarr_push_PTok(&arg, args.data[i].data[k]);
        }
    }
    return arg;
}

static Dynarr_PTok Pre_subst(Pre* self, Macro macro, Dynarr_Dynarr_PTok args, Dynarr_String active)
{
    Dynarr_PTok out = (Dynarr_PTok){ 0 };
    Dynarr_PTok body = macro.body;
    for (int i = 0; i < body.len; i++)
    {
        PTok tok = body.data[i];
        int param = Pre_param(macro, tok.text);
        if (String_is(tok.text, "##") && out.len > 0 && String_is(out.data[out.len - 1].text, ",") && i + 1 < body.len && macro.is_variadic && Pre_param(macro, body.data[i + 1].text) == macro.params.len - 1)
        {
            Dynarr_PTok rest = Pre_arg(macro, args, macro.params.len - 1);
            if (rest.len == 0)
            {
                Dynarr_pop_PTok(&out);
            }
            rest = Pre_expand(self, rest, active);
            Dynarr_extend_PTok(&out, Dynarr_slice_PTok(&rest));
            i++;
            continue;
        }
        if (String_is(tok.text, "#") && i + 1 < body.len && Pre_param(macro, body.data[i + 1].text) >= 0)
        {
            Dynarr_push_PTok(&out, Pre_stringify(Pre_arg(macro, args, Pre_param(macro, body.data[i + 1].text))));
            i++;
            continue;
        }
        if (param < 0 || tok.kind != PKind_Ident)
        {
            Dynarr_push_PTok(&out, tok);
            continue;
        }
        int pasted = (i > 0 && String_is(body.data[i - 1].text, "##")) || (i + 1 < body.len && String_is(body.data[i + 1].text, "##"));
        Dynarr_PTok arg = Pre_arg(macro, args, param);
        if (!pasted)
        {
            arg = Pre_expand(self, arg, active);
        }
        for (int k = 0; k < arg.len; k++)
        {
            Dynarr_push_PTok(&out, arg.data[k]);
        }
    }
    return Pre_paste(out);
}

static Dynarr_PTok Pre_paste(Dynarr_PTok toks)
{
    Dynarr_PTok out = (Dynarr_PTok){ 0 };
    for (int i = 0; i < toks.len; i++)
    {
        if (String_is(toks.data[i].text, "##") && out.len > 0 && i + 1 < toks.len)
        {
            PTok left = out.data[out.len - 1];
            Buf text = (Buf){ 0 };
            Buf_add_str(&text, left.text);
            Buf_add_str(&text, toks.data[i + 1].text);
            out.data[out.len - 1] = CLex_make(Buf_text(text), left.line);
            i++;
            continue;
        }
        if (!String_is(toks.data[i].text, "##"))
        {
            Dynarr_push_PTok(&out, toks.data[i]);
        }
    }
    return out;
}

static PTok Pre_stringify(Dynarr_PTok toks)
{
    Buf text = (Buf){ 0 };
    Buf_add(&text, "\"");
    for (int i = 0; i < toks.len; i++)
    {
        if (i > 0)
        {
            Buf_add(&text, " ");
        }
        for (int k = 0; k < toks.data[i].text.len; k++)
        {
            char c = toks.data[i].text.data[k];
            if (c == '"' || c == '\\')
            {
                Buf_add_char(&text, '\\');
            }
            Buf_add_char(&text, c);
        }
    }
    Buf_add(&text, "\"");
    return (PTok){ .kind = PKind_Str, .text = Buf_text(text), };
}

int Pre_eval(Pre* self, Dynarr_PTok line)
{
    Dynarr_PTok toks = (Dynarr_PTok){ 0 };
    int at = 0;
    for (int i = 0; i < line.len; i++)
    {
        String text = line.data[i].text;
        if (String_is(text, "defined"))
        {
            int paren = i + 1 < line.len && String_is(line.data[i + 1].text, "(");
            int name = i + 1 + paren;
            if (name < line.len)
            {
                Dynarr_push_PTok(&toks, Pre_number(Pre_macro(self, line.data[name].text) >= 0));
            }
            i = name + paren;
        }
        else if (String_is(text, "__has_include") || String_is(text, "__has_include_next"))
        {
            Dynarr_PTok inner = (Dynarr_PTok){ 0 };
            int k = i + 2;
            for (; k < line.len && !String_is(line.data[k].text, ")"); k++)
            {
                Dynarr_push_PTok(&inner, line.data[k]);
            }
            Dynarr_push_PTok(&toks, Pre_number(Pre_found(self, Pre_header_name(inner))));
            i = k;
        }
        else
        {
            Dynarr_push_PTok(&toks, line.data[i]);
        }
    }
    toks = Pre_expand(self, toks, (Dynarr_String){ 0 });
    return If_cond(toks, &at) != 0;
}

static int Pre_found(Pre* self, String name)
{
    String inner = (String){ .data = name.data + 1, .len = name.len - 2, };
    for (int i = 0; i < self->dirs.len && name.len > 2; i++)
    {
        if (Pre_exists(Path_join(self->dirs.data[i], inner)))
        {
            return 1;
        }
    }
    return 0;
}

static PTok Pre_number(int value)
{
    return (PTok){ .kind = PKind_Number, .text = String_from_c(value ? "1" : "0"), };
}

static int If_is(Dynarr_PTok toks, int at, char* text)
{
    return at < toks.len && toks.data[at].kind == PKind_Punct && String_is(toks.data[at].text, text);
}

long If_cond(Dynarr_PTok toks, int* at)
{
    long value = If_binary(toks, at, 1);
    if (!If_is(toks, at[0], "?"))
    {
        return value;
    }
    at[0]++;
    long yes = If_cond(toks, at);
    at[0]++;
    long no = If_cond(toks, at);
    return value ? yes : no;
}

static int If_precedence(String op)
{
    char* ops[10] = { "||", "&&", "|", "^", "&", "== !=", "< > <= >=", "<< >>", "+ -", "* / %", };
    for (int i = 0; i < 10; i++)
    {
        if (String_is_any(op, ops[i]))
        {
            return i + 1;
        }
    }
    return 0;
}

static long If_binary(Dynarr_PTok toks, int* at, int min)
{
    long lhs = If_unary(toks, at);
    while (at[0] < toks.len && toks.data[at[0]].kind == PKind_Punct && If_precedence(toks.data[at[0]].text) >= min)
    {
        String op = toks.data[at[0]].text;
        int level = If_precedence(op);
        at[0]++;
        long rhs = If_binary(toks, at, level + 1);
        lhs = If_apply(op, lhs, rhs);
    }
    return lhs;
}

static long If_apply(String op, long a, long b)
{
    char *o = String_to_c(op);

    if (!strcmp(o, "||")) return a || b;
    if (!strcmp(o, "&&")) return a && b;
    if (!strcmp(o, "|")) return a | b;
    if (!strcmp(o, "^")) return a ^ b;
    if (!strcmp(o, "&")) return a & b;
    if (!strcmp(o, "==")) return a == b;
    if (!strcmp(o, "!=")) return a != b;
    if (!strcmp(o, "<")) return a < b;
    if (!strcmp(o, ">")) return a > b;
    if (!strcmp(o, "<=")) return a <= b;
    if (!strcmp(o, ">=")) return a >= b;
    if (!strcmp(o, "<<")) return a << b;
    if (!strcmp(o, ">>")) return a >> b;
    if (!strcmp(o, "+")) return a + b;
    if (!strcmp(o, "-")) return a - b;
    if (!strcmp(o, "*")) return a * b;
    if (!strcmp(o, "/")) return b ? a / b : 0;
    if (!strcmp(o, "%")) return b ? a % b : 0;

    return 0;
}

static long If_unary(Dynarr_PTok toks, int* at)
{
    if (at[0] >= toks.len)
    {
        return 0;
    }
    PTok tok = toks.data[at[0]];
    at[0]++;
    if (tok.kind == PKind_Number)
    {
        return If_number(tok.text);
    }
    if (tok.kind == PKind_Char)
    {
        return If_char_value(tok.text);
    }
    if (tok.kind != PKind_Punct)
    {
        return 0;
    }
    if (String_is(tok.text, "("))
    {
        long value = If_cond(toks, at);
        at[0]++;
        return value;
    }
    long value = If_unary(toks, at);
    if (String_is(tok.text, "!"))
    {
        return !value;
    }
    if (String_is(tok.text, "~"))
    {
        return (~value);
    }
    if (String_is(tok.text, "-"))
    {
        return -value;
    }
    return value;
}

static long If_number(String text)
{
    return (long)strtoull(String_to_c(text), 0, 0);
}

static long If_char_value(String text)
{
    if (text.len < 3)
    {
        return 0;
    }

    if (text.data[1] != '\\')
    {
        return (unsigned char)text.data[1];
    }

    switch (text.data[2])
    {
        case 'n': return '\n';
        case 't': return '\t';
        case 'r': return '\r';
        case '0': return 0;
        default: return (unsigned char)text.data[2];
    }
}

String CReader_text(CReader* self, int i)
{
    return self->tokens.data[i].token.text;
}

int CReader_is(CReader* self, int i, char* text)
{
    if (i < 0 || i >= self->tokens.len)
    {
        return 0;
    }
    Token token = self->tokens.data[i].token;
    return token.kind != TokenKind_StringLit && token.kind != TokenKind_CharLit && String_is(token.text, text);
}

int CReader_is_ident(CReader* self, int i)
{
    return i >= 0 && i < self->tokens.len && self->tokens.data[i].token.kind == TokenKind_Ident;
}

static int CReader_is_open(CReader* self, int i)
{
    return CReader_is(self, i, "(") || CReader_is(self, i, "[") || CReader_is(self, i, "{");
}

static int CReader_is_close(CReader* self, int i)
{
    return CReader_is(self, i, ")") || CReader_is(self, i, "]") || CReader_is(self, i, "}");
}

int CReader_find_at(CReader* self, int start, int end, char* text)
{
    int depth = 0;
    for (int i = start; i < end; i++)
    {
        if (depth == 0 && CReader_is(self, i, text))
        {
            return i;
        }
        if (CReader_is_open(self, i))
        {
            depth++;
        }
        else if (CReader_is_close(self, i))
        {
            depth--;
        }
    }
    return -1;
}

int CReader_closing(CReader* self, int open)
{
    int depth = 0;
    for (int i = open; i < self->tokens.len; i++)
    {
        if (CReader_is_open(self, i))
        {
            depth++;
        }
        else if (CReader_is_close(self, i))
        {
            depth--;
        }
        if (depth == 0)
        {
            return i;
        }
    }
    return self->tokens.len;
}

void CReader_read(CReader* self)
{
    int start = 0;
    for (int i = 0; i < self->tokens.len; i++)
    {
        if (CReader_is(self, i, "{") && CReader_is(self, i - 1, ")"))
        {
            i = CReader_closing(self, i);
            CReader_decl(self, start, i);
            start = i + 1;
        }
        else if (CReader_is_open(self, i))
        {
            i = CReader_closing(self, i);
        }
        else if (CReader_is(self, i, ";"))
        {
            CReader_decl(self, start, i);
            start = i + 1;
        }
    }
}

static int C_is_number_word(String word)
{
    return String_is(word, "int") || String_is(word, "char") || String_is(word, "short") || String_is(word, "long") || String_is(word, "signed") || String_is(word, "unsigned") || String_is(word, "float") || String_is(word, "double") || String_is(word, "void") || String_is(word, "_Bool");
}

static int C_is_tag_word(String word)
{
    return String_is(word, "struct") || String_is(word, "union") || String_is(word, "enum");
}

String CReader_tag(CReader* self, int keyword)
{
    Buf name = (Buf){ 0 };
    Buf_add_str(&name, CReader_text(self, keyword));
    Buf_add(&name, " ");
    Buf_add_str(&name, CReader_text(self, keyword + 1));
    if (CReader_find(self, DeclKind_Struct, Buf_text(name)) >= 0)
    {
        return Buf_text(name);
    }
    Decl decl = (Decl){ .kind = DeclKind_Struct, .name = Buf_text(name), .is_union = CReader_is(self, keyword, "union"), .file = self->tokens.data[keyword + 1].file, .line = self->tokens.data[keyword + 1].line, };
    CReader_add(self, decl);
    return decl.name;
}

Type CReader_type(CReader* self, int start, int end)
{
    Type type = Type_named("int");
    Buf number = (Buf){ 0 };
    String name = (String){ 0 };
    for (int i = start; i < end; i++)
    {
        String word = CReader_text(self, i);
        if (String_is(word, "const") || String_is(word, "__const"))
        {
            type.is_const = type.is_const || type.is_ptr == 0;
        }
        else if (CReader_is(self, i, "*") || CReader_is(self, i, "["))
        {
            type.is_ptr++;
            i = CReader_closing(self, i);
        }
        else if (String_is(word, "enum") && CReader_is_ident(self, i + 1))
        {
            i++;
        }
        else if (C_is_tag_word(word) && CReader_is_ident(self, i + 1))
        {
            name = CReader_tag(self, i);
            i++;
        }
        else if (C_is_number_word(word))
        {
            if (number.len > 0)
            {
                Buf_add(&number, " ");
            }
            Buf_add_str(&number, word);
        }
        else if (CReader_is_ident(self, i))
        {
            name = word;
        }
    }
    if (name.len > 0)
    {
        type.name = name;
    }
    else if (number.len > 0 && !String_is(Buf_text(number), "_Bool"))
    {
        type.name = Buf_text(number);
    }
    return type;
}

int CReader_name_at(CReader* self, int start, int end)
{
    int name = -1;
    for (int i = start; i < end && !CReader_is(self, i, "["); i++)
    {
        if (CReader_is_ident(self, i) && !CReader_is(self, i, "const") && !CReader_is(self, i, "__const"))
        {
            name = i;
        }
    }
    return name;
}

void CReader_decl(CReader* self, int start, int end)
{
    if (start >= end)
    {
        return;
    }
    if (CReader_is(self, start, "typedef"))
    {
        CReader_typedef(self, start + 1, end);
        return;
    }
    int open = CReader_find_at(self, start, end, "{");
    int paren = CReader_find_at(self, start, end, "(");
    if (open >= 0 && (paren < 0 || open < paren))
    {
        CReader_body(self, start, end);
    }
    else if (paren > start && CReader_is_ident(self, paren - 1))
    {
        CReader_func(self, start, paren);
    }
    else if (paren < 0)
    {
        CReader_var(self, start, end);
    }
}

int CReader_body(CReader* self, int start, int end)
{
    int open = CReader_find_at(self, start, end, "{");
    int close = CReader_closing(self, open);
    if (CReader_is(self, start, "enum"))
    {
        CReader_members(self, open, close);
        return -1;
    }
    if (!CReader_is_ident(self, start + 1) || open != start + 2)
    {
        return -1;
    }
    int index = CReader_find(self, DeclKind_Struct, CReader_tag(self, start));
    CReader_fields(self, open + 1, close, index);
    return index;
}

void CReader_members(CReader* self, int open, int close)
{
    int want = 1;
    for (int i = open + 1; i < close; i++)
    {
        if (want && CReader_is_ident(self, i))
        {
            CReader_global(self, i, Type_named("int"));
            want = 0;
        }
        if (CReader_is(self, i, ","))
        {
            want = 1;
        }
    }
}

void CReader_global(CReader* self, int name, Type type)
{
    Decl decl = (Decl){ .kind = DeclKind_Var, .name = CReader_text(self, name), .type = Mem_box_Type(type), .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    CReader_add(self, decl);
}

static void CReader_var(CReader* self, int start, int end)
{
    int name = CReader_name_at(self, start, end);
    if (C_is_tag_word(CReader_text(self, start)) && end - start == 2)
    {
        CReader_type(self, start, end);
        return;
    }
    Dynarr_int commas = CReader_commas(self, start, end);
    if (commas.len > 0)
    {
        Dynarr_CDeclarator names = CReader_names(self, start, end, commas);
        for (int i = 0; i < names.len; i++)
        {
            CReader_global(self, names.data[i].at, names.data[i].type);
        }
        return;
    }
    if (name <= start)
    {
        return;
    }
    Type type = CReader_type(self, start, name);
    if (CReader_find_at(self, name, end, "[") >= 0)
    {
        type.is_ptr++;
    }
    CReader_global(self, name, type);
}

void CReader_fields(CReader* self, int start, int end, int index)
{
    int i = start;
    while (i < end)
    {
        int stop = CReader_field_end(self, i, end);
        if (stop < 0)
        {
            return;
        }
        if (CReader_find_at(self, i, stop, "{") >= 0)
        {
            CReader_nested(self, i, stop, index);
        }
        else
        {
            CReader_field(self, i, stop, index);
        }
        i = stop + 1;
    }
}

static int CReader_field_end(CReader* self, int start, int end)
{
    for (int i = start; i < end; i++)
    {
        if (CReader_is(self, i, "{"))
        {
            i = CReader_closing(self, i);
        }
        else if (CReader_is(self, i, ";"))
        {
            return i;
        }
    }
    return -1;
}

static void CReader_nested(CReader* self, int start, int end, int index)
{
    int open = CReader_find_at(self, start, end, "{");
    int close = CReader_closing(self, open);
    if (!C_is_tag_word(CReader_text(self, start)) || close < 0 || close >= end)
    {
        return;
    }
    Field field = (Field){ .line = self->tokens.data[open].line, };
    if (close + 1 == end)
    {
        Buf anon = (Buf){ 0 };
        Buf_add(&anon, "anon_");
        Buf_add_int(&anon, self->decls.data[index].fields.len);
        field.name = Buf_text(anon);
        field.is_anon = 1;
    }
    else if (close + 2 == end && CReader_is_ident(self, close + 1))
    {
        field.name = CReader_text(self, close + 1);
    }
    else
    {
        return;
    }
    Buf name = (Buf){ 0 };
    Buf_add_str(&name, self->decls.data[index].name);
    Buf_add(&name, "_");
    Buf_add_str(&name, field.name);
    Decl inner = (Decl){ .kind = DeclKind_Struct, .name = Buf_text(name), .is_union = CReader_is(self, start, "union"), .file = self->tokens.data[open].file, .line = field.line, };
    CReader_add(self, inner);
    int inner_index = self->decls.len - 1;
    CReader_fields(self, open + 1, close, inner_index);
    field.type = (Type){ .name = inner.name, };
    Dynarr_push_Field(&self->decls.data[index].fields, field);
}

static void CReader_field(CReader* self, int start, int end, int index)
{
    Dynarr_int commas = CReader_commas(self, start, end);
    if (commas.len > 0 && CReader_find_at(self, start, end, ":") < 0)
    {
        Dynarr_CDeclarator names = CReader_names(self, start, end, commas);
        for (int i = 0; i < names.len; i++)
        {
            Field field = (Field){ .type = names.data[i].type, .name = CReader_text(self, names.data[i].at), .line = self->tokens.data[names.data[i].at].line, };
            Dynarr_push_Field(&self->decls.data[index].fields, field);
        }
        return;
    }
    int name = -1;
    Maybe_Type func = CReader_func_ptr(self, start, end, &name);
    if (func.kind == MaybeKind_Just && name >= 0)
    {
        Field field = (Field){ .type = func.value, .name = CReader_text(self, name), .line = self->tokens.data[name].line, };
        Dynarr_push_Field(&self->decls.data[index].fields, field);
        return;
    }
    name = CReader_name_at(self, start, end);
    if (name <= start || CReader_find_at(self, start, end, ":") >= 0 || CReader_find_at(self, start, end, "(") >= 0 || CReader_find_at(self, start, end, ",") >= 0)
    {
        return;
    }
    Field field = (Field){ .type = CReader_type(self, start, name), .name = CReader_text(self, name), .line = self->tokens.data[name].line, };
    if (CReader_find_at(self, name, end, "[") >= 0)
    {
        field.type.is_ptr++;
    }
    Dynarr_push_Field(&self->decls.data[index].fields, field);
}

Dynarr_int CReader_commas(CReader* self, int start, int end)
{
    Dynarr_int out = (Dynarr_int){ 0 };
    for (int i = start; i < end; i++)
    {
        if (CReader_is_open(self, i))
        {
            i = CReader_closing(self, i);
        }
        else if (CReader_is(self, i, ","))
        {
            Dynarr_push_int(&out, i);
        }
    }
    return out;
}

Dynarr_CDeclarator CReader_names(CReader* self, int start, int end, Dynarr_int commas)
{
    Dynarr_CDeclarator out = (Dynarr_CDeclarator){ 0 };
    int base = CReader_name_at(self, start, commas.data[0]);
    for (int i = start; i < commas.data[0]; i++)
    {
        if (CReader_is(self, i, "*") || CReader_is(self, i, "("))
        {
            base = i;
            break;
        }
    }
    if (base <= start)
    {
        return out;
    }
    for (int k = 0; k <= commas.len; k++)
    {
        int from = k == 0 ? base : commas.data[k - 1] + 1;
        int to = k < commas.len ? commas.data[k] : end;
        int name = CReader_name_at(self, from, to);
        if (name < from || CReader_find_at(self, from, to, "(") >= 0)
        {
            continue;
        }
        Type type = CReader_type(self, start, base);
        for (int i = from; i < name; i++)
        {
            if (CReader_is(self, i, "*"))
            {
                type.is_ptr++;
            }
        }
        if (CReader_find_at(self, name, to, "[") >= 0)
        {
            type.is_ptr++;
        }
        Dynarr_push_CDeclarator(&out, (CDeclarator){ .at = name, .type = type, });
    }
    return out;
}

void CReader_func(CReader* self, int start, int paren)
{
    int name = paren - 1;
    int close = CReader_closing(self, paren);
    Decl decl = (Decl){ .kind = DeclKind_Func, .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    Dynarr_push_String(&decl.path, CReader_text(self, name));
    Type ret = CReader_type(self, start, name);
    if (!String_is(ret.name, "void") || ret.is_ptr > 0)
    {
        decl.type = Mem_box_Type(ret);
    }
    CReader_params(self, paren + 1, close, &decl);
    CReader_add(self, decl);
}

static void CReader_params(CReader* self, int start, int end, Decl* decl)
{
    int i = start;
    while (i < end)
    {
        int stop = CReader_find_at(self, i, end, ",");
        if (stop < 0)
        {
            stop = end;
        }
        CReader_param(self, i, stop, decl);
        i = stop + 1;
    }
}

static void CReader_param(CReader* self, int start, int end, Decl* decl)
{
    if (start >= end)
    {
        return;
    }
    if (CReader_is(self, start, "..."))
    {
        decl->is_variadic = 1;
        return;
    }
    if (end - start == 1 && CReader_is(self, start, "void"))
    {
        return;
    }
    int name = -1;
    Field param = (Field){ .name = String_from_c("arg"), .type = CReader_param_type(self, start, end, &name), .line = decl->line, };
    if (name >= 0)
    {
        param.name = CReader_text(self, name);
    }
    Dynarr_push_Field(&decl->fields, param);
}

Type CReader_param_type(CReader* self, int start, int end, int* name)
{
    Maybe_Type func = CReader_func_ptr(self, start, end, name);
    if (func.kind == MaybeKind_Just)
    {
        return func.value;
    }
    int at = CReader_name_at(self, start, end);
    if (at > start && at == end - 1 && !C_is_number_word(CReader_text(self, at)))
    {
        name[0] = at;
        return CReader_type(self, start, at);
    }
    if (at > start && CReader_is(self, at + 1, "["))
    {
        Type type = CReader_type(self, start, at);
        name[0] = at;
        type.is_ptr++;
        return type;
    }
    return CReader_type(self, start, end);
}

Maybe_Type CReader_func_ptr(CReader* self, int start, int end, int* name)
{
    int open = CReader_find_at(self, start, end, "(");
    if (open < 0 || !CReader_is(self, open + 1, "*"))
    {
        return Maybe_nothing_Type();
    }
    int close = CReader_closing(self, open);
    int params = close + 1;
    if (!CReader_is(self, params, "("))
    {
        return Maybe_nothing_Type();
    }
    Type type = Type_named("func");
    int last = CReader_closing(self, params);
    int i = params + 1;
    Dynarr_push_Type(&type.args, CReader_type(self, start, open));
    name[0] = CReader_name_at(self, open + 1, close);
    for (int k = open + 2; k < close && CReader_is(self, k, "*"); k++)
    {
        type.is_ptr++;
    }
    while (i < last)
    {
        int stop = CReader_find_at(self, i, last, ",");
        int inner = -1;
        if (stop < 0)
        {
            stop = last;
        }
        if (stop > i && !CReader_is(self, i, "...") && !(stop - i == 1 && CReader_is(self, i, "void")))
        {
            Dynarr_push_Type(&type.args, CReader_param_type(self, i, stop, &inner));
        }
        i = stop + 1;
    }
    return Maybe_just_Type(type);
}

void CReader_alias(CReader* self, int name, Type type)
{
    Decl decl = (Decl){ .kind = DeclKind_Alias, .name = CReader_text(self, name), .type = Mem_box_Type(type), .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    CReader_add(self, decl);
}

void CReader_typedef(CReader* self, int start, int end)
{
    int open = CReader_find_at(self, start, end, "{");
    int paren = CReader_find_at(self, start, end, "(");
    int after = start;
    if (paren >= 0 && (open < 0 || paren < open))
    {
        int inner = -1;
        Maybe_Type func = CReader_func_ptr(self, start, end, &inner);
        if (func.kind == MaybeKind_Just && inner >= 0)
        {
            CReader_alias(self, inner, func.value);
        }
        return;
    }
    if (open >= 0)
    {
        after = CReader_closing(self, open) + 1;
    }
    int name = CReader_name_at(self, after, end);
    if (name < after || CReader_find_at(self, after, end, ",") >= 0)
    {
        return;
    }
    if (CReader_is(self, start, "enum") && open >= 0)
    {
        CReader_members(self, open, CReader_closing(self, open));
    }
    if ((CReader_is(self, start, "struct") || CReader_is(self, start, "union")) && open >= 0)
    {
        CReader_typedef_body(self, start, open, name);
    }
    else
    {
        CReader_alias(self, name, CReader_type(self, start, name));
    }
}

static void CReader_typedef_body(CReader* self, int start, int open, int name)
{
    int tag = CReader_body(self, start, CReader_closing(self, open) + 1);
    if (tag >= 0)
    {
        Type type = (Type){ .name = self->decls.data[tag].name, };
        CReader_alias(self, name, type);
        return;
    }
    Decl decl = (Decl){ .kind = DeclKind_Struct, .name = CReader_text(self, name), .is_union = CReader_is(self, start, "union"), .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    CReader_add(self, decl);
    CReader_fields(self, open + 1, CReader_closing(self, open), self->decls.len - 1);
}

static Maybe_Type C_macro_type(Dynarr_PTok body)
{
    Type type = Type_named("int");
    int numbers = 0;
    int floats = 0;
    int strings = 0;
    int voids = 0;
    for (int i = 0; i < body.len; i++)
    {
        PTok tok = body.data[i];
        if (tok.kind == PKind_Number || tok.kind == PKind_Char)
        {
            numbers++;
            floats += tok.kind == PKind_Number && Lexer_is_float(tok.text);
        }
        else if (tok.kind == PKind_Str)
        {
            strings++;
        }
        else if (String_is(tok.text, "void"))
        {
            voids++;
        }
        else if (tok.kind == PKind_Ident)
        {
            return Maybe_nothing_Type();
        }
    }
    if (strings > 0)
    {
        type = Type_named("char");
    }
    else if (voids > 0)
    {
        type = Type_named("void");
    }
    else if (numbers == 0)
    {
        return Maybe_nothing_Type();
    }
    else if (floats > 0)
    {
        type = Type_named("double");
    }
    if (strings > 0 || voids > 0)
    {
        type.is_ptr = 1;
    }
    return Maybe_just_Type(type);
}

static Dynarr_String C_params(Macro macro)
{
    Dynarr_String params = (Dynarr_String){ 0 };
    for (int i = 0; i < macro.params.len; i++)
    {
        if (!String_is(macro.params.data[i], "__VA_ARGS__"))
        {
            Dynarr_push_String(&params, macro.params.data[i]);
        }
    }
    return params;
}

void CReader_macros(CReader* self, Pre* pre)
{
    for (int i = 0; i < pre->macros.len; i++)
    {
        Macro macro = pre->macros.data[i];
        if (Pre_macro(pre, macro.name) != i || macro.name.data[0] == '_' || String_is(String_from_c(macro.file), "<built-in>") || CReader_find(self, DeclKind_Var, macro.name) >= 0)
        {
            continue;
        }
        Decl decl = (Decl){ .kind = DeclKind_Macro, .name = macro.name, .has_params = macro.has_params, .is_variadic = macro.is_variadic, .names = C_params(macro), .file = macro.file, .line = macro.line, };
        Maybe_Type type = C_macro_type(macro.body);
        if (!macro.has_params && type.kind == MaybeKind_Just)
        {
            decl.kind = DeclKind_Var;
            decl.type = Mem_box_Type(type.value);
            decl.is_macro = 1;
        }
        CReader_add(self, decl);
    }
}

void CReader_macro_fields(CReader* self, Pre* pre)
{
    for (int i = 0; i < pre->macros.len; i++)
    {
        Macro macro = pre->macros.data[i];
        if (macro.gone || macro.has_params || !CReader_is_path(macro.body))
        {
            continue;
        }
        for (int d = 0; d < self->decls.len; d++)
        {
            if (self->decls.data[d].kind != DeclKind_Struct || CReader_field_type(&self->decls.data[d], macro.name).kind == MaybeKind_Just)
            {
                continue;
            }
            Maybe_Type type = CReader_path_type(self, d, macro.body);
            if (type.kind == MaybeKind_Nothing)
            {
                continue;
            }
            Field field = (Field){ .type = type.value, .name = macro.name, .line = macro.line, };
            Dynarr_push_Field(&self->decls.data[d].fields, field);
        }
    }
}

static int CReader_is_path(Dynarr_PTok body)
{
    if (body.len < 3 || body.len % 2 == 0)
    {
        return 0;
    }
    for (int i = 0; i < body.len; i++)
    {
        int want_name = i % 2 == 0;
        if (want_name && body.data[i].kind != PKind_Ident)
        {
            return 0;
        }
        if (!want_name && !String_is(body.data[i].text, "."))
        {
            return 0;
        }
    }
    return 1;
}

static Maybe_Type CReader_path_type(CReader* self, int index, Dynarr_PTok path)
{
    Maybe_Type type = Maybe_nothing_Type();
    for (int i = 0; i < path.len; i += 2)
    {
        if (index < 0)
        {
            return Maybe_nothing_Type();
        }
        type = CReader_field_type(&self->decls.data[index], path.data[i].text);
        if (type.kind == MaybeKind_Nothing)
        {
            return type;
        }
        index = CReader_find(self, DeclKind_Struct, type.value.name);
    }
    return type;
}

static Maybe_Type CReader_field_type(Decl* decl, String name)
{
    for (int i = 0; i < decl->fields.len; i++)
    {
        if (String_eq(decl->fields.data[i].name, name))
        {
            return Maybe_just_Type(decl->fields.data[i].type);
        }
    }
    return Maybe_nothing_Type();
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

static void Dynarr_push_String(Dynarr_String* self, String value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(String) * self->cap, sizeof(String) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Diag) * self->cap, sizeof(Diag) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_Decl(Dynarr_Decl* self, Decl value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Decl) * self->cap, sizeof(Decl) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_Use(Dynarr_Use* self, Use value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Use) * self->cap, sizeof(Use) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_NsAlias(Dynarr_NsAlias* self, NsAlias value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(NsAlias) * self->cap, sizeof(NsAlias) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void HashSet_add_String(HashSet_String* self, String key)
{
    HashMap_set_String_char(&self->map, key, 1);
}

static void HashMap_set_String_String(HashMap_String_String* self, String key, String value)
{
    int at = HashMap_find_String_String(self, key);
    if (at >= 0)
    {
        self->values.data[at] = value;
        return;
    }
    if (self->keys.len * 2 >= self->heads.len)
    {
        HashMap_grow_String_String(self);
    }
    int h = String_hash(key) % self->heads.len;
    Dynarr_push_String(&self->keys, key);
    Dynarr_push_String(&self->values, value);
    Dynarr_push_int(&self->next, self->heads.data[h]);
    self->heads.data[h] = self->keys.len - 1;
}

static int HashSet_has_String(HashSet_String* self, String key)
{
    return HashMap_has_String_char(&self->map, key);
}

static Maybe_String HashMap_get_String_String(HashMap_String_String* self, String key)
{
    int at = HashMap_find_String_String(self, key);
    if (at < 0)
    {
        return Maybe_nothing_String();
    }
    return Maybe_just_String(self->values.data[at]);
}

static void Dynarr_push_NsNames(Dynarr_NsNames* self, NsNames value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(NsNames) * self->cap, sizeof(NsNames) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static int HashMap_has_String_String(HashMap_String_String* self, String key)
{
    return HashMap_find_String_String(self, key) >= 0;
}

static int Slice_has_String(Slice_String self, String value)
{
    return Slice_find_String(self, value) >= 0;
}

static Slice_String Dynarr_slice_String(Dynarr_String* self)
{
    return Slice_of_String(self->data, self->len);
}

static void Dynarr_push_Type(Dynarr_Type* self, Type value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Type) * self->cap, sizeof(Type) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Type* Mem_box_Type(Type value)
{
    Type* at = Mem_alloc_Type(1);
    at[0] = value;
    return at;
}

static void Dynarr_push_Field(Dynarr_Field* self, Field value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Field) * self->cap, sizeof(Field) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_Bound(Dynarr_Bound* self, Bound value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Bound) * self->cap, sizeof(Bound) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Maybe_charp HashMap_get_String_charp(HashMap_String_charp* self, String key)
{
    int at = HashMap_find_String_charp(self, key);
    if (at < 0)
    {
        return Maybe_nothing_charp();
    }
    return Maybe_just_charp(self->values.data[at]);
}

static void HashMap_set_String_charp(HashMap_String_charp* self, String key, char* value)
{
    int at = HashMap_find_String_charp(self, key);
    if (at >= 0)
    {
        self->values.data[at] = value;
        return;
    }
    if (self->keys.len * 2 >= self->heads.len)
    {
        HashMap_grow_String_charp(self);
    }
    int h = String_hash(key) % self->heads.len;
    Dynarr_push_String(&self->keys, key);
    Dynarr_push_charp(&self->values, value);
    Dynarr_push_int(&self->next, self->heads.data[h]);
    self->heads.data[h] = self->keys.len - 1;
}

static Maybe_CReader HashMap_get_String_CReader(HashMap_String_CReader* self, String key)
{
    int at = HashMap_find_String_CReader(self, key);
    if (at < 0)
    {
        return Maybe_nothing_CReader();
    }
    return Maybe_just_CReader(self->values.data[at]);
}

static void HashMap_set_String_CReader(HashMap_String_CReader* self, String key, CReader value)
{
    int at = HashMap_find_String_CReader(self, key);
    if (at >= 0)
    {
        self->values.data[at] = value;
        return;
    }
    if (self->keys.len * 2 >= self->heads.len)
    {
        HashMap_grow_String_CReader(self);
    }
    int h = String_hash(key) % self->heads.len;
    Dynarr_push_String(&self->keys, key);
    Dynarr_push_CReader(&self->values, value);
    Dynarr_push_int(&self->next, self->heads.data[h]);
    self->heads.data[h] = self->keys.len - 1;
}

static void Dynarr_push_PTok(Dynarr_PTok* self, PTok value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(PTok) * self->cap, sizeof(PTok) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Dynarr_charp Dynarr_clone_charp(Dynarr_charp* self)
{
    Dynarr_charp copy = (Dynarr_charp){ .alloc = self->alloc, };
    Dynarr_extend_charp(&copy, Dynarr_slice_charp(self));
    return copy;
}

static void Dynarr_push_CFile(Dynarr_CFile* self, CFile value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(CFile) * self->cap, sizeof(CFile) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_Cond(Dynarr_Cond* self, Cond value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Cond) * self->cap, sizeof(Cond) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_CToken(Dynarr_CToken* self, CToken value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(CToken) * self->cap, sizeof(CToken) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Maybe_int HashMap_get_String_int(HashMap_String_int* self, String key)
{
    int at = HashMap_find_String_int(self, key);
    if (at < 0)
    {
        return Maybe_nothing_int();
    }
    return Maybe_just_int(self->values.data[at]);
}

static void Dynarr_push_Macro(Dynarr_Macro* self, Macro value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Macro) * self->cap, sizeof(Macro) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void HashMap_set_String_int(HashMap_String_int* self, String key, int value)
{
    int at = HashMap_find_String_int(self, key);
    if (at >= 0)
    {
        self->values.data[at] = value;
        return;
    }
    if (self->keys.len * 2 >= self->heads.len)
    {
        HashMap_grow_String_int(self);
    }
    int h = String_hash(key) % self->heads.len;
    Dynarr_push_String(&self->keys, key);
    Dynarr_push_int(&self->values, value);
    Dynarr_push_int(&self->next, self->heads.data[h]);
    self->heads.data[h] = self->keys.len - 1;
}

static void Dynarr_push_Dynarr_PTok(Dynarr_Dynarr_PTok* self, Dynarr_PTok value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Dynarr_PTok) * self->cap, sizeof(Dynarr_PTok) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Maybe_PTok Dynarr_pop_PTok(Dynarr_PTok* self)
{
    if (self->len == 0)
    {
        return Maybe_nothing_PTok();
    }
    self->len--;
    return Maybe_just_PTok(self->data[self->len]);
}

static void Dynarr_extend_PTok(Dynarr_PTok* self, Slice_PTok values)
{
    Dynarr_reserve_PTok(self, self->len + values.len);
    for (int i = 0; i < values.len; i++)
    {
        Dynarr_push_PTok(self, values.data[i]);
    }
}

static Slice_PTok Dynarr_slice_PTok(Dynarr_PTok* self)
{
    return Slice_of_PTok(self->data, self->len);
}

static void Dynarr_push_int(Dynarr_int* self, int value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(int) * self->cap, sizeof(int) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_CDeclarator(Dynarr_CDeclarator* self, CDeclarator value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(CDeclarator) * self->cap, sizeof(CDeclarator) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Maybe_Type Maybe_nothing_Type(void)
{
    return (Maybe_Type){ .kind = MaybeKind_Nothing, };
}

static Maybe_Type Maybe_just_Type(Type value)
{
    return (Maybe_Type){ .kind = MaybeKind_Just, .value = value, };
}

static void HashMap_set_String_char(HashMap_String_char* self, String key, char value)
{
    int at = HashMap_find_String_char(self, key);
    if (at >= 0)
    {
        self->values.data[at] = value;
        return;
    }
    if (self->keys.len * 2 >= self->heads.len)
    {
        HashMap_grow_String_char(self);
    }
    int h = String_hash(key) % self->heads.len;
    Dynarr_push_String(&self->keys, key);
    Dynarr_push_char(&self->values, value);
    Dynarr_push_int(&self->next, self->heads.data[h]);
    self->heads.data[h] = self->keys.len - 1;
}

static int HashMap_find_String_String(HashMap_String_String* self, String key)
{
    if (self->heads.len == 0)
    {
        return -1;
    }
    for (int i = self->heads.data[String_hash(key) % self->heads.len]; i >= 0; i = self->next.data[i])
    {
        if (String_eq(self->keys.data[i], key))
        {
            return i;
        }
    }
    return -1;
}

static void HashMap_grow_String_String(HashMap_String_String* self)
{
    int size = self->heads.len * 2;
    self->keys.alloc = self->alloc;
    self->values.alloc = self->alloc;
    self->next.alloc = self->alloc;
    if (size == 0)
    {
        size = 16;
    }
    Dynarr_free_int(&self->heads);
    self->heads.alloc = self->alloc;
    for (int i = 0; i < size; i++)
    {
        Dynarr_push_int(&self->heads, -1);
    }
    for (int i = 0; i < self->keys.len; i++)
    {
        int h = String_hash(self->keys.data[i]) % size;
        self->next.data[i] = self->heads.data[h];
        self->heads.data[h] = i;
    }
}

static int HashMap_has_String_char(HashMap_String_char* self, String key)
{
    return HashMap_find_String_char(self, key) >= 0;
}

static Maybe_String Maybe_nothing_String(void)
{
    return (Maybe_String){ .kind = MaybeKind_Nothing, };
}

static Maybe_String Maybe_just_String(String value)
{
    return (Maybe_String){ .kind = MaybeKind_Just, .value = value, };
}

static int Slice_find_String(Slice_String self, String value)
{
    for (int i = 0; i < self.len; i++)
    {
        if (String_eq(self.data[i], value))
        {
            return i;
        }
    }
    return -1;
}

static Slice_String Slice_of_String(String* data, int len)
{
    return (Slice_String){ .data = data, .len = len, };
}

static Type* Mem_alloc_Type(int count)
{
    return malloc(sizeof(Type) * count);
}

static int HashMap_find_String_charp(HashMap_String_charp* self, String key)
{
    if (self->heads.len == 0)
    {
        return -1;
    }
    for (int i = self->heads.data[String_hash(key) % self->heads.len]; i >= 0; i = self->next.data[i])
    {
        if (String_eq(self->keys.data[i], key))
        {
            return i;
        }
    }
    return -1;
}

static Maybe_charp Maybe_nothing_charp(void)
{
    return (Maybe_charp){ .kind = MaybeKind_Nothing, };
}

static Maybe_charp Maybe_just_charp(char* value)
{
    return (Maybe_charp){ .kind = MaybeKind_Just, .value = value, };
}

static void HashMap_grow_String_charp(HashMap_String_charp* self)
{
    int size = self->heads.len * 2;
    self->keys.alloc = self->alloc;
    self->values.alloc = self->alloc;
    self->next.alloc = self->alloc;
    if (size == 0)
    {
        size = 16;
    }
    Dynarr_free_int(&self->heads);
    self->heads.alloc = self->alloc;
    for (int i = 0; i < size; i++)
    {
        Dynarr_push_int(&self->heads, -1);
    }
    for (int i = 0; i < self->keys.len; i++)
    {
        int h = String_hash(self->keys.data[i]) % size;
        self->next.data[i] = self->heads.data[h];
        self->heads.data[h] = i;
    }
}

static int HashMap_find_String_CReader(HashMap_String_CReader* self, String key)
{
    if (self->heads.len == 0)
    {
        return -1;
    }
    for (int i = self->heads.data[String_hash(key) % self->heads.len]; i >= 0; i = self->next.data[i])
    {
        if (String_eq(self->keys.data[i], key))
        {
            return i;
        }
    }
    return -1;
}

static Maybe_CReader Maybe_nothing_CReader(void)
{
    return (Maybe_CReader){ .kind = MaybeKind_Nothing, };
}

static Maybe_CReader Maybe_just_CReader(CReader value)
{
    return (Maybe_CReader){ .kind = MaybeKind_Just, .value = value, };
}

static void HashMap_grow_String_CReader(HashMap_String_CReader* self)
{
    int size = self->heads.len * 2;
    self->keys.alloc = self->alloc;
    self->values.alloc = self->alloc;
    self->next.alloc = self->alloc;
    if (size == 0)
    {
        size = 16;
    }
    Dynarr_free_int(&self->heads);
    self->heads.alloc = self->alloc;
    for (int i = 0; i < size; i++)
    {
        Dynarr_push_int(&self->heads, -1);
    }
    for (int i = 0; i < self->keys.len; i++)
    {
        int h = String_hash(self->keys.data[i]) % size;
        self->next.data[i] = self->heads.data[h];
        self->heads.data[h] = i;
    }
}

static void Dynarr_push_CReader(Dynarr_CReader* self, CReader value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(CReader) * self->cap, sizeof(CReader) * cap);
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

static int HashMap_find_String_int(HashMap_String_int* self, String key)
{
    if (self->heads.len == 0)
    {
        return -1;
    }
    for (int i = self->heads.data[String_hash(key) % self->heads.len]; i >= 0; i = self->next.data[i])
    {
        if (String_eq(self->keys.data[i], key))
        {
            return i;
        }
    }
    return -1;
}

static Maybe_int Maybe_nothing_int(void)
{
    return (Maybe_int){ .kind = MaybeKind_Nothing, };
}

static Maybe_int Maybe_just_int(int value)
{
    return (Maybe_int){ .kind = MaybeKind_Just, .value = value, };
}

static void HashMap_grow_String_int(HashMap_String_int* self)
{
    int size = self->heads.len * 2;
    self->keys.alloc = self->alloc;
    self->values.alloc = self->alloc;
    self->next.alloc = self->alloc;
    if (size == 0)
    {
        size = 16;
    }
    Dynarr_free_int(&self->heads);
    self->heads.alloc = self->alloc;
    for (int i = 0; i < size; i++)
    {
        Dynarr_push_int(&self->heads, -1);
    }
    for (int i = 0; i < self->keys.len; i++)
    {
        int h = String_hash(self->keys.data[i]) % size;
        self->next.data[i] = self->heads.data[h];
        self->heads.data[h] = i;
    }
}

static Maybe_PTok Maybe_nothing_PTok(void)
{
    return (Maybe_PTok){ .kind = MaybeKind_Nothing, };
}

static Maybe_PTok Maybe_just_PTok(PTok value)
{
    return (Maybe_PTok){ .kind = MaybeKind_Just, .value = value, };
}

static void Dynarr_reserve_PTok(Dynarr_PTok* self, int cap)
{
    if (cap > self->cap)
    {
        self->data = Alloc_resize(self->alloc, self->data, sizeof(PTok) * self->cap, sizeof(PTok) * cap);
        self->cap = cap;
    }
}

static Slice_PTok Slice_of_PTok(PTok* data, int len)
{
    return (Slice_PTok){ .data = data, .len = len, };
}

static int HashMap_find_String_char(HashMap_String_char* self, String key)
{
    if (self->heads.len == 0)
    {
        return -1;
    }
    for (int i = self->heads.data[String_hash(key) % self->heads.len]; i >= 0; i = self->next.data[i])
    {
        if (String_eq(self->keys.data[i], key))
        {
            return i;
        }
    }
    return -1;
}

static void HashMap_grow_String_char(HashMap_String_char* self)
{
    int size = self->heads.len * 2;
    self->keys.alloc = self->alloc;
    self->values.alloc = self->alloc;
    self->next.alloc = self->alloc;
    if (size == 0)
    {
        size = 16;
    }
    Dynarr_free_int(&self->heads);
    self->heads.alloc = self->alloc;
    for (int i = 0; i < size; i++)
    {
        Dynarr_push_int(&self->heads, -1);
    }
    for (int i = 0; i < self->keys.len; i++)
    {
        int h = String_hash(self->keys.data[i]) % size;
        self->next.data[i] = self->heads.data[h];
        self->heads.data[h] = i;
    }
}

static void Dynarr_push_char(Dynarr_char* self, char value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(char) * self->cap, sizeof(char) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_free_int(Dynarr_int* self)
{
    Alloc_resize(self->alloc, self->data, sizeof(int) * self->cap, 0);
    self->data = 0;
    self->len = 0;
    self->cap = 0;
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

