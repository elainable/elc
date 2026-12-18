#include "elcc_eval.h"

static void Eval_global(Eval* self, Decl* decl);
static int Eval_is_known(Eval* self, Type type);
static int is_number(String name);
static void Eval_type_bounds(Eval* self, Type type, Decl* decl, int line);
static Type Eval_open_alias(Eval* self, Type type, int c_too);
static String Names_key(Decl* decl);
static int Ns_keeps(Decl* decl);
static int Eval_is_ns(Eval* self, String name);
static int Eval_is_head(Eval* self, String name);
static String Eval_imported_as(Eval* self, String name);
static String Eval_join(Dynarr_String path, char* sep);
static String Eval_member_name(String name, String member, char* sep);
static void Eval_c_names(Decl* decl, int index, Dynarr_CName* out);
static int Eval_is_checked(Eval* self, int index);
static Clash Eval_clash(Eval* self, CName first, CName later);
static void Eval_clash_error(Eval* self, Clash clash);
static int Eval_generic(Eval* self, String name);
static int Eval_impl_of(Eval* self, Decl* member, String type);
static int Eval_is_bound(Eval* self, Type arg, String trait);
static Type Eval_impl_type(Eval* self, Decl* decl);
static void Eval_missing(Eval* self, Decl* decl, int trait, int index);
static int Eval_is_member(Decl* decl, String trait);
static int Eval_same_func(Decl* func, Decl* member, Dynarr_Type args);
static int Eval_same_subst(Type got, Type want, Dynarr_String names, Dynarr_Type args);
static int Eval_all_found(Dynarr_Type args);
static void Eval_unify(Eval* self, Type param, Type arg, Dynarr_String names, Dynarr_Type* found);
static int Eval_uses(Decl* func, String name);
static int Inline_has_statements(String code);
static void Eval_var(Eval* self, Decl* decl);
static char* int_type(String text);
static Maybe_Type Eval_cast(Eval* self, Expr* expr);
static Maybe_Type Eval_type_arg(Eval* self, Expr* expr);
static Maybe_Type Eval_sizeof_expr(Eval* self, Expr* expr);
static int is_compare(String op);
static Maybe_Type Eval_unary(Eval* self, Expr* expr);
static Maybe_Type Eval_binary(Eval* self, Expr* expr);
static Maybe_Type Eval_cond(Eval* self, Expr* expr, Type want);
static Maybe_Type Eval_assign(Eval* self, Expr* expr);
static Maybe_Type Eval_path(Eval* self, Expr* expr);
static void Eval_lambda_error(Eval* self, Expr* expr, String name);
static int Eval_macro_param(Decl* macro, String name);
static void Eval_macro_arg(Buf* out, Expr* expr, Decl* macro, String name);
static int Eval_is_macro_param(Decl* macro, Token tok);
static void Eval_macro_quote(Buf* out, Expr* expr, Decl* macro, String name);
static Buf Eval_macro_text(Decl* macro, Expr* expr);
static Maybe_Type Eval_macro_expand(Eval* self, Expr* expr, Decl* macro);
static int Eval_macro_replace(Eval* self, Expr* expr, Decl* macro);
static void Eval_define_text(Eval* self, Decl* decl);
static Maybe_Type Eval_define_type(Eval* self, Decl* decl);
static Dynarr_Maybe_Type Eval_args(Eval* self, Expr* expr, Decl* func);
static Maybe_Type Eval_macro_call(Eval* self, Expr* expr, Decl* macro);
static Maybe_Type Eval_call_value(Eval* self, Expr* expr, Maybe_Type callee);
static Maybe_Type Eval_no_impl(Eval* self, Expr* expr, Decl* member);
static Maybe_Type Eval_call(Eval* self, Expr* expr, Type want);
static int Eval_format_param(Decl* func, String name);
static void Eval_format_kinds(String format, Buf* kinds);
static char Eval_format_kind(Eval* self, Type type);
static String Eval_format_want(char kind);
static int Eval_has_field(Decl* decl, String name);
static Maybe_Type Eval_member(Eval* self, Expr* expr);
static Maybe_Type Eval_struct_lit(Eval* self, Expr* expr);
static Maybe_Type Eval_index(Eval* self, Expr* expr);
static Maybe_Type Eval_index_at(Eval* self, Expr* expr, Type type);
static String Eval_directive_word(String text);
static Maybe_Type Eval_stat_kind(Eval* self, Stat* stat);
static void Eval_if_var(Eval* self, Stat* stat);
static void Eval_for_stat(Eval* self, Stat* stat);
static void Eval_defer(Eval* self, Stat* stat);
static void Eval_ret(Eval* self, Stat* stat);
static void Eval_do_stat(Eval* self, Stat* stat);
static void Eval_bind(Eval* self, Stat* stat);
static void Eval_bind_fits(Eval* self, Decl* decl, Type got);
static void Eval_yield(Eval* self, Stat* stat);
static Maybe_Type Maybe_just_Type(Type value);
static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value);
static Maybe_Type Maybe_nothing_Type(void);
static void Dynarr_push_Type(Dynarr_Type* self, Type value);
static int HashMap_find_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key);
static void HashMap_set_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key, Dynarr_int value);
static void Dynarr_push_int(Dynarr_int* self, int value);
static int Slice_eq_String(Slice_String self, Slice_String other);
static Slice_String Dynarr_slice_String(Dynarr_String* self);
static int Slice_has_String(Slice_String self, String value);
static void Dynarr_push_CName(Dynarr_CName* self, CName value);
static int HashMap_has_String_String(HashMap_String_String* self, String key);
static void HashMap_set_String_String(HashMap_String_String* self, String key, String value);
static int HashMap_find_String_int(HashMap_String_int* self, String key);
static void HashMap_set_String_int(HashMap_String_int* self, String key, int value);
static void Dynarr_push_Clash(Dynarr_Clash* self, Clash value);
static void Dynarr_push_String(Dynarr_String* self, String value);
static void Dynarr_push_Maybe_Type(Dynarr_Maybe_Type* self, Maybe_Type value);
static void Dynarr_push_Var(Dynarr_Var* self, Var value);
static void Dynarr_push_Statp(Dynarr_Statp* self, Stat* value);
static void Dynarr_free_Statp(Dynarr_Statp* self);
static void Dynarr_free_int(Dynarr_int* self);
static void HashMap_grow_String_Dynarr_int(HashMap_String_Dynarr_int* self);
static void Dynarr_push_Dynarr_int(Dynarr_Dynarr_int* self, Dynarr_int value);
static Slice_String Slice_of_String(String* data, int len);
static int Slice_find_String(Slice_String self, String value);
static int HashMap_find_String_String(HashMap_String_String* self, String key);
static void HashMap_grow_String_String(HashMap_String_String* self);
static void HashMap_grow_String_int(HashMap_String_int* self);

Eval Eval_new(Dynarr_Decl decls, int check_len, HashMap_String_Dynarr_int names)
{
    Eval eval = (Eval){ .decls = decls, .names = names, .check_len = check_len, };
    for (int i = 0; i < decls.len; i++)
    {
        if (Decl_is_c_header(&decls.data[i]))
        {
            eval.has_c = 1;
        }
    }
    return eval;
}

static void Eval_global(Eval* self, Decl* decl)
{
    self->current = decl;
    Eval_type_ok(self, decl->type[0], decl->line);
    if (decl->body != 0)
    {
        Maybe_Type want = Maybe_just_Type(decl->type[0]);
        Eval_check(self, decl->line, decl->body->span, want, Eval_expr(self, decl->body));
    }
}

int Eval_run(Eval* self)
{
    Eval_unique(self);
    for (int i = 0; i < self->check_len; i++)
    {
        Decl* decl = &self->decls.data[i];
        if (decl->is_c)
        {
            continue;
        }
        self->file = decl->file;
        self->current = decl;
        if (decl->kind == DeclKind_Struct)
        {
            Eval_struct_decl(self, decl);
        }
        else if (decl->kind == DeclKind_Func)
        {
            Eval_impl_func(self, decl, i);
            Eval_func(self, decl);
        }
        else if (decl->kind == DeclKind_Var)
        {
            Eval_global(self, decl);
        }
        else if (decl->kind == DeclKind_Macro && !decl->is_elc)
        {
            Eval_define_text(self, decl);
        }
        else if (decl->kind == DeclKind_Alias)
        {
            Maybe_Type type = Type_erase(decl->type[0], decl->generics);
            if (type.kind == MaybeKind_Just)
            {
                Eval_type_ok(self, type.value, decl->line);
            }
        }
    }
    return self->diags.len;
}

void Eval_error(Eval* self, int line, String span, char* msg, String name)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = msg, .name = name, };
    Dynarr_push_Diag(&self->diags, diag);
}

char* Eval_count_text(int n)
{
    Buf text = (Buf){ 0 };
    Buf_addf(&text, "%d", n);
    return text.data;
}

char* Eval_at_least_text(int n)
{
    Buf text = (Buf){ 0 };
    Buf_addf(&text, "at least %d", n);
    return text.data;
}

void Eval_expected(Eval* self, int line, String span, char* msg, String want, String got)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = msg, .name = want, .join = ", got", .other = got, };
    Dynarr_push_Diag(&self->diags, diag);
}

void Eval_count(Eval* self, int line, String span, char* msg, String name, char* want, int got)
{
    Buf text = (Buf){ 0 };
    Buf_addf(&text, "%s `%.*s`: expected %s, got %d", msg, name.len, name.data, want, got);
    Eval_error(self, line, span, Buf_text(text).data, (String){ 0 });
}

void Eval_mismatch(Eval* self, int line, String span, Type want, Type got)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = "expected", .name = Type_text(want), .join = ", got", .other = Type_text(got), };
    Dynarr_push_Diag(&self->diags, diag);
}

static int Eval_is_known(Eval* self, Type type)
{
    return is_number(type.name) || String_is(type.name, "void") || Type_is_func(type) || Eval_generic(self, type.name) >= 0 || Eval_find(self, DeclKind_Struct, type.name) >= 0 || Eval_find(self, DeclKind_Enum, type.name) >= 0;
}

void Eval_check(Eval* self, int line, String span, Maybe_Type want, Maybe_Type got)
{
    if (want.kind == MaybeKind_Nothing || got.kind == MaybeKind_Nothing)
    {
        return;
    }
    want = Eval_unalias_maybe(self, want);
    got = Eval_unalias_maybe(self, got);
    if (self->has_c && (!Eval_is_known(self, want.value) || !Eval_is_known(self, got.value)))
    {
        return;
    }
    if (want.value.is_ptr > 0 && got.value.is_ptr > 0 && want.value.is_const && !got.value.is_const)
    {
        want.value.is_const = 0;
    }
    if (!Type_same(want.value, got.value))
    {
        Eval_mismatch(self, line, span, want.value, got.value);
    }
}

static int is_number(String name)
{
    String rest = name;
    if (rest.len == 0)
    {
        return 0;
    }
    while (rest.len > 0)
    {
        String word = String_cut(&rest, ' ');
        if (word.len > 0 && !String_is_any(word, "int char long short float double unsigned signed"))
        {
            return 0;
        }
    }
    return 1;
}

Type Type_named(char* name)
{
    return (Type){ .name = String_from_c(name), };
}

int Type_is_number(Type self)
{
    return self.is_ptr == 0 && is_number(self.name);
}

int Type_rank(Type self)
{
    if (String_find(self.name, String_from_c("double")) >= 0)
    {
        return String_find(self.name, String_from_c("long")) >= 0 ? 6 : 5;
    }
    if (String_is(self.name, "float"))
    {
        return 4;
    }
    if (String_find(self.name, String_from_c("long long")) >= 0)
    {
        return 3;
    }
    return String_find(self.name, String_from_c("long")) >= 0 ? 2 : 1;
}

Type Type_promote(Type self)
{
    if (Type_rank(self) == 1 && String_find(self.name, String_from_c("int")) < 0 && !String_is(self.name, "unsigned"))
    {
        return Type_named("int");
    }
    return self;
}

int Type_is_void_ptr(Type self)
{
    return self.is_ptr == 1 && String_is(self.name, "void");
}

int Type_same(Type self, Type other)
{
    if (Type_is_number(self) && Type_is_number(other))
    {
        return 1;
    }
    if (self.is_ptr > 0 && other.is_ptr > 0 && self.is_const != other.is_const)
    {
        return 0;
    }
    if ((Type_is_void_ptr(self) && other.is_ptr > 0) || (Type_is_void_ptr(other) && self.is_ptr > 0))
    {
        return 1;
    }
    if (!String_eq(self.name, other.name) || self.is_ptr != other.is_ptr || self.args.len != other.args.len)
    {
        return 0;
    }
    for (int i = 0; i < self.args.len; i++)
    {
        if (!String_eq(self.args.data[i].name, other.args.data[i].name) || !Type_same(self.args.data[i], other.args.data[i]))
        {
            return 0;
        }
    }
    return 1;
}

int Type_is_func(Type self)
{
    return String_is(self.name, "func") && self.args.len > 0;
}

void Type_add_text(Type self, Buf* out)
{
    if (self.is_const)
    {
        Buf_add(out, "const ");
    }
    if (Type_is_func(self))
    {
        Buf_add(out, "func(");
        for (int i = 1; i < self.args.len; i++)
        {
            if (i > 1)
            {
                Buf_add(out, ", ");
            }
            Type_add_text(self.args.data[i], out);
        }
        Buf_add(out, ") -> ");
        Type_add_text(self.args.data[0], out);
        for (int i = 0; i < self.is_ptr; i++)
        {
            Buf_add(out, "*");
        }
        return;
    }
    Buf_add_str(out, self.name);
    if (self.args.len > 0)
    {
        Buf_add(out, "<");
        for (int i = 0; i < self.args.len; i++)
        {
            if (i > 0)
            {
                Buf_add(out, ", ");
            }
            Type_add_text(self.args.data[i], out);
        }
        Buf_add(out, ">");
    }
    for (int i = 0; i < self.is_ptr; i++)
    {
        Buf_add(out, "*");
    }
}

String Type_text(Type self)
{
    Buf out = (Buf){ 0 };
    Type_add_text(self, &out);
    return Buf_text(out);
}

Maybe_Type Type_subst(Type self, Dynarr_String names, Dynarr_Type args)
{
    Type out = (Type){ .name = self.name, .is_ptr = self.is_ptr, .is_const = self.is_const, };
    for (int i = 0; i < names.len; i++)
    {
        if (String_eq(self.name, names.data[i]))
        {
            if (i >= args.len)
            {
                return Maybe_nothing_Type();
            }
            out = args.data[i];
            out.is_ptr += self.is_ptr;
            out.is_const = out.is_const || self.is_const;
            return Maybe_just_Type(out);
        }
    }
    for (int i = 0; i < self.args.len; i++)
    {
        Maybe_Type arg = Type_subst(self.args.data[i], names, args);
        if (arg.kind == MaybeKind_Nothing)
        {
            return arg;
        }
        Dynarr_push_Type(&out.args, arg.value);
    }
    return Maybe_just_Type(out);
}

Maybe_Type Type_erase(Type self, Dynarr_String names)
{
    return Type_subst(self, names, (Dynarr_Type){ 0 });
}

Maybe_Type Eval_resolve(Eval* self, Type type)
{
    if (self->args.len == 0)
    {
        return Maybe_just_Type(type);
    }
    return Type_subst(type, self->current->generics, self->args);
}

void Eval_type_ok(Eval* self, Type type, int line)
{
    int alias = Eval_find(self, DeclKind_Alias, type.name);
    int generic = alias;
    if (generic < 0)
    {
        generic = Eval_find(self, DeclKind_Struct, type.name);
    }
    if (generic >= 0 && self->decls.data[generic].generics.len != type.args.len && self->decls.data[generic].generics.len > 0)
    {
        Eval_count(self, line, type.name, "wrong number of type args to", type.name, Eval_count_text(self->decls.data[generic].generics.len), type.args.len);
    }
    if (!is_number(type.name) && !String_is(type.name, "void") && !Type_is_func(type) && Eval_generic(self, type.name) < 0 && Eval_find(self, DeclKind_Struct, type.name) < 0 && Eval_find(self, DeclKind_Enum, type.name) < 0 && alias < 0)
    {
        Eval_unknown_type(self, line, type.name);
    }
    int diags = self->diags.len;
    for (int i = 0; i < type.args.len; i++)
    {
        Eval_type_ok(self, type.args.data[i], line);
    }
    if (generic >= 0 && self->decls.data[generic].generics.len == type.args.len && self->diags.len == diags)
    {
        Eval_type_bounds(self, type, &self->decls.data[generic], line);
    }
}

static void Eval_type_bounds(Eval* self, Type type, Decl* decl, int line)
{
    for (int i = 0; i < decl->bounds.len; i++)
    {
        Bound bound = decl->bounds.data[i];
        int g = 0;
        while (g < decl->generics.len && !String_eq(decl->generics.data[g], bound.name))
        {
            g++;
        }
        if (g < type.args.len && !Eval_is_bound(self, type.args.data[g], bound.trait))
        {
            Eval_not_bound(self, line, type.name, type.args.data[g], bound.trait);
        }
    }
}

void Eval_not_bound(Eval* self, int line, String span, Type type, String trait)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = "type", .name = Type_text(type), .join = "does not impl", .other = trait, };
    Dynarr_push_Diag(&self->diags, diag);
}

static Type Eval_open_alias(Eval* self, Type type, int c_too)
{
    int index = Eval_find(self, DeclKind_Alias, type.name);
    int depth = 0;
    Dynarr_Type args = (Dynarr_Type){ 0 };
    while (index >= 0 && (c_too || (!self->decls.data[index].is_c && self->decls.data[index].sizes.len == 0)) && depth < 16)
    {
        Decl* alias = &self->decls.data[index];
        Maybe_Type target = Type_subst(alias->type[0], alias->generics, type.args);
        if (target.kind == MaybeKind_Nothing)
        {
            break;
        }
        target.value.is_ptr += type.is_ptr;
        target.value.is_const = target.value.is_const || type.is_const;
        type = target.value;
        index = Eval_find(self, DeclKind_Alias, type.name);
        depth++;
    }
    for (int i = 0; i < type.args.len; i++)
    {
        Dynarr_push_Type(&args, Eval_open_alias(self, type.args.data[i], c_too));
    }
    type.args = args;
    return type;
}

Type Eval_unalias(Eval* self, Type type)
{
    return Eval_open_alias(self, type, 1);
}

Type Eval_expand(Eval* self, Type type)
{
    return Eval_open_alias(self, type, 0);
}

Maybe_Type Eval_unalias_maybe(Eval* self, Maybe_Type type)
{
    if (type.kind == MaybeKind_Just)
    {
        type.value = Eval_unalias(self, type.value);
    }
    return type;
}

static String Names_key(Decl* decl)
{
    if (decl->kind == DeclKind_Func)
    {
        return decl->path.data[decl->path.len - 1];
    }
    return decl->name;
}

HashMap_String_Dynarr_int Names_new(Dynarr_Decl decls)
{
    HashMap_String_Dynarr_int names = (HashMap_String_Dynarr_int){ 0 };
    for (int i = 0; i < decls.len; i++)
    {
        String key = Names_key(&decls.data[i]);
        int at = HashMap_find_String_Dynarr_int(&names, key);
        if (at < 0)
        {
            HashMap_set_String_Dynarr_int(&names, key, (Dynarr_int){ 0 });
            at = names.keys.len - 1;
        }
        Dynarr_push_int(&names.values.data[at], i);
    }
    return names;
}

Dynarr_int Names_of(HashMap_String_Dynarr_int* names, String name)
{
    int at = HashMap_find_String_Dynarr_int(names, name);
    if (at < 0)
    {
        return (Dynarr_int){ 0 };
    }
    return names->values.data[at];
}

int Eval_find(Eval* self, DeclKind kind, String name)
{
    Dynarr_int found = Names_of(&self->names, name);
    for (int k = 0; k < found.len; k++)
    {
        int i = found.data[k];
        if (self->decls.data[i].kind == kind && String_eq(self->decls.data[i].name, name))
        {
            return i;
        }
    }
    return -1;
}

int Eval_find_func(Eval* self, Dynarr_String path)
{
    Dynarr_int found = Names_of(&self->names, path.data[path.len - 1]);
    for (int k = 0; k < found.len; k++)
    {
        int i = found.data[k];
        Decl* decl = &self->decls.data[i];
        if (decl->kind == DeclKind_Func && Slice_eq_String(Dynarr_slice_String(&decl->path), Dynarr_slice_String(&path)))
        {
            return i;
        }
    }
    return -1;
}

int Eval_find_macro(Eval* self, Dynarr_String path)
{
    Dynarr_int found = Names_of(&self->names, path.data[path.len - 1]);
    for (int k = 0; k < found.len; k++)
    {
        int i = found.data[k];
        Decl* decl = &self->decls.data[i];
        if (decl->kind != DeclKind_Macro)
        {
            continue;
        }
        if (decl->path.len == 0 ? path.len == 1 : Slice_eq_String(Dynarr_slice_String(&decl->path), Dynarr_slice_String(&path)))
        {
            return i;
        }
    }
    return -1;
}

int Eval_is_enum_member(Eval* self, String name, String member)
{
    Dynarr_int found = Names_of(&self->names, name);
    for (int k = 0; k < found.len; k++)
    {
        Decl* decl = &self->decls.data[found.data[k]];
        if (decl->kind == DeclKind_Enum && String_eq(decl->name, name) && Slice_has_String(Dynarr_slice_String(&decl->names), member))
        {
            return 1;
        }
    }
    return 0;
}

String Ns_c_name(String name, int keep)
{
    if (!String_has(name, ':'))
    {
        return name;
    }
    Buf out = (Buf){ 0 };
    int i = 0;
    while (i < name.len)
    {
        if (i + 1 < name.len && name.data[i] == ':' && name.data[i + 1] == ':')
        {
            if (keep)
            {
                out.len = 0;
            }
            else
            {
                Buf_add_char(&out, '_');
            }
            i += 2;
            continue;
        }
        Buf_add_char(&out, name.data[i]);
        i++;
    }
    return Buf_text(out);
}

static int Ns_keeps(Decl* decl)
{
    return decl->is_c || (decl->kind == DeclKind_Macro && !decl->is_elc);
}

String Eval_c_name(Eval* self, String name)
{
    if (!String_has(name, ':'))
    {
        return name;
    }
    Dynarr_int found = Names_of(&self->names, name);
    return Ns_c_name(name, found.len > 0 && Ns_keeps(&self->decls.data[found.data[0]]));
}

String Eval_decl_c_name(Decl* decl, String name)
{
    return Ns_c_name(name, Ns_keeps(decl));
}

static int Eval_is_ns(Eval* self, String name)
{
    for (int i = 0; i < self->decls.len; i++)
    {
        if (self->decls.data[i].kind == DeclKind_Include && String_eq(self->decls.data[i].import, name))
        {
            return 1;
        }
    }
    return 0;
}

static int Eval_is_head(Eval* self, String name)
{
    if (Eval_generic(self, name) >= 0 || Eval_is_ns(self, name))
    {
        return 1;
    }
    for (int i = 0; i < self->decls.len; i++)
    {
        Decl* decl = &self->decls.data[i];
        if (String_eq(decl->name, name) || (decl->path.len > 1 && String_eq(decl->path.data[0], name)))
        {
            return 1;
        }
    }
    for (int i = 0; self->current != 0 && i < self->current->bounds.len; i++)
    {
        if (String_eq(self->current->bounds.data[i].name, name))
        {
            return 1;
        }
    }
    return 0;
}

static String Eval_imported_as(Eval* self, String name)
{
    for (int i = 0; i < self->decls.len; i++)
    {
        Decl* decl = &self->decls.data[i];
        String full = decl->name;
        if (decl->kind == DeclKind_Func && decl->path.len == 1)
        {
            full = decl->path.data[0];
        }
        if (decl->ns.len > 0 && full.len == decl->ns.len + 2 + name.len && String_eq(String_sub(full, decl->ns.len + 2, full.len), name))
        {
            return full;
        }
    }
    return (String){ 0 };
}

void Eval_unknown(Eval* self, int line, String span, char* msg, Dynarr_String path)
{
    if (path.len >= 2 && !Eval_is_head(self, path.data[0]))
    {
        Eval_error(self, line, path.data[0], "unknown namespace or type", path.data[0]);
        return;
    }
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = msg, .name = path.data[path.len - 1], };
    if (path.len == 1)
    {
        diag.other = Eval_imported_as(self, diag.name);
    }
    if (diag.other.len > 0)
    {
        diag.join = ", imported as";
    }
    Dynarr_push_Diag(&self->diags, diag);
}

void Eval_unknown_type(Eval* self, int line, String name)
{
    int at = String_find(name, String_from_c("::"));
    if (at >= 0 && !Eval_is_ns(self, String_head(name, at)))
    {
        Eval_error(self, line, name, "unknown namespace", String_head(name, at));
        return;
    }
    Diag diag = (Diag){ .file = self->file, .line = line, .span = name, .msg = "unknown type", .name = name, };
    if (at < 0)
    {
        diag.other = Eval_imported_as(self, name);
    }
    if (diag.other.len > 0)
    {
        diag.join = ", imported as";
    }
    Dynarr_push_Diag(&self->diags, diag);
}

static String Eval_join(Dynarr_String path, char* sep)
{
    Buf out = (Buf){ 0 };
    for (int i = 0; i < path.len; i++)
    {
        if (i > 0)
        {
            Buf_add(&out, sep);
        }
        Buf_add_str(&out, path.data[i]);
    }
    return Buf_text(out);
}

static String Eval_member_name(String name, String member, char* sep)
{
    Buf out = (Buf){ 0 };
    Buf_add_str(&out, name);
    Buf_add(&out, sep);
    Buf_add_str(&out, member);
    return Buf_text(out);
}

static void Eval_c_names(Decl* decl, int index, Dynarr_CName* out)
{
    if (decl->kind == DeclKind_Func && decl->generics.len == 0)
    {
        Dynarr_push_CName(out, (CName){ .index = index, .name = Eval_join(decl->path, "::"), .c_name = Eval_decl_c_name(decl, Eval_join(decl->path, "_")), });
    }
    else if (decl->kind == DeclKind_Struct || decl->kind == DeclKind_Enum || decl->kind == DeclKind_Alias || decl->kind == DeclKind_Var || (decl->kind == DeclKind_Macro && !decl->is_elc))
    {
        Dynarr_push_CName(out, (CName){ .index = index, .name = decl->name, .c_name = Eval_decl_c_name(decl, decl->name), });
    }
    if (decl->kind != DeclKind_Enum)
    {
        return;
    }
    for (int i = 0; i < decl->names.len; i++)
    {
        Dynarr_push_CName(out, (CName){ .index = index, .name = Eval_member_name(decl->name, decl->names.data[i], "::"), .c_name = Eval_decl_c_name(decl, Eval_member_name(decl->name, decl->names.data[i], "_")), });
    }
}

static int Eval_is_checked(Eval* self, int index)
{
    return index < self->check_len && !self->decls.data[index].is_c;
}

static Clash Eval_clash(Eval* self, CName first, CName later)
{
    if (!Eval_is_checked(self, later.index))
    {
        return (Clash){ .at = first, .other = later, };
    }
    return (Clash){ .at = later, .other = first, };
}

static void Eval_clash_error(Eval* self, Clash clash)
{
    CName at = clash.at;
    CName other = clash.other;
    Decl* decl = &self->decls.data[at.index];
    self->file = decl->file;
    if (String_eq(at.name, other.name))
    {
        Eval_error(self, decl->line, String_from_c(""), "already declared", at.name);
        return;
    }
    Buf msg = (Buf){ 0 };
    Buf_addf(&msg, "`%.*s` is `%.*s` in C, as is", at.name.len, at.name.data, at.c_name.len, at.c_name.data);
    Eval_error(self, decl->line, String_from_c(""), Buf_text(msg).data, other.name);
}

HashMap_String_String Eval_c_name_map(Eval* self)
{
    Dynarr_CName names = (Dynarr_CName){ 0 };
    HashMap_String_String map = (HashMap_String_String){ 0 };
    for (int i = 0; i < self->decls.len; i++)
    {
        Eval_c_names(&self->decls.data[i], i, &names);
    }
    for (int k = 0; k < names.len; k++)
    {
        if (!HashMap_has_String_String(&map, names.data[k].c_name))
        {
            HashMap_set_String_String(&map, names.data[k].c_name, names.data[k].name);
        }
    }
    return map;
}

void Eval_unique(Eval* self)
{
    Dynarr_CName names = (Dynarr_CName){ 0 };
    HashMap_String_int first = (HashMap_String_int){ 0 };
    Dynarr_Clash clashes = (Dynarr_Clash){ 0 };
    for (int i = 0; i < self->decls.len; i++)
    {
        Eval_c_names(&self->decls.data[i], i, &names);
    }
    for (int k = 0; k < names.len; k++)
    {
        CName name = names.data[k];
        int at = HashMap_find_String_int(&first, name.c_name);
        if (at < 0)
        {
            HashMap_set_String_int(&first, name.c_name, k);
            continue;
        }
        CName before = names.data[first.values.data[at]];
        if (before.index == name.index)
        {
            continue;
        }
        if (Eval_is_checked(self, before.index) || Eval_is_checked(self, name.index))
        {
            Dynarr_push_Clash(&clashes, Eval_clash(self, before, name));
        }
    }
    for (int i = 1; i < clashes.len; i++)
    {
        Clash clash = clashes.data[i];
        int j = i;
        while (j > 0 && clashes.data[j - 1].at.index > clash.at.index)
        {
            clashes.data[j] = clashes.data[j - 1];
            j--;
        }
        clashes.data[j] = clash;
    }
    for (int i = 0; i < clashes.len; i++)
    {
        Eval_clash_error(self, clashes.data[i]);
    }
}

static int Eval_generic(Eval* self, String name)
{
    if (self->current == 0)
    {
        return -1;
    }
    for (int i = 0; i < self->current->generics.len; i++)
    {
        if (String_eq(self->current->generics.data[i], name))
        {
            return i;
        }
    }
    return -1;
}

int Eval_find_call(Eval* self, Dynarr_String path)
{
    int g = path.len == 2 ? Eval_generic(self, path.data[0]) : -1;
    if (g < 0)
    {
        return Eval_find_func(self, path);
    }
    Dynarr_String real = (Dynarr_String){ 0 };
    if (g < self->args.len)
    {
        Dynarr_push_String(&real, self->args.data[g].name);
        Dynarr_push_String(&real, path.data[1]);
        return Eval_find_func(self, real);
    }
    for (int i = 0; i < self->current->bounds.len; i++)
    {
        Bound bound = self->current->bounds.data[i];
        if (String_eq(bound.name, path.data[0]))
        {
            real.len = 0;
            Dynarr_push_String(&real, bound.trait);
            Dynarr_push_String(&real, path.data[1]);
            int index = Eval_find_func(self, real);
            if (index >= 0)
            {
                return index;
            }
        }
    }
    return -1;
}

int Eval_has_impl(Eval* self, String trait, Type type)
{
    int index = Eval_find(self, DeclKind_Trait, trait);
    if (index < 0 || type.is_ptr > 0)
    {
        return 0;
    }
    for (int i = index + 1; i < self->decls.len && Eval_is_member(&self->decls.data[i], trait); i++)
    {
        if (Eval_impl_of(self, &self->decls.data[i], type.name) < 0)
        {
            return 0;
        }
    }
    return 1;
}

static int Eval_impl_of(Eval* self, Decl* member, String type)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String(&path, type);
    Dynarr_push_String(&path, member->path.data[1]);
    int index = Eval_find_func(self, path);
    if (index < 0 || !String_eq(self->decls.data[index].trait, member->path.data[0]))
    {
        return -1;
    }
    return index;
}

void Eval_bounds_ok(Eval* self, Expr* callee, Decl* func, Dynarr_Type args)
{
    for (int i = 0; i < func->bounds.len; i++)
    {
        Bound bound = func->bounds.data[i];
        int g = 0;
        while (g < func->generics.len && !String_eq(func->generics.data[g], bound.name))
        {
            g++;
        }
        if (g >= args.len || args.data[g].name.len == 0)
        {
            continue;
        }
        if (!Eval_is_bound(self, args.data[g], bound.trait))
        {
            Eval_not_bound(self, callee->line, callee->span, args.data[g], bound.trait);
        }
    }
}

static int Eval_is_bound(Eval* self, Type arg, String trait)
{
    if (arg.is_ptr == 0 && Eval_generic(self, arg.name) >= 0)
    {
        for (int i = 0; i < self->current->bounds.len; i++)
        {
            Bound bound = self->current->bounds.data[i];
            if (String_eq(bound.name, arg.name) && String_eq(bound.trait, trait))
            {
                return 1;
            }
        }
        return 0;
    }
    return Eval_has_impl(self, trait, Eval_expand(self, arg));
}

void Eval_impl_func(Eval* self, Decl* decl, int index)
{
    if (decl->trait.len == 0)
    {
        return;
    }
    int trait = Eval_find(self, DeclKind_Trait, decl->trait);
    if (trait < 0)
    {
        Eval_error(self, decl->line, decl->trait, "unknown trait", decl->trait);
        return;
    }
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String(&path, decl->trait);
    Dynarr_push_String(&path, decl->path.data[decl->path.len - 1]);
    int member = Eval_find_func(self, path);
    if (decl->path.len != 2 || member < 0 || !Eval_is_member(&self->decls.data[member], decl->trait))
    {
        Eval_error(self, decl->line, decl->trait, "not a func of the trait", path.data[1]);
        return;
    }
    Dynarr_Type args = (Dynarr_Type){ 0 };
    Dynarr_push_Type(&args, Eval_impl_type(self, decl));
    if (!Eval_same_func(decl, &self->decls.data[member], args))
    {
        Eval_error(self, decl->line, decl->trait, "func does not match the trait", path.data[1]);
    }
    Eval_missing(self, decl, trait, index);
}

static Type Eval_impl_type(Eval* self, Decl* decl)
{
    Type type = (Type){ .name = decl->path.data[0], };
    int index = Eval_find(self, DeclKind_Struct, decl->path.data[0]);
    for (int i = 0; index >= 0 && i < self->decls.data[index].generics.len && i < decl->generics.len; i++)
    {
        Dynarr_push_Type(&type.args, (Type){ .name = decl->generics.data[i], });
    }
    return type;
}

static void Eval_missing(Eval* self, Decl* decl, int trait, int index)
{
    String type = decl->path.data[0];
    int first = index;
    for (int i = trait + 1; i < self->decls.len && Eval_is_member(&self->decls.data[i], decl->trait); i++)
    {
        int at = Eval_impl_of(self, &self->decls.data[i], type);
        if (at >= 0 && at < first)
        {
            first = at;
        }
    }
    for (int i = trait + 1; first == index && i < self->decls.len && Eval_is_member(&self->decls.data[i], decl->trait); i++)
    {
        if (Eval_impl_of(self, &self->decls.data[i], type) < 0)
        {
            Eval_error(self, decl->line, decl->trait, "impl is missing func", self->decls.data[i].path.data[1]);
        }
    }
}

static int Eval_is_member(Decl* decl, String trait)
{
    return decl->kind == DeclKind_Func && decl->body == 0 && decl->path.len == 2 && String_eq(decl->path.data[0], trait);
}

static int Eval_same_func(Decl* func, Decl* member, Dynarr_Type args)
{
    if (func->fields.len != member->fields.len || (func->type == 0) != (member->type == 0))
    {
        return 0;
    }
    for (int i = 0; i < func->fields.len; i++)
    {
        if (!Eval_same_subst(func->fields.data[i].type, member->fields.data[i].type, member->generics, args))
        {
            return 0;
        }
    }
    return func->type == 0 || Eval_same_subst(func->type[0], member->type[0], member->generics, args);
}

static int Eval_same_subst(Type got, Type want, Dynarr_String names, Dynarr_Type args)
{
    Maybe_Type type = Type_subst(want, names, args);
    return type.kind == MaybeKind_Nothing || Type_same(got, type.value);
}

Maybe_Type Eval_trait_self(Eval* self, Expr* call, Decl* member)
{
    if (member->path.len != 2 || !Eval_is_member(member, member->path.data[0]) || member->generics.len == 0)
    {
        return Maybe_nothing_Type();
    }
    int diags = self->diags.len;
    Dynarr_Maybe_Type types = (Dynarr_Maybe_Type){ 0 };
    for (int i = 0; i < call->args.len; i++)
    {
        Dynarr_push_Maybe_Type(&types, Eval_unalias_maybe(self, Eval_expr(self, &call->args.data[i])));
    }
    self->diags.len = diags;
    Dynarr_Type found = Eval_type_args(self, call->lhs, member, types);
    if (found.len == 0 || found.data[0].name.len == 0)
    {
        return Maybe_nothing_Type();
    }
    return Eval_resolve(self, found.data[0]);
}

int Eval_trait_impl(Eval* self, Expr* call, Decl* member)
{
    Maybe_Type type = Eval_trait_self(self, call, member);
    if (type.kind == MaybeKind_Nothing || Eval_generic(self, type.value.name) >= 0)
    {
        return -1;
    }
    return Eval_impl_of(self, member, type.value.name);
}

Dynarr_Type Eval_type_args(Eval* self, Expr* callee, Decl* func, Dynarr_Maybe_Type got)
{
    if (callee->types.len > 0 || func->generics.len == 0)
    {
        return callee->types;
    }
    Dynarr_Type found = (Dynarr_Type){ 0 };
    for (int i = 0; i < func->generics.len; i++)
    {
        Dynarr_push_Type(&found, (Type){ 0 });
    }
    for (int i = 0; i < got.len && i < func->fields.len; i++)
    {
        if (got.data[i].kind == MaybeKind_Just)
        {
            Eval_unify(self, func->fields.data[i].type, got.data[i].value, func->generics, &found);
        }
    }
    return found;
}

void Eval_want_args(Eval* self, Expr* callee, Decl* func, Dynarr_Type* args, Type want)
{
    if (callee->types.len > 0 || want.name.len == 0 || func->type == 0 || Eval_all_found(*args) || (func->path.len == 2 && Eval_find(self, DeclKind_Trait, func->path.data[0]) >= 0))
    {
        return;
    }
    Eval_unify(self, func->type[0], want, func->generics, args);
    if (Eval_all_found(*args) && self->args.len == 0)
    {
        callee->types = *args;
    }
}

void Eval_generic_args_ok(Eval* self, Expr* expr, Decl* func, Dynarr_Maybe_Type got, Dynarr_Type args)
{
    if (func->generics.len == 0 || self->current == 0 || !Eval_all_found(args))
    {
        return;
    }
    for (int i = 0; i < got.len && i < func->fields.len; i++)
    {
        Type param = func->fields.data[i].type;
        Maybe_Type want = Type_subst(param, func->generics, args);
        if (Type_erase(param, func->generics).kind == MaybeKind_Nothing && want.kind == MaybeKind_Just)
        {
            Eval_check(self, expr->args.data[i].line, expr->args.data[i].span, Eval_resolve(self, want.value), got.data[i]);
        }
    }
}

static int Eval_all_found(Dynarr_Type args)
{
    for (int i = 0; i < args.len; i++)
    {
        if (args.data[i].name.len == 0)
        {
            return 0;
        }
    }
    return 1;
}

static void Eval_unify(Eval* self, Type param, Type arg, Dynarr_String names, Dynarr_Type* found)
{
    arg = Eval_expand(self, arg);
    for (int i = 0; i < names.len; i++)
    {
        if (String_eq(param.name, names.data[i]) && param.args.len == 0)
        {
            if (found->data[i].name.len == 0 && arg.is_ptr >= param.is_ptr)
            {
                arg.is_ptr -= param.is_ptr;
                arg.is_const = arg.is_const && !param.is_const;
                found->data[i] = arg;
            }
            return;
        }
    }
    if (!String_eq(param.name, arg.name) || param.is_ptr != arg.is_ptr || param.args.len != arg.args.len)
    {
        return;
    }
    for (int i = 0; i < param.args.len; i++)
    {
        Eval_unify(self, param.args.data[i], arg.args.data[i], names, found);
    }
}

Maybe_Type Eval_ret_type(Eval* self, Decl* func, Dynarr_Type args)
{
    Dynarr_Type known = (Dynarr_Type){ 0 };
    for (int i = 0; i < args.len; i++)
    {
        Maybe_Type arg = Maybe_just_Type(args.data[i]);
        if (self->current != 0)
        {
            arg = Eval_resolve(self, args.data[i]);
        }
        if (args.data[i].name.len == 0 || arg.kind == MaybeKind_Nothing)
        {
            return Type_erase(func->type[0], func->generics);
        }
        Dynarr_push_Type(&known, arg.value);
    }
    return Type_subst(func->type[0], func->generics, known);
}

void Eval_infer_ok(Eval* self, Expr* callee, Decl* func, Dynarr_Type args)
{
    int generic = self->current != 0 && self->current->generics.len > 0;
    int trait = func->path.len == 2 && Eval_find(self, DeclKind_Trait, func->path.data[0]) >= 0;
    for (int i = 0; i < args.len; i++)
    {
        if (args.data[i].name.len == 0 && (!generic || (!trait && !Eval_uses(func, func->generics.data[i]))))
        {
            Eval_error(self, callee->line, callee->span, "cannot find the type arg, write ::<...> for", func->generics.data[i]);
            return;
        }
    }
}

static int Eval_uses(Decl* func, String name)
{
    Dynarr_String names = (Dynarr_String){ 0 };
    Dynarr_push_String(&names, name);
    for (int i = 0; i < func->fields.len; i++)
    {
        if (Type_erase(func->fields.data[i].type, names).kind == MaybeKind_Nothing)
        {
            return 1;
        }
    }
    return 0;
}

String Inline_value(String code)
{
    code = String_trim(code);
    if (String_ends(code, ";"))
    {
        code.len--;
    }
    return code;
}

static int Inline_has_statements(String code)
{
    int depth = 0;

    for (int i = 0; i < code.len; i++)
    {
        char c = code.data[i];

        if (c == '"' || c == '\'')
        {
            for (i++; i < code.len && code.data[i] != c; i++)
            {
                if (code.data[i] == '\\')
                {
                    i++;
                }
            }
        }
        else if (c == '(' || c == '[' || c == '{')
        {
            depth++;
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            depth--;
        }
        else if (c == ';' && depth == 0)
        {
            return 1;
        }
    }

    return 0;
}

void Eval_inline_value(Eval* self, Expr* expr)
{
    if (Inline_has_statements(Inline_value(expr->text)))
    {
        Eval_error(self, expr->line, expr->span, "an inline value is one C expression; for statements use an inline func body, not", String_from_c(";"));
    }
}

void Eval_push_var(Eval* self, Maybe_Type type, String name, int line)
{
    Var var = (Var){ .type = type, .name = name, .line = line, .in_cond = self->cond_depth > 0, };
    Dynarr_push_Var(&self->vars, var);
}

int Eval_find_var(Eval* self, String name)
{
    int i = self->vars.len - 1;
    while (i >= 0)
    {
        if (String_eq(self->vars.data[i].name, name))
        {
            return i;
        }
        i--;
    }
    return -1;
}

void Eval_declare_ok(Eval* self, String name, int line)
{
    for (int i = self->scope; i < self->vars.len; i++)
    {
        if (String_eq(self->vars.data[i].name, name) && !(self->vars.data[i].in_cond && self->cond_depth > 0))
        {
            Eval_error(self, line, name, "already declared", name);
            return;
        }
    }
}

static void Eval_var(Eval* self, Decl* decl)
{
    Eval_declare_ok(self, decl->name, decl->line);
    Maybe_Type type = Eval_resolve(self, decl->type[0]);
    if (type.kind == MaybeKind_Just)
    {
        Eval_type_ok(self, type.value, decl->line);
    }
    if (decl->body != 0)
    {
        Eval_check(self, decl->line, decl->body->span, type, Eval_expr_to(self, decl->body, decl->type[0]));
    }
    Eval_push_var(self, type, decl->name, decl->line);
}

void Eval_snapshot(Eval* self, int line)
{
    if (self->stop_line == 0 || line > self->stop_line)
    {
        return;
    }
    self->seen = (Dynarr_Var){ 0 };
    self->seen.len = 0;
    for (int i = 0; i < self->vars.len; i++)
    {
        Dynarr_push_Var(&self->seen, self->vars.data[i]);
    }
}

static char* int_type(String text)
{
    int is_unsigned = 0;
    int longs = 0;
    for (int i = text.len - 1; i > 0 && String_has(String_from_c("uUlL"), text.data[i]); i--)
    {
        if (text.data[i] == 'u' || text.data[i] == 'U')
        {
            is_unsigned = 1;
        }
        else
        {
            longs++;
        }
    }
    char* types[6] = { "int", "long", "long long", "unsigned int", "unsigned long", "unsigned long long", };
    return types[is_unsigned * 3 + (longs < 2 ? longs : 2)];
}

Maybe_Type Eval_expr_to(Eval* self, Expr* expr, Type want)
{
    Type type = Eval_unalias(self, want);
    if (expr->kind == ExprKind_IntLit && String_is(expr->text, "0") && type.is_ptr == 0 && Eval_find(self, DeclKind_Struct, type.name) >= 0)
    {
        return Maybe_just_Type(Type_named("int"));
    }
    self->want = want;
    return Eval_expr(self, expr);
}

Maybe_Type Eval_expr(Eval* self, Expr* expr)
{
    Type want = self->want;
    self->want = (Type){ 0 };
    if (expr->kind == ExprKind_IntLit && String_is(expr->text, "0"))
    {
        return Maybe_nothing_Type();
    }
    switch (expr->kind)
    {
        case ExprKind_IntLit:
        return Maybe_just_Type(Type_named(int_type(expr->text)));
        case ExprKind_BoolLit:
        return Maybe_just_Type(Type_named("int"));
        case ExprKind_FloatLit:
        return Maybe_just_Type(Type_named((String_ends(expr->text, "f") || String_ends(expr->text, "F")) ? "float" : "double"));
        case ExprKind_CharLit:
        return Maybe_just_Type(Type_named("char"));
        case ExprKind_StringLit:
        return Maybe_just_Type((Type){ .name = String_from_c("char"), .is_ptr = 1, });
        case ExprKind_Path:
        return Eval_path(self, expr);
        case ExprKind_Unary:
        return Eval_unary(self, expr);
        case ExprKind_Binary:
        return Eval_binary(self, expr);
        case ExprKind_Postfix:
        Eval_writable(self, expr->lhs, Eval_expr(self, expr->lhs));
        return Eval_expr(self, expr->lhs);
        case ExprKind_Cond:
        return Eval_cond(self, expr, want);
        case ExprKind_Assign:
        return Eval_assign(self, expr);
        case ExprKind_Call:
        return Eval_call(self, expr, want);
        case ExprKind_Index:
        return Eval_index(self, expr);
        case ExprKind_Member:
        return Eval_member(self, expr);
        case ExprKind_StructLit:
        return Eval_struct_lit(self, expr);
        case ExprKind_Block:
        return Eval_block(self, expr);
        case ExprKind_Cast:
        return Eval_cast(self, expr);
        case ExprKind_Sizeof:
        return Eval_sizeof_expr(self, expr);
        case ExprKind_Type:
        return Eval_type_arg(self, expr);
        case ExprKind_Try:
        return Eval_try_expr(self, expr);
        case ExprKind_Do:
        return Eval_do_expr(self, expr, want);
        case ExprKind_ArrayLit:
        for (int i = 0; i < expr->args.len; i++)
        {
            Eval_expr(self, &expr->args.data[i]);
        }
        break;
        case ExprKind_Inline:
        Eval_inline_value(self, expr);
        break;
        default:
        break;
    }
    return Maybe_nothing_Type();
}

int Eval_type_path(Eval* self, Expr* expr)
{
    if (expr->kind != ExprKind_Path || expr->path.len != 1)
    {
        return 0;
    }
    String name = expr->path.data[0];
    return is_number(name) || String_is(name, "void") || Eval_find(self, DeclKind_Struct, name) >= 0 || Eval_find(self, DeclKind_Enum, name) >= 0 || Eval_find(self, DeclKind_Alias, name) >= 0 || (self->current != 0 && Slice_has_String(Dynarr_slice_String(&self->current->generics), name));
}

static Maybe_Type Eval_cast(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
    Eval_expr(self, expr->lhs);
    if (type.kind == MaybeKind_Just)
    {
        Eval_type_ok(self, type.value, expr->line);
    }
    return type;
}

static Maybe_Type Eval_type_arg(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
    if (type.kind == MaybeKind_Just)
    {
        Eval_type_ok(self, type.value, expr->line);
    }
    return Maybe_nothing_Type();
}

static Maybe_Type Eval_sizeof_expr(Eval* self, Expr* expr)
{
    if (expr->types.len > 0)
    {
        Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
        if (type.kind == MaybeKind_Just)
        {
            Eval_type_ok(self, type.value, expr->line);
        }
    }
    else if (!Eval_type_path(self, expr->lhs))
    {
        Eval_expr(self, expr->lhs);
    }
    return Maybe_just_Type(Type_named("unsigned long"));
}

static int is_compare(String op)
{
    return String_is(op, "==") || String_is(op, "!=") || String_is(op, "<") || String_is(op, ">") || String_is(op, "<=") || String_is(op, ">=") || String_is(op, "&&") || String_is(op, "||");
}

static Maybe_Type Eval_unary(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_unalias_maybe(self, Eval_expr(self, expr->lhs));
    if (String_is(expr->text, "!"))
    {
        return Maybe_just_Type(Type_named("int"));
    }
    if (type.kind == MaybeKind_Nothing)
    {
        return type;
    }
    if (String_is(expr->text, "++") || String_is(expr->text, "--"))
    {
        Eval_writable(self, expr->lhs, type);
    }
    if (String_is(expr->text, "&"))
    {
        type = Eval_expr(self, expr->lhs);
        type.value = Eval_expand(self, type.value);
        type.value.is_ptr++;
    }
    else if (String_is(expr->text, "*"))
    {
        if (type.value.is_ptr == 0)
        {
            Eval_expected(self, expr->line, expr->lhs->span, "expected a pointer", (String){ 0 }, Type_text(type.value));
            return Maybe_nothing_Type();
        }
        type.value.is_ptr--;
    }
    return type;
}

static Maybe_Type Eval_binary(Eval* self, Expr* expr)
{
    int try_ok = self->try_ok;
    Maybe_Type lhs = Eval_unalias_maybe(self, Eval_expr(self, expr->lhs));
    if (String_is(expr->text, "&&") || String_is(expr->text, "||"))
    {
        self->try_ok = 0;
    }
    Maybe_Type rhs = Eval_unalias_maybe(self, Eval_expr(self, expr->rhs));
    self->try_ok = try_ok;
    int both = lhs.kind == MaybeKind_Just && rhs.kind == MaybeKind_Just;
    if (both && lhs.value.is_ptr > 0 && rhs.value.is_ptr > 0 && String_is(expr->text, "-"))
    {
        Eval_check(self, expr->line, expr->span, lhs, rhs);
        return Maybe_just_Type(Type_named("long"));
    }
    if (both && lhs.value.is_ptr > 0 && Type_is_number(rhs.value) && (String_is(expr->text, "+") || String_is(expr->text, "-")))
    {
        return lhs;
    }
    if (both && Type_is_number(lhs.value) && rhs.value.is_ptr > 0 && String_is(expr->text, "+"))
    {
        return rhs;
    }
    Eval_check(self, expr->line, expr->span, lhs, rhs);
    if (is_compare(expr->text))
    {
        return Maybe_just_Type(Type_named("int"));
    }
    if (both && Type_is_number(lhs.value) && Type_is_number(rhs.value))
    {
        int shift = String_is(expr->text, "<<") || String_is(expr->text, ">>");
        return Maybe_just_Type(Type_promote((shift || Type_rank(lhs.value) >= Type_rank(rhs.value)) ? lhs.value : rhs.value));
    }
    return lhs;
}

static Maybe_Type Eval_cond(Eval* self, Expr* expr, Type want)
{
    int try_ok = self->try_ok;
    Eval_expr(self, expr->lhs);
    self->try_ok = 0;
    Maybe_Type a = Eval_expr_to(self, expr->rhs, want);
    if (want.name.len == 0 && a.kind == MaybeKind_Just)
    {
        want = a.value;
    }
    Maybe_Type b = Eval_expr_to(self, expr->other, want);
    self->try_ok = try_ok;
    Eval_check(self, expr->line, expr->span, a, b);
    if (a.kind == MaybeKind_Nothing)
    {
        return b;
    }
    return a;
}

void Eval_writable(Eval* self, Expr* target, Maybe_Type type)
{
    Maybe_Type open = Eval_unalias_maybe(self, type);
    if (open.kind == MaybeKind_Just && open.value.is_const && open.value.is_ptr == 0)
    {
        Eval_error(self, target->line, target->span, "cannot change a const", target->span);
    }
}

static Maybe_Type Eval_assign(Eval* self, Expr* expr)
{
    Maybe_Type lhs = Eval_expr(self, expr->lhs);
    Maybe_Type rhs = Eval_expr_to(self, expr->rhs, lhs.kind == MaybeKind_Just ? lhs.value : (Type){ 0 });
    Maybe_Type open = Eval_unalias_maybe(self, lhs);
    Eval_writable(self, expr->lhs, lhs);
    if (!String_is(expr->text, "=") && open.kind == MaybeKind_Just && open.value.is_ptr > 0)
    {
        return lhs;
    }
    Eval_check(self, expr->line, expr->span, lhs, rhs);
    return lhs;
}

static Maybe_Type Eval_path(Eval* self, Expr* expr)
{
    String last = expr->path.data[expr->path.len - 1];
    if (expr->path.len == 1)
    {
        int var = Eval_find_var(self, last);
        if (var >= 0)
        {
            return self->vars.data[var].type;
        }
        int global = Eval_find(self, DeclKind_Var, last);
        if (global >= 0)
        {
            return Maybe_just_Type(self->decls.data[global].type[0]);
        }
    }
    if (expr->path.len == 2 && Eval_is_enum_member(self, expr->path.data[0], last))
    {
        Type type = (Type){ .name = expr->path.data[0], };
        return Maybe_just_Type(type);
    }
    if (Eval_find_macro(self, expr->path) >= 0)
    {
        Decl* macro = &self->decls.data[Eval_find_macro(self, expr->path)];
        if (macro->is_elc && macro->has_params)
        {
            Eval_error(self, expr->line, expr->span, "no args to a macro with params", macro->name);
        }
        else if (macro->is_elc)
        {
            return Eval_macro_expand(self, expr, macro);
        }
        else if (!macro->has_params)
        {
            return Eval_define_type(self, macro);
        }
        return Maybe_nothing_Type();
    }
    int func = Eval_find_call(self, expr->path);
    if (func < 0 && self->current->is_lambda && self->current->path.len > 1)
    {
        Eval_lambda_error(self, expr, last);
    }
    else if (func < 0)
    {
        Eval_unknown(self, expr->line, expr->span, "unknown name", expr->path);
    }
    if (func >= 0 && self->decls.data[func].generics.len == 0)
    {
        return Maybe_just_Type(Eval_func_type(&self->decls.data[func]));
    }
    return Maybe_nothing_Type();
}

Type Eval_func_type(Decl* decl)
{
    Type type = Type_named("func");
    if (decl->type != 0)
    {
        Dynarr_push_Type(&type.args, decl->type[0]);
    }
    else
    {
        Dynarr_push_Type(&type.args, Type_named("void"));
    }
    for (int i = 0; i < decl->fields.len; i++)
    {
        Dynarr_push_Type(&type.args, decl->fields.data[i].type);
    }
    return type;
}

static void Eval_lambda_error(Eval* self, Expr* expr, String name)
{
    Dynarr_String owner = self->current->path;
    owner.len--;
    Dynarr_push_Diag(&self->diags, (Diag){ .file = self->file, .line = expr->line, .span = expr->span, .msg = "unknown name", .name = name, .join = ", a lambda sees no locals of", .other = Eval_join(owner, "::"), });
}

static int Eval_macro_param(Decl* macro, String name)
{
    for (int i = 0; i < macro->names.len; i++)
    {
        if (String_eq(macro->names.data[i], name))
        {
            return i;
        }
    }
    return -1;
}

static void Eval_macro_arg(Buf* out, Expr* expr, Decl* macro, String name)
{
    if (macro->is_variadic && String_is(name, "__VA_ARGS__"))
    {
        for (int i = macro->names.len; i < expr->args.len; i++)
        {
            if (i > macro->names.len)
            {
                Buf_add(out, ", ");
            }
            Buf_add_str(out, expr->args.data[i].span);
        }
        return;
    }
    Buf_add_str(out, expr->args.data[Eval_macro_param(macro, name)].span);
}

static int Eval_is_macro_param(Decl* macro, Token tok)
{
    return tok.kind == TokenKind_Ident && (Eval_macro_param(macro, tok.text) >= 0 || (macro->is_variadic && String_is(tok.text, "__VA_ARGS__")));
}

static void Eval_macro_quote(Buf* out, Expr* expr, Decl* macro, String name)
{
    Buf arg = (Buf){ 0 };
    Eval_macro_arg(&arg, expr, macro, name);
    Buf_add_char(out, '"');
    for (int i = 0; i < arg.len; i++)
    {
        if (arg.data[i] == '"' || arg.data[i] == '\\')
        {
            Buf_add_char(out, '\\');
        }
        Buf_add_char(out, arg.data[i]);
    }
    Buf_add_char(out, '"');
}

static Buf Eval_macro_text(Decl* macro, Expr* expr)
{
    Buf body = (Buf){ 0 };
    for (int i = 0; i < macro->code.len; i++)
    {
        if (macro->code.data[i] == '\\' && i + 1 < macro->code.len && macro->code.data[i + 1] == '\n')
        {
            Buf_add_char(&body, ' ');
            i++;
        }
        else
        {
            Buf_add_char(&body, macro->code.data[i]);
        }
    }
    Buf_add_char(&body, ' ');
    Buf out = (Buf){ 0 };
    Lexer lexer = Lexer_new(body.data);
    Token tok = Lexer_next(&lexer);
    Token next = Lexer_next(&lexer);
    char* end = body.data;
    int glue = 0;
    while (tok.kind != TokenKind_End)
    {
        String space = (String){ .data = end, .len = tok.text.data - end, };
        if (String_is(tok.text, "#") && String_is(next.text, "#") && next.text.data == tok.text.data + 1)
        {
            glue = 1;
            end = next.text.data + 1;
            tok = Lexer_next(&lexer);
            next = Lexer_next(&lexer);
            continue;
        }
        if (!glue)
        {
            Buf_add_str(&out, space);
        }
        glue = 0;
        if (String_is(tok.text, "#") && Eval_is_macro_param(macro, next))
        {
            Eval_macro_quote(&out, expr, macro, next.text);
            end = next.text.data + next.text.len;
            tok = Lexer_next(&lexer);
            next = Lexer_next(&lexer);
            continue;
        }
        if (Eval_is_macro_param(macro, tok))
        {
            Eval_macro_arg(&out, expr, macro, tok.text);
        }
        else
        {
            Buf_add_str(&out, tok.text);
        }
        end = tok.text.data + tok.text.len;
        tok = next;
        next = Lexer_next(&lexer);
    }
    Buf_add_char(&out, ' ');
    return out;
}

static Maybe_Type Eval_macro_expand(Eval* self, Expr* expr, Decl* macro)
{
    if (self->macro_depth >= 64)
    {
        Eval_error(self, expr->line, expr->span, "macro uses itself", macro->name);
        return Maybe_nothing_Type();
    }
    if (!Eval_macro_replace(self, expr, macro))
    {
        return Maybe_nothing_Type();
    }
    self->macro_depth++;
    Maybe_Type type = Eval_expr(self, expr);
    self->macro_depth--;
    return type;
}

static int Eval_macro_replace(Eval* self, Expr* expr, Decl* macro)
{
    Buf text = Eval_macro_text(macro, expr);
    Lexer lexer = Lexer_new(text.data);
    lexer.line = expr->line;
    Parser parser = (Parser){ .lexer = lexer, };
    parser.token = Lexer_next(&parser.lexer);
    Expr value = Parser_expr(&parser);
    if (parser.lexer.error != 0 || parser.diags.len > 0 || parser.token.kind != TokenKind_End)
    {
        Eval_error(self, expr->line, expr->span, "no expression from macro", macro->name);
        return 0;
    }
    value.span = expr->span;
    (*expr) = value;
    return 1;
}

static void Eval_define_text(Eval* self, Decl* decl)
{
    Buf text = (Buf){ 0 };
    Buf_add_str(&text, decl->code);
    Buf_add_char(&text, ' ');
    Lexer lexer = Lexer_new(text.data);
    Token last = Lexer_next(&lexer);
    Token tok = Lexer_next(&lexer);
    int attr = 0;
    while (tok.kind != TokenKind_End)
    {
        Token next = Lexer_next(&lexer);
        if (String_is(last.text, "[") && String_is(tok.text, "["))
        {
            attr = 1;
        }
        else if (String_is(last.text, "]") && String_is(tok.text, "]"))
        {
            attr = 0;
        }
        else if (!attr && String_is(tok.text, "::") && last.kind == TokenKind_Ident && next.kind == TokenKind_Ident)
        {
            int at = last.text.data - text.data;
            String path = (String){ .data = decl->code.data + at, .len = next.text.data + next.text.len - last.text.data, };
            Buf c_name = (Buf){ 0 };
            Buf_add_str(&c_name, last.text);
            Buf_add_char(&c_name, '_');
            Buf_add_str(&c_name, next.text);
            Diag diag = (Diag){ .file = self->file, .line = decl->line, .span = path, .msg = "C does not know", .name = path, .join = "in a #define; use #macro, or the C name", .other = Buf_text(c_name), };
            Dynarr_push_Diag(&self->diags, diag);
            return;
        }
        last = tok;
        tok = next;
    }
}

static Maybe_Type Eval_define_type(Eval* self, Decl* decl)
{
    Buf text = (Buf){ 0 };
    Buf_add_str(&text, decl->code);
    Buf_add_char(&text, ' ');
    Lexer lexer = Lexer_new(text.data);
    for (Token tok = Lexer_next(&lexer); tok.kind != TokenKind_End; tok = Lexer_next(&lexer))
    {
        if (tok.kind == TokenKind_Ident)
        {
            return Maybe_nothing_Type();
        }
    }
    Parser parser = (Parser){ .lexer = Lexer_new(text.data), };
    parser.token = Lexer_next(&parser.lexer);
    Expr value = Parser_expr(&parser);
    if (parser.lexer.error != 0 || parser.diags.len > 0 || parser.token.kind != TokenKind_End)
    {
        return Maybe_nothing_Type();
    }
    return Eval_expr(self, &value);
}

static Dynarr_Maybe_Type Eval_args(Eval* self, Expr* expr, Decl* func)
{
    Dynarr_Maybe_Type types = (Dynarr_Maybe_Type){ 0 };
    for (int i = 0; i < expr->args.len; i++)
    {
        Maybe_Type want = Maybe_nothing_Type();
        if (func != 0 && i < func->fields.len)
        {
            want = Type_erase(func->fields.data[i].type, func->generics);
        }
        Maybe_Type got = Eval_expr_to(self, &expr->args.data[i], want.kind == MaybeKind_Just ? want.value : (Type){ 0 });
        if (got.kind == MaybeKind_Just)
        {
            got.value = Eval_expand(self, got.value);
        }
        Dynarr_push_Maybe_Type(&types, got);
        if (func != 0 && i < func->fields.len)
        {
            Eval_check(self, expr->args.data[i].line, expr->args.data[i].span, want, got);
        }
    }
    return types;
}

static Maybe_Type Eval_macro_call(Eval* self, Expr* expr, Decl* macro)
{
    if (macro->has_params && macro->names.len != expr->args.len && !(macro->is_variadic && expr->args.len >= macro->names.len))
    {
        Eval_count(self, expr->line, expr->span, "wrong number of args to", macro->name, Eval_count_text(macro->names.len), expr->args.len);
    }
    else if (macro->is_elc && !macro->has_params)
    {
        Eval_error(self, expr->line, expr->span, "args to a macro without params", macro->name);
    }
    else if (macro->is_elc)
    {
        return Eval_macro_expand(self, expr, macro);
    }
    for (int i = 0; i < expr->args.len; i++)
    {
        if (!Eval_type_path(self, &expr->args.data[i]))
        {
            Eval_expr(self, &expr->args.data[i]);
        }
    }
    return Maybe_nothing_Type();
}

static Maybe_Type Eval_call_value(Eval* self, Expr* expr, Maybe_Type callee)
{
    if (callee.kind == MaybeKind_Nothing || !Type_is_func(callee.value) || callee.value.is_ptr > 0)
    {
        Eval_args(self, expr, 0);
        return Maybe_nothing_Type();
    }
    Type func = callee.value;
    if (func.args.len - 1 != expr->args.len)
    {
        Eval_count(self, expr->line, expr->span, "wrong number of args to", expr->lhs->span, Eval_count_text(func.args.len - 1), expr->args.len);
    }
    for (int i = 0; i < expr->args.len; i++)
    {
        Maybe_Type got = Eval_expr(self, &expr->args.data[i]);
        if (i + 1 < func.args.len)
        {
            Eval_check(self, expr->line, expr->args.data[i].span, Maybe_just_Type(func.args.data[i + 1]), got);
        }
    }
    return Maybe_just_Type(func.args.data[0]);
}

static Maybe_Type Eval_no_impl(Eval* self, Expr* expr, Decl* member)
{
    Maybe_Type type = Eval_trait_self(self, expr, member);
    if (type.kind == MaybeKind_Just && Eval_generic(self, type.value.name) < 0)
    {
        Diag diag = (Diag){ .file = self->file, .line = expr->line, .span = expr->lhs->span, .msg = "no impl of", .name = member->path.data[0], .join = "for", .other = Type_text(type.value), };
        Dynarr_push_Diag(&self->diags, diag);
    }
    else if (type.kind == MaybeKind_Nothing)
    {
        Eval_error(self, expr->line, expr->lhs->span, "cannot tell Self from the args of", expr->lhs->span);
    }
    Eval_args(self, expr, 0);
    return Maybe_nothing_Type();
}

static Maybe_Type Eval_call(Eval* self, Expr* expr, Type want)
{
    Expr* callee = expr->lhs;
    if (callee->kind != ExprKind_Path || (callee->path.len == 1 && (Eval_find_var(self, callee->path.data[0]) >= 0 || Eval_find(self, DeclKind_Var, callee->path.data[0]) >= 0)))
    {
        return Eval_call_value(self, expr, Eval_unalias_maybe(self, Eval_expr(self, callee)));
    }
    String name = callee->path.data[callee->path.len - 1];
    int index = Eval_find_call(self, callee->path);
    if (index < 0 && Eval_find_macro(self, callee->path) >= 0)
    {
        return Eval_macro_call(self, expr, &self->decls.data[Eval_find_macro(self, callee->path)]);
    }
    if (index < 0)
    {
        Eval_unknown(self, expr->line, callee->span, "unknown func", callee->path);
        Eval_args(self, expr, 0);
        return Maybe_nothing_Type();
    }
    int impl = Eval_trait_impl(self, expr, &self->decls.data[index]);
    if (impl >= 0)
    {
        index = impl;
    }
    else if (Eval_is_member(&self->decls.data[index], callee->path.data[0]))
    {
        return Eval_no_impl(self, expr, &self->decls.data[index]);
    }
    Decl* func = &self->decls.data[index];
    if (func->fields.len != expr->args.len && !(func->is_variadic && expr->args.len > func->fields.len))
    {
        Eval_count(self, expr->line, expr->span, "wrong number of args to", name, func->is_variadic ? Eval_at_least_text(func->fields.len) : Eval_count_text(func->fields.len), expr->args.len);
    }
    Dynarr_Maybe_Type types = Eval_args(self, expr, func);
    Eval_format_ok(self, expr, func, name, types);
    Dynarr_Type args = Eval_type_args(self, callee, func, types);
    Eval_want_args(self, callee, func, &args, want);
    Eval_generic_args_ok(self, expr, func, types, args);
    Eval_infer_ok(self, callee, func, args);
    Eval_bounds_ok(self, callee, func, args);
    if (func->type == 0)
    {
        return Maybe_just_Type(Type_named("void"));
    }
    return Eval_ret_type(self, func, args);
}

static int Eval_format_param(Decl* func, String name)
{
    if (!func->is_variadic || func->fields.len == 0 || String_find(name, String_from_c("scanf")) >= 0 || !String_is_any(func->fields.data[func->fields.len - 1].name, "format fmt __format __fmt"))
    {
        return -1;
    }
    return func->fields.len - 1;
}

static void Eval_format_kinds(String format, Buf* kinds)
{
    for (int i = 0; i < format.len; i++)
    {
        if (format.data[i] == '\\')
        {
            i++;
            continue;
        }
        if (format.data[i] != '%' || i + 1 >= format.len)
        {
            continue;
        }
        i++;
        if (format.data[i] == '%')
        {
            continue;
        }
        while (i < format.len && String_has(String_from_c("-+ #0123456789.*'"), format.data[i]))
        {
            if (format.data[i] == '*')
            {
                Buf_add_char(kinds, 'i');
            }
            i++;
        }
        String rest = String_sub(format, i, format.len);
        int size = 0;
        if (String_starts(rest, String_from_c("hh")) || String_starts(rest, String_from_c("ll")))
        {
            size = rest.data[0] == 'l' ? 2 : 0;
            i += 2;
        }
        else if (rest.len > 0 && String_has(String_from_c("hlzjtqL"), rest.data[0]))
        {
            size = rest.data[0] == 'h' ? 0 : (rest.data[0] == 'q' ? 2 : (rest.data[0] == 'L' ? 3 : 1));
            i++;
        }
        char c = i < format.len ? format.data[i] : 0;
        if (c != 0 && String_has(String_from_c("diouxX"), c))
        {
            Buf_add_char(kinds, size == 3 ? '?' : (size == 2 ? 'L' : (size == 1 ? 'l' : 'i')));
        }
        else if (c != 0 && String_has(String_from_c("fFeEgGaA"), c))
        {
            Buf_add_char(kinds, size == 3 ? 'D' : 'd');
        }
        else if (c == 'c' || c == 's')
        {
            Buf_add_char(kinds, size == 1 ? '?' : (c == 'c' ? 'i' : 's'));
        }
        else if (c == 'p' || c == 'n')
        {
            Buf_add_char(kinds, 'p');
        }
        else
        {
            Buf_add_char(kinds, '!');
            return;
        }
    }
}

static char Eval_format_kind(Eval* self, Type type)
{
    if (Type_is_func(type))
    {
        return 'p';
    }
    if (type.is_ptr > 0)
    {
        return (type.is_ptr == 1 && String_ends(type.name, "char")) ? 's' : 'p';
    }
    if (Eval_find(self, DeclKind_Enum, type.name) >= 0)
    {
        return 'i';
    }
    if (Eval_find(self, DeclKind_Struct, type.name) >= 0)
    {
        return 'x';
    }
    if (!is_number(type.name))
    {
        return 0;
    }
    if (String_find(type.name, String_from_c("double")) >= 0 || String_is(type.name, "float"))
    {
        return String_is(type.name, "long double") ? 'D' : 'd';
    }
    if (String_find(type.name, String_from_c("long long")) >= 0)
    {
        return 'L';
    }
    return String_find(type.name, String_from_c("long")) >= 0 ? 'l' : 'i';
}

static String Eval_format_want(char kind)
{
    switch (kind)
    {
        case 'l':
        return String_from_c("long");
        case 'L':
        return String_from_c("long long");
        case 'd':
        return String_from_c("double");
        case 'D':
        return String_from_c("long double");
        case 's':
        return String_from_c("char*");
        case 'p':
        return String_from_c("a pointer");
        default:
        return String_from_c("int");
    }
}

void Eval_format_ok(Eval* self, Expr* expr, Decl* func, String name, Dynarr_Maybe_Type types)
{
    int index = Eval_format_param(func, name);
    if (index < 0 || index >= expr->args.len || expr->args.data[index].kind != ExprKind_StringLit)
    {
        return;
    }
    Expr* format = &expr->args.data[index];
    Buf kinds = (Buf){ 0 };
    int arg = index + 1;
    Eval_format_kinds(String_sub(format->text, 1, format->text.len - 1), &kinds);
    for (int i = 0; i < kinds.len; i++)
    {
        char want = kinds.data[i];
        arg = index + 1 + i;
        if (want == '!')
        {
            {
                Buf_free(&kinds);
                return;
            }
        }
        if (arg >= expr->args.len)
        {
            Eval_count(self, format->line, format->span, "too few args for the format", format->span, Eval_count_text(kinds.len), expr->args.len - index - 1);
            {
                Buf_free(&kinds);
                return;
            }
        }
        Maybe_Type got = types.data[arg];
        char kind = got.kind == MaybeKind_Just ? Eval_format_kind(self, got.value) : 0;
        if (want == '?' || kind == 0 || kind == want || (want == 'p' && kind == 's'))
        {
            continue;
        }
        Diag diag = (Diag){ .file = self->file, .line = expr->args.data[arg].line, .span = expr->args.data[arg].span, .msg = "the format expected", .name = Eval_format_want(want), .join = ", got", .other = Type_text(got.value), };
        Dynarr_push_Diag(&self->diags, diag);
    }
    arg = index + 1 + kinds.len;
    if (arg < expr->args.len)
    {
        Eval_count(self, expr->args.data[arg].line, expr->args.data[arg].span, "too many args for the format", format->span, Eval_count_text(kinds.len), expr->args.len - index - 1);
    }
    Buf_free(&kinds);
}

Maybe_Type Eval_field_type(Eval* self, Type owner, String name, int line)
{
    Type kept = Eval_expand(self, owner);
    owner = Eval_unalias(self, owner);
    if (String_eq(kept.name, owner.name))
    {
        owner.args = kept.args;
    }
    int index = Eval_find(self, DeclKind_Struct, owner.name);
    if (index < 0 && self->has_c && !Type_is_number(owner) && owner.is_ptr <= 1)
    {
        return Maybe_nothing_Type();
    }
    if (index < 0)
    {
        Eval_expected(self, line, name, "expected a struct", (String){ 0 }, Type_text(owner));
        return Maybe_nothing_Type();
    }
    Decl* decl = &self->decls.data[index];
    for (int i = 0; i < decl->fields.len; i++)
    {
        Field field = decl->fields.data[i];
        if (String_eq(field.name, name))
        {
            return Type_subst(field.type, decl->generics, owner.args);
        }
    }
    int anon = Eval_anon_of(self, decl, name);
    if (anon >= 0)
    {
        Maybe_Type inner = Type_subst(decl->fields.data[anon].type, decl->generics, owner.args);
        if (inner.kind == MaybeKind_Just)
        {
            return Eval_field_type(self, inner.value, name, line);
        }
        return inner;
    }
    Eval_error(self, line, name, "no field", name);
    return Maybe_nothing_Type();
}

static int Eval_has_field(Decl* decl, String name)
{
    for (int i = 0; i < decl->fields.len; i++)
    {
        if (String_eq(decl->fields.data[i].name, name))
        {
            return 1;
        }
    }
    return 0;
}

int Eval_anon_of(Eval* self, Decl* decl, String name)
{
    if (Eval_has_field(decl, name))
    {
        return -1;
    }
    for (int i = 0; i < decl->fields.len; i++)
    {
        int inner = Eval_find(self, DeclKind_Struct, decl->fields.data[i].type.name);
        if (decl->fields.data[i].is_anon && inner >= 0 && Eval_has_field(&self->decls.data[inner], name))
        {
            return i;
        }
    }
    return -1;
}

static Maybe_Type Eval_member(Eval* self, Expr* expr)
{
    Maybe_Type owner = Eval_expr(self, expr->lhs);
    if (owner.kind == MaybeKind_Nothing)
    {
        return owner;
    }
    return Eval_field_type(self, owner.value, expr->text, expr->line);
}

static Maybe_Type Eval_struct_lit(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
    if (type.kind == MaybeKind_Just)
    {
        Eval_type_ok(self, type.value, expr->line);
    }
    for (int i = 0; i < expr->fields.len; i++)
    {
        FieldInit init = expr->fields.data[i];
        Maybe_Type want = Maybe_nothing_Type();
        if (type.kind == MaybeKind_Just)
        {
            want = Eval_field_type(self, type.value, init.name, expr->line);
        }
        Maybe_Type got = Eval_expr_to(self, init.value, want.kind == MaybeKind_Just ? want.value : (Type){ 0 });
        Eval_check(self, expr->line, init.value->span, want, got);
    }
    return type;
}

static Maybe_Type Eval_index(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_unalias_maybe(self, Eval_expr(self, expr->lhs));
    Maybe_Type at = Eval_expr(self, expr->rhs);
    if (at.kind == MaybeKind_Just && !Type_is_number(at.value))
    {
        Eval_expected(self, expr->line, expr->rhs->span, "expected a number as the index", (String){ 0 }, Type_text(at.value));
    }
    if (type.kind == MaybeKind_Nothing)
    {
        return type;
    }
    if (type.value.is_ptr == 0)
    {
        return Eval_index_at(self, expr, type.value);
    }
    Type kept = Eval_expand(self, Eval_expr(self, expr->lhs).value);
    if (kept.is_ptr > 0)
    {
        type.value = kept;
    }
    type.value.is_ptr--;
    return type;
}

static Maybe_Type Eval_index_at(Eval* self, Expr* expr, Type type)
{
    int at = Eval_index_func(self, type);
    if (at < 0)
    {
        Eval_error(self, expr->line, expr->lhs->span, "cannot index", type.name);
        return Maybe_nothing_Type();
    }
    Decl* func = &self->decls.data[at];
    Maybe_Type ret = Type_subst(func->type[0], func->generics, type.args);
    if (ret.kind == MaybeKind_Just)
    {
        ret.value.is_ptr--;
    }
    return ret;
}

int Eval_index_func(Eval* self, Type type)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String(&path, type.name);
    Dynarr_push_String(&path, String_from_c("at"));
    int at = Eval_find_func(self, path);
    if (at < 0 || !String_is(self->decls.data[at].trait, "Index") || self->decls.data[at].type == 0)
    {
        return -1;
    }
    return at;
}

Maybe_Type Eval_block(Eval* self, Expr* expr)
{
    int vars_len = self->vars.len;
    int scope = self->scope;
    if (self->body_scope)
    {
        self->body_scope = 0;
    }
    else
    {
        self->scope = vars_len;
    }
    Eval_directives_ok(self, expr);
    for (int i = 0; i < expr->stats.len; i++)
    {
        Eval_snapshot(self, expr->stats.data[i].line);
        Eval_stat(self, &expr->stats.data[i]);
        if (expr->stats.data[i].kind == StatKind_Decl || expr->stats.data[i].kind == StatKind_Directive)
        {
            Eval_snapshot(self, expr->stats.data[i].line);
        }
    }
    self->vars.len = vars_len;
    self->scope = scope;
    return Maybe_just_Type(Type_named("void"));
}

static String Eval_directive_word(String text)
{
    int start = 1;
    int end = 0;
    while (start < text.len && (text.data[start] == ' ' || text.data[start] == '\t'))
    {
        start++;
    }
    end = start;
    while (end < text.len && text.data[end] >= 'a' && text.data[end] <= 'z')
    {
        end++;
    }
    return String_sub(text, start, end);
}

void Eval_directives_ok(Eval* self, Expr* block)
{
    Dynarr_Statp open = (Dynarr_Statp){ 0 };
    Dynarr_int has_else = (Dynarr_int){ 0 };
    for (int i = 0; i < block->stats.len; i++)
    {
        Stat* stat = &block->stats.data[i];
        String word = stat->kind == StatKind_Directive ? Eval_directive_word(stat->text) : (String){ 0 };
        if (String_is_any(word, "if ifdef ifndef"))
        {
            Dynarr_push_Statp(&open, stat);
            Dynarr_push_int(&has_else, 0);
        }
        else if (String_is_any(word, "elif else endif") && open.len == 0)
        {
            Eval_error(self, stat->line, stat->text, "no #if before", stat->text);
        }
        else if (String_is_any(word, "elif else") && has_else.data[has_else.len - 1])
        {
            Eval_error(self, stat->line, stat->text, "comes after #else:", stat->text);
        }
        else if (String_is(word, "else"))
        {
            has_else.data[has_else.len - 1] = 1;
        }
        else if (String_is(word, "endif"))
        {
            open.len--;
            has_else.len--;
        }
    }
    for (int i = 0; i < open.len; i++)
    {
        Eval_error(self, open.data[i]->line, open.data[i]->text, "no #endif in the block for", open.data[i]->text);
    }
    Dynarr_free_Statp(&open);
    Dynarr_free_int(&has_else);
}

int Eval_try_kind(Type type)
{
    if (type.is_ptr > 0)
    {
        return 0;
    }
    if (String_is(type.name, "Maybe") && type.args.len == 1)
    {
        return 1;
    }
    return (String_is(type.name, "Result") && type.args.len == 2) ? 2 : 0;
}

Maybe_Type Eval_try_expr(Eval* self, Expr* expr)
{
    int try_ok = self->try_ok;
    Maybe_Type got = Eval_unalias_maybe(self, Eval_expr(self, expr->lhs));
    self->try_ok = try_ok;
    if (!self->try_ok)
    {
        Eval_error(self, expr->line, expr->span, "? only goes in a statement, a declaration or a return, not in a condition, a loop, a defer or after && || ?:", expr->span);
    }
    if (got.kind == MaybeKind_Nothing)
    {
        return got;
    }
    int kind = Eval_try_kind(got.value);
    if (kind == 0)
    {
        Diag diag = (Diag){ .file = self->file, .line = expr->line, .span = expr->span, .msg = "? expected a Maybe or a Result", .join = ", got", .other = Type_text(got.value), };
        Dynarr_push_Diag(&self->diags, diag);
        return Maybe_nothing_Type();
    }
    Maybe_Type ret = Maybe_nothing_Type();
    if (self->current != 0 && self->current->type != 0)
    {
        ret = Eval_unalias_maybe(self, Eval_resolve(self, self->current->type[0]));
    }
    else if (self->current != 0)
    {
        ret = Maybe_just_Type(Type_named("void"));
    }
    if (ret.kind == MaybeKind_Just && (Eval_try_kind(ret.value) != kind || (kind == 2 && !Type_same(ret.value.args.data[1], got.value.args.data[1]))))
    {
        Diag diag = (Diag){ .file = self->file, .line = expr->line, .span = expr->span, .msg = kind == 1 ? "? returns its Nothing, so the func must return a Maybe" : "? returns its Fail, so the func must return a Result with the same error", .join = ", got", .other = Type_text(ret.value), };
        Dynarr_push_Diag(&self->diags, diag);
    }
    return Maybe_just_Type(got.value.args.data[0]);
}

Maybe_Type Eval_stat(Eval* self, Stat* stat)
{
    int try_ok = self->try_ok;
    int do_jump = self->do_jump;
    Expr* do_here = self->do_here;
    self->try_ok = (stat->kind == StatKind_Expr || stat->kind == StatKind_Decl || stat->kind == StatKind_Return || stat->kind == StatKind_Yield) && !self->in_for_init && self->in_defer == 0;
    Eval_do_stat(self, stat);
    Maybe_Type type = Eval_stat_kind(self, stat);
    self->try_ok = try_ok;
    self->do_jump = do_jump;
    self->do_here = do_here;
    return type;
}

static Maybe_Type Eval_stat_kind(Eval* self, Stat* stat)
{
    if (stat->kind == StatKind_Expr)
    {
        return Eval_expr(self, stat->expr);
    }
    if (stat->kind == StatKind_Decl && String_is(stat->text, "<-"))
    {
        Eval_bind(self, stat);
    }
    else if (stat->kind == StatKind_Decl)
    {
        Eval_var(self, stat->decl);
    }
    else if (stat->kind == StatKind_Yield)
    {
        Eval_yield(self, stat);
    }
    else if (stat->kind == StatKind_For)
    {
        int jump_out = self->jump_out;
        self->jump_out = 0;
        Eval_for_stat(self, stat);
        self->jump_out = jump_out;
    }
    else if (stat->kind == StatKind_Defer)
    {
        Eval_defer(self, stat);
    }
    else if ((stat->kind == StatKind_Break || stat->kind == StatKind_Continue) && self->jump_out)
    {
        Eval_error(self, stat->line, String_from_c(""), "cannot leave a defer with", String_from_c(stat->kind == StatKind_Break ? "break" : "continue"));
    }
    else if (stat->kind == StatKind_Case)
    {
        Eval_expr(self, stat->expr);
    }
    else if (stat->kind == StatKind_If || stat->kind == StatKind_While || stat->kind == StatKind_Switch)
    {
        int jump_out = self->jump_out;
        if (stat->kind != StatKind_If)
        {
            self->jump_out = 0;
        }
        if (stat->init != 0)
        {
            Eval_if_var(self, stat);
        }
        else
        {
            Eval_expr(self, stat->expr);
            Eval_block(self, stat->body);
        }
        self->jump_out = jump_out;
        if (stat->other != 0)
        {
            Eval_stat(self, stat->other);
        }
    }
    else if (stat->kind == StatKind_Return)
    {
        Eval_ret(self, stat);
    }
    else if (stat->kind == StatKind_Directive)
    {
        String word = Eval_directive_word(stat->text);
        self->cond_depth += String_is_any(word, "if ifdef ifndef") - String_is(word, "endif");
        if (stat->decl != 0)
        {
            Maybe_Type type = stat->decl->has_params ? Maybe_nothing_Type() : Eval_define_type(self, stat->decl);
            Eval_push_var(self, type, stat->decl->name, stat->line);
        }
    }
    return Maybe_just_Type(Type_named("void"));
}

static void Eval_if_var(Eval* self, Stat* stat)
{
    Decl* decl = stat->init->decl;
    int vars_len = self->vars.len;
    int scope = self->scope;
    if (!String_is(stat->text, "<-"))
    {
        int try_ok = self->try_ok;
        self->scope = vars_len;
        self->try_ok = self->in_defer == 0;
        Eval_var(self, decl);
        self->try_ok = try_ok;
        Eval_snapshot(self, decl->line);
        Eval_block(self, stat->body);
        self->vars.len = vars_len;
        self->scope = scope;
        return;
    }
    Maybe_Type type = Eval_resolve(self, decl->type[0]);
    Maybe_Type got = Eval_unalias_maybe(self, Eval_expr(self, decl->body->lhs));
    if (type.kind == MaybeKind_Just)
    {
        Eval_type_ok(self, type.value, decl->line);
    }
    if (got.kind == MaybeKind_Just && Eval_try_kind(got.value) == 0)
    {
        Eval_expected(self, decl->line, decl->body->span, "<- expected a Maybe or a Result", (String){ 0 }, Type_text(got.value));
    }
    else if (got.kind == MaybeKind_Just)
    {
        Eval_check(self, decl->line, decl->body->span, type, Maybe_just_Type(got.value.args.data[0]));
    }
    self->scope = vars_len;
    Eval_push_var(self, type, decl->name, decl->line);
    Eval_snapshot(self, decl->line);
    Eval_block(self, stat->body);
    self->vars.len = vars_len;
    self->scope = scope;
}

static void Eval_for_stat(Eval* self, Stat* stat)
{
    int vars_len = self->vars.len;
    int scope = self->scope;
    self->scope = vars_len;
    if (stat->init != 0)
    {
        self->in_for_init = 1;
        Eval_stat(self, stat->init);
        self->in_for_init = 0;
        Eval_snapshot(self, stat->line);
    }
    if (stat->expr != 0)
    {
        Eval_expr(self, stat->expr);
    }
    if (stat->step != 0)
    {
        Eval_expr(self, stat->step);
    }
    Eval_block(self, stat->body);
    self->vars.len = vars_len;
    self->scope = scope;
}

static void Eval_defer(Eval* self, Stat* stat)
{
    int jump_out = self->jump_out;
    self->in_defer++;
    self->jump_out = 1;
    Eval_stat(self, stat->other);
    self->in_defer--;
    self->jump_out = jump_out;
}

static void Eval_ret(Eval* self, Stat* stat)
{
    if (self->in_defer > 0)
    {
        Eval_error(self, stat->line, String_from_c(""), "cannot leave a defer with", String_from_c("return"));
    }
    Maybe_Type want = Maybe_just_Type(Type_named("void"));
    Maybe_Type got = Maybe_just_Type(Type_named("void"));
    String span = (String){ 0 };
    if (self->current->type != 0)
    {
        want = Eval_resolve(self, self->current->type[0]);
    }
    if (stat->expr != 0)
    {
        got = Eval_expr_to(self, stat->expr, self->current->type != 0 ? self->current->type[0] : (Type){ 0 });
        span = stat->expr->span;
    }
    Eval_check(self, stat->line, span, want, got);
}

Expr* Eval_do_place(Eval* self, Stat* stat)
{
    Expr* value = 0;
    if (stat->kind == StatKind_Decl && !stat->decl->is_static && !self->in_for_init)
    {
        value = stat->decl->body;
    }
    else if (stat->kind == StatKind_Expr && stat->expr->kind == ExprKind_Assign && String_is(stat->expr->text, "="))
    {
        value = stat->expr->rhs;
    }
    else if (stat->kind == StatKind_Return)
    {
        value = stat->expr;
    }
    return (value != 0 && value->kind == ExprKind_Do) ? value : 0;
}

static void Eval_do_stat(Eval* self, Stat* stat)
{
    self->do_here = Eval_do_place(self, stat);
    if (stat->kind == StatKind_For || stat->kind == StatKind_While)
    {
        self->do_jump = 2;
    }
    else if (stat->kind == StatKind_Switch && self->do_jump == 0)
    {
        self->do_jump = 1;
    }
    if (!self->in_do)
    {
        return;
    }
    if (stat->kind == StatKind_Defer)
    {
        Eval_error(self, stat->line, (String){ 0 }, "a do block cannot have a", String_from_c("defer"));
    }
    else if ((stat->kind == StatKind_Break && self->do_jump == 0) || (stat->kind == StatKind_Continue && self->do_jump < 2))
    {
        Eval_error(self, stat->line, (String){ 0 }, "cannot leave a do block with", String_from_c(stat->kind == StatKind_Break ? "break" : "continue"));
    }
}

Maybe_Type Eval_do_expr(Eval* self, Expr* expr, Type want)
{
    int in_do = self->in_do;
    Maybe_Type do_type = self->do_type;
    int do_jump = self->do_jump;
    Maybe_Type type = Maybe_nothing_Type();
    if (expr != self->do_here)
    {
        Eval_error(self, expr->line, expr->span, "a do block goes in a declaration, an assignment or a return", (String){ 0 });
    }
    else
    {
        type = Eval_unalias_maybe(self, Eval_resolve(self, want.name.len > 0 ? want : Type_named("void")));
    }
    if (type.kind == MaybeKind_Just && Eval_try_kind(type.value) == 0)
    {
        Eval_error(self, expr->line, expr->span, "a do block gives a Maybe or a Result, not", Type_text(type.value));
        type = Maybe_nothing_Type();
    }
    StatKind last = expr->stats.len > 0 ? expr->stats.data[expr->stats.len - 1].kind : StatKind_Expr;
    int body = String_is(expr->text, "body");
    if (last != StatKind_Yield && !(body && last == StatKind_Return))
    {
        Eval_error(self, expr->line, expr->span, body ? "a do body must end with a yield or a" : "a do block must end with a", String_from_c(body ? "return" : "yield"));
    }
    self->in_do = body ? 2 : 1;
    self->do_type = type;
    self->do_jump = 0;
    self->do_here = 0;
    Eval_block(self, expr);
    self->in_do = in_do;
    self->do_type = do_type;
    self->do_jump = do_jump;
    return type;
}

static void Eval_bind(Eval* self, Stat* stat)
{
    Decl* decl = stat->decl;
    Maybe_Type type = Eval_resolve(self, decl->type[0]);
    Maybe_Type got = Eval_unalias_maybe(self, Eval_expr(self, decl->body->lhs));
    Eval_declare_ok(self, decl->name, decl->line);
    if (type.kind == MaybeKind_Just)
    {
        Eval_type_ok(self, type.value, decl->line);
    }
    if (!self->in_do && Eval_try_kind(Eval_gives(self)) == 0)
    {
        Eval_error(self, stat->line, (String){ 0 }, "only in a do block, an if, or a func that gives a Maybe or a Result:", String_from_c("<-"));
    }
    else if (self->in_do && self->do_jump > 0)
    {
        Eval_error(self, stat->line, (String){ 0 }, "cannot leave a do block from a loop or switch with", String_from_c("<-"));
    }
    if (got.kind == MaybeKind_Just && Eval_try_kind(got.value) == 0)
    {
        Eval_expected(self, decl->line, decl->body->span, "<- expected a Maybe or a Result", (String){ 0 }, Type_text(got.value));
    }
    else if (got.kind == MaybeKind_Just)
    {
        Eval_bind_fits(self, decl, got.value);
        Eval_check(self, decl->line, decl->body->span, type, Maybe_just_Type(got.value.args.data[0]));
    }
    Eval_push_var(self, type, decl->name, decl->line);
}

static void Eval_bind_fits(Eval* self, Decl* decl, Type got)
{
    if (self->in_do && self->do_type.kind == MaybeKind_Nothing)
    {
        return;
    }
    Type block = self->in_do ? self->do_type.value : Eval_gives(self);
    if (Eval_try_kind(block) == 0)
    {
        return;
    }
    int kind = Eval_try_kind(got);
    if (kind == 1 && Eval_try_kind(block) == 2)
    {
        Eval_error(self, decl->line, decl->body->span, self->in_do ? "a Maybe has no error for a Result do block: use" : "a Maybe has no error for a func that gives a Result: use", String_from_c("Maybe::or_fail(m, error)"));
    }
    else if (kind == 2 && Eval_try_kind(block) == 1)
    {
        Eval_expected(self, decl->line, decl->body->span, self->in_do ? "<- in a Maybe do block expected a Maybe" : "<- in a func that gives a Maybe expected a Maybe", (String){ 0 }, Type_text(got));
    }
    else if (kind == 2 && !Type_same(block.args.data[1], got.args.data[1]))
    {
        Eval_expected(self, decl->line, decl->body->span, self->in_do ? "<- expected the error of the do block" : "<- expected the error of the func", Type_text(block.args.data[1]), Type_text(got.args.data[1]));
    }
}

static void Eval_yield(Eval* self, Stat* stat)
{
    Maybe_Type want = Maybe_nothing_Type();
    if (!self->in_do)
    {
        Type ret = Eval_gives(self);
        want = Maybe_just_Type(Eval_try_kind(ret) == 0 ? ret : ret.args.data[0]);
    }
    else if (self->do_jump > 0)
    {
        Eval_error(self, stat->line, (String){ 0 }, "cannot leave a do block from a loop or switch with", String_from_c("yield"));
    }
    else if (self->do_type.kind == MaybeKind_Just)
    {
        want = Maybe_just_Type(self->do_type.value.args.data[0]);
    }
    Eval_check(self, stat->line, stat->expr->span, want, Eval_expr_to(self, stat->expr, want.kind == MaybeKind_Just ? want.value : (Type){ 0 }));
}

Type Eval_gives(Eval* self)
{
    if (self->current == 0 || self->current->type == 0)
    {
        return Type_named("void");
    }
    Maybe_Type type = Eval_resolve(self, self->current->type[0]);
    return type.kind == MaybeKind_Just ? Eval_expand(self, type.value) : Type_named("void");
}

void Eval_struct_decl(Eval* self, Decl* decl)
{
    for (int i = 0; i < decl->fields.len; i++)
    {
        Maybe_Type type = Type_erase(decl->fields.data[i].type, decl->generics);
        if (type.kind == MaybeKind_Just)
        {
            Eval_type_ok(self, type.value, decl->fields.data[i].line);
        }
    }
}

void Eval_func(Eval* self, Decl* decl)
{
    self->current = decl;
    self->args.len = 0;
    self->vars.len = 0;
    self->scope = 0;
    self->body_scope = 1;
    self->cond_depth = 0;
    for (int i = 0; i < decl->fields.len; i++)
    {
        Maybe_Type type = Eval_resolve(self, decl->fields.data[i].type);
        if (type.kind == MaybeKind_Just)
        {
            Eval_type_ok(self, type.value, decl->line);
        }
        Eval_declare_ok(self, decl->fields.data[i].name, decl->fields.data[i].line);
        Eval_push_var(self, type, decl->fields.data[i].name, decl->fields.data[i].line);
    }
    Eval_snapshot(self, decl->line);
    if (decl->type != 0)
    {
        Maybe_Type ret = Eval_resolve(self, decl->type[0]);
        if (ret.kind == MaybeKind_Just)
        {
            Eval_type_ok(self, ret.value, decl->line);
        }
    }
    if (decl->body == 0)
    {
        if (decl->path.len != 2 || Eval_find(self, DeclKind_Trait, decl->path.data[0]) < 0)
        {
            Eval_error(self, decl->line, String_from_c(""), "func has no body", decl->path.data[decl->path.len - 1]);
        }
        return;
    }
    if (decl->body->kind == ExprKind_Block)
    {
        Eval_block(self, decl->body);
    }
    self->body_scope = 0;
}

static Maybe_Type Maybe_just_Type(Type value)
{
    return (Maybe_Type){ .kind = MaybeKind_Just, .value = value, };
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

static Maybe_Type Maybe_nothing_Type(void)
{
    return (Maybe_Type){ .kind = MaybeKind_Nothing, };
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

static int HashMap_find_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key)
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

static void HashMap_set_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key, Dynarr_int value)
{
    int at = HashMap_find_String_Dynarr_int(self, key);
    if (at >= 0)
    {
        self->values.data[at] = value;
        return;
    }
    if (self->keys.len * 2 >= self->heads.len)
    {
        HashMap_grow_String_Dynarr_int(self);
    }
    int h = String_hash(key) % self->heads.len;
    Dynarr_push_String(&self->keys, key);
    Dynarr_push_Dynarr_int(&self->values, value);
    Dynarr_push_int(&self->next, self->heads.data[h]);
    self->heads.data[h] = self->keys.len - 1;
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

static int Slice_eq_String(Slice_String self, Slice_String other)
{
    if (self.len != other.len)
    {
        return 0;
    }
    for (int i = 0; i < self.len; i++)
    {
        if (!String_eq(self.data[i], other.data[i]))
        {
            return 0;
        }
    }
    return 1;
}

static Slice_String Dynarr_slice_String(Dynarr_String* self)
{
    return Slice_of_String(self->data, self->len);
}

static int Slice_has_String(Slice_String self, String value)
{
    return Slice_find_String(self, value) >= 0;
}

static void Dynarr_push_CName(Dynarr_CName* self, CName value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(CName) * self->cap, sizeof(CName) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static int HashMap_has_String_String(HashMap_String_String* self, String key)
{
    return HashMap_find_String_String(self, key) >= 0;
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

static void Dynarr_push_Clash(Dynarr_Clash* self, Clash value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Clash) * self->cap, sizeof(Clash) * cap);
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

static void Dynarr_push_Maybe_Type(Dynarr_Maybe_Type* self, Maybe_Type value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Maybe_Type) * self->cap, sizeof(Maybe_Type) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_Var(Dynarr_Var* self, Var value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Var) * self->cap, sizeof(Var) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_push_Statp(Dynarr_Statp* self, Stat* value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Stat*) * self->cap, sizeof(Stat*) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static void Dynarr_free_Statp(Dynarr_Statp* self)
{
    Alloc_resize(self->alloc, self->data, sizeof(Stat*) * self->cap, 0);
    self->data = 0;
    self->len = 0;
    self->cap = 0;
}

static void Dynarr_free_int(Dynarr_int* self)
{
    Alloc_resize(self->alloc, self->data, sizeof(int) * self->cap, 0);
    self->data = 0;
    self->len = 0;
    self->cap = 0;
}

static void HashMap_grow_String_Dynarr_int(HashMap_String_Dynarr_int* self)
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

static void Dynarr_push_Dynarr_int(Dynarr_Dynarr_int* self, Dynarr_int value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Dynarr_int) * self->cap, sizeof(Dynarr_int) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Slice_String Slice_of_String(String* data, int len)
{
    return (Slice_String){ .data = data, .len = len, };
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

