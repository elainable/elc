#include "elcc_eval.h"

static void Eval_global(Eval* self, Decl* decl);
static void Eval_unique(Eval* self, Decl* decl, int index);
static int Eval_is_known(Eval* self, Type type);
static int is_number(String name);
static void Eval_type_bounds(Eval* self, Type type, Decl* decl, int line);
static Type Eval_open_alias(Eval* self, Type type, int c_too);
static String Names_key(Decl* decl);
static int has_name(Dynarr_String names, String name);
static int same_path(Dynarr_String path, Dynarr_String other);
static int Eval_generic(Eval* self, String name);
static int Eval_impl_of(Eval* self, Decl* member, String type);
static int Eval_is_bound(Eval* self, Type arg, String trait);
static Type Eval_impl_type(Eval* self, Decl* decl);
static void Eval_missing(Eval* self, Decl* decl, int trait, int index);
static int Eval_is_member(Decl* decl, String trait);
static int Eval_same_func(Decl* func, Decl* member, Dynarr_Type args);
static int Eval_same_subst(Type got, Type want, Dynarr_String names, Dynarr_Type args);
static void Eval_unify(Eval* self, Type param, Type arg, Dynarr_String names, Dynarr_Type* found);
static int Eval_uses(Decl* func, String name);
static int Inline_has_statements(String code);
static void Eval_var(Eval* self, Decl* decl);
static Maybe_Type Eval_cast(Eval* self, Expr* expr);
static Maybe_Type Eval_sizeof_expr(Eval* self, Expr* expr);
static int is_compare(String op);
static Maybe_Type Eval_unary(Eval* self, Expr* expr);
static Maybe_Type Eval_binary(Eval* self, Expr* expr);
static Maybe_Type Eval_cond(Eval* self, Expr* expr);
static Maybe_Type Eval_assign(Eval* self, Expr* expr);
static Maybe_Type Eval_path(Eval* self, Expr* expr);
static Dynarr_Maybe_Type Eval_args(Eval* self, Expr* expr, Decl* func);
static Maybe_Type Eval_macro_call(Eval* self, Expr* expr, Decl* macro);
static Maybe_Type Eval_call_value(Eval* self, Expr* expr, Maybe_Type callee);
static Maybe_Type Eval_call(Eval* self, Expr* expr);
static int Eval_has_field(Decl* decl, String name);
static Maybe_Type Eval_member(Eval* self, Expr* expr);
static Maybe_Type Eval_struct_lit(Eval* self, Expr* expr);
static Maybe_Type Eval_index(Eval* self, Expr* expr);
static Maybe_Type Eval_index_at(Eval* self, Expr* expr, Type type);
static void Eval_for_stat(Eval* self, Stat* stat);
static void Eval_defer(Eval* self, Stat* stat);
static void Eval_ret(Eval* self, Stat* stat);
static Maybe_Type Maybe_just_Type(Type value);
static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value);
static Maybe_Type Maybe_nothing_Type(void);
static void Dynarr_push_Type(Dynarr_Type* self, Type value);
static int HashMap_find_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key);
static void HashMap_set_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key, Dynarr_int value);
static void Dynarr_push_int(Dynarr_int* self, int value);
static void Dynarr_push_String(Dynarr_String* self, String value);
static void Dynarr_push_Var(Dynarr_Var* self, Var value);
static void Dynarr_push_Maybe_Type(Dynarr_Maybe_Type* self, Maybe_Type value);
static void HashMap_grow_String_Dynarr_int(HashMap_String_Dynarr_int* self);
static void Dynarr_push_Dynarr_int(Dynarr_Dynarr_int* self, Dynarr_int value);
static void Dynarr_free_int(Dynarr_int* self);

Eval Eval_new(Dynarr_Decl decls, int check_len, HashMap_String_Dynarr_int names)
{
    Eval eval = (Eval){ .decls = decls, .names = names, .check_len = check_len, };
    for (int i = 0; (i < decls.length); (i++))
    {
        if (((decls.data[i].kind == DeclKind_Include) && String_starts(decls.data[i].name, String_from_c_string("<"))))
        {
            eval.has_c = 1;
        }
    }
    return eval;
}

static void Eval_global(Eval* self, Decl* decl)
{
    self->current = decl;
    Eval_type_ok(self, decl->type.data[0], decl->line);
    if ((decl->body.data != 0))
    {
        Maybe_Type want = Maybe_just_Type(decl->type.data[0]);
        Eval_check(self, decl->line, decl->body.data->span, want, Eval_expr(self, decl->body.data));
    }
}

static void Eval_unique(Eval* self, Decl* decl, int index)
{
    int first = (-1);
    String name = decl->name;
    if ((decl->kind == DeclKind_Func))
    {
        first = Eval_find_func(self, decl->path);
        name = decl->path.data[(decl->path.length - 1)];
    }
    else if (((((decl->kind == DeclKind_Struct) || (decl->kind == DeclKind_Enum)) || (decl->kind == DeclKind_Alias)) || (decl->kind == DeclKind_Var)))
    {
        first = Eval_find(self, decl->kind, decl->name);
    }
    if (((first >= 0) && (first != index)))
    {
        Eval_error(self, decl->line, String_from_c_string(""), "already declared", name);
    }
}

int Eval_run(Eval* self)
{
    for (int i = 0; (i < self->check_len); (i++))
    {
        Decl* decl = (&self->decls.data[i]);
        if (decl->is_c)
        {
            continue;
        }
        self->file = decl->file;
        Eval_unique(self, decl, i);
        if ((decl->kind == DeclKind_Struct))
        {
            Eval_struct_decl(self, decl);
        }
        else if ((decl->kind == DeclKind_Func))
        {
            Eval_impl_func(self, decl, i);
            Eval_func(self, decl);
        }
        else if ((decl->kind == DeclKind_Var))
        {
            Eval_global(self, decl);
        }
        else if ((decl->kind == DeclKind_Alias))
        {
            Maybe_Type type = Type_erase(decl->type.data[0], decl->generics);
            if ((type.kind == MaybeKind_Just))
            {
                Eval_type_ok(self, type.value, decl->line);
            }
        }
    }
    return self->diags.length;
}

void Eval_error(Eval* self, int line, String span, char* msg, String name)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = msg, .name = name, };
    Dynarr_push_Diag((&self->diags), diag);
}

void Eval_mismatch(Eval* self, int line, String span, Type want, Type got)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = "type mismatch", .name = Type_text(want), .join = "and", .other = Type_text(got), };
    Dynarr_push_Diag((&self->diags), diag);
}

static int Eval_is_known(Eval* self, Type type)
{
    return ((((is_number(type.name) || String_is(type.name, "void")) || Type_is_func(type)) || (Eval_find(self, DeclKind_Struct, type.name) >= 0)) || (Eval_find(self, DeclKind_Enum, type.name) >= 0));
}

void Eval_check(Eval* self, int line, String span, Maybe_Type want, Maybe_Type got)
{
    if (((want.kind == MaybeKind_Nothing) || (got.kind == MaybeKind_Nothing)))
    {
        return;
    }
    want = Eval_unalias_maybe(self, want);
    got = Eval_unalias_maybe(self, got);
    if ((self->has_c && ((!Eval_is_known(self, want.value)) || (!Eval_is_known(self, got.value)))))
    {
        return;
    }
    if (((((want.value.is_ptr > 0) && (got.value.is_ptr > 0)) && want.value.is_const) && (!got.value.is_const)))
    {
        want.value.is_const = 0;
    }
    if ((!Type_same(want.value, got.value)))
    {
        Eval_mismatch(self, line, span, want.value, got.value);
    }
}

static int is_number(String name)
{
    static const char   *words[] = { "int", "char", "long", "short", "float", "double", "unsigned", "signed" };
    int                 i = 0;

    if (name.len == 0)
    {
        return 0;
    }

    while (i < name.len)
    {
        int start = i;
        int known = 0;

        while (i < name.len && !isspace((unsigned char)name.data[i]))
        {
            i++;
        }

        for (int k = 0; k < 8; k++)
        {
            if (strlen(words[k]) == (size_t)(i - start) && strncmp(words[k], name.data + start, i - start) == 0)
            {
                known = 1;
            }
        }

        if (!known)
        {
            return 0;
        }

        while (i < name.len && isspace((unsigned char)name.data[i]))
        {
            i++;
        }
    }

    return 1;
}

Type Type_named(char* name)
{
    return (Type){ .name = String_from_c_string(name), };
}

int Type_is_number(Type self)
{
    return ((self.is_ptr == 0) && is_number(self.name));
}

int Type_is_void_ptr(Type self)
{
    return ((self.is_ptr == 1) && String_is(self.name, "void"));
}

int Type_same(Type self, Type other)
{
    if ((Type_is_number(self) && Type_is_number(other)))
    {
        return 1;
    }
    if ((((self.is_ptr > 0) && (other.is_ptr > 0)) && (self.is_const != other.is_const)))
    {
        return 0;
    }
    if (((Type_is_void_ptr(self) && (other.is_ptr > 0)) || (Type_is_void_ptr(other) && (self.is_ptr > 0))))
    {
        return 1;
    }
    if ((((!String_eq(self.name, other.name)) || (self.is_ptr != other.is_ptr)) || (self.args.length != other.args.length)))
    {
        return 0;
    }
    for (int i = 0; (i < self.args.length); (i++))
    {
        if (((!String_eq(self.args.data[i].name, other.args.data[i].name)) || (!Type_same(self.args.data[i], other.args.data[i]))))
        {
            return 0;
        }
    }
    return 1;
}

int Type_is_func(Type self)
{
    return (String_is(self.name, "func") && (self.args.length > 0));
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
        for (int i = 1; (i < self.args.length); (i++))
        {
            if ((i > 1))
            {
                Buf_add(out, ", ");
            }
            Type_add_text(self.args.data[i], out);
        }
        Buf_add(out, ") -> ");
        Type_add_text(self.args.data[0], out);
        for (int i = 0; (i < self.is_ptr); (i++))
        {
            Buf_add(out, "*");
        }
        return;
    }
    Buf_add_str(out, self.name);
    if ((self.args.length > 0))
    {
        Buf_add(out, "<");
        for (int i = 0; (i < self.args.length); (i++))
        {
            if ((i > 0))
            {
                Buf_add(out, ", ");
            }
            Type_add_text(self.args.data[i], out);
        }
        Buf_add(out, ">");
    }
    for (int i = 0; (i < self.is_ptr); (i++))
    {
        Buf_add(out, "*");
    }
}

String Type_text(Type self)
{
    Buf out = (Buf){ 0 };
    Type_add_text(self, (&out));
    return Buf_text(out);
}

Maybe_Type Type_subst(Type self, Dynarr_String names, Dynarr_Type args)
{
    Type out = (Type){ .name = self.name, .is_ptr = self.is_ptr, .is_const = self.is_const, };
    for (int i = 0; (i < names.length); (i++))
    {
        if (String_eq(self.name, names.data[i]))
        {
            if ((i >= args.length))
            {
                return Maybe_nothing_Type();
            }
            out = args.data[i];
            out.is_ptr += self.is_ptr;
            out.is_const = (out.is_const || self.is_const);
            return Maybe_just_Type(out);
        }
    }
    for (int i = 0; (i < self.args.length); (i++))
    {
        Maybe_Type arg = Type_subst(self.args.data[i], names, args);
        if ((arg.kind == MaybeKind_Nothing))
        {
            return arg;
        }
        Dynarr_push_Type((&out.args), arg.value);
    }
    return Maybe_just_Type(out);
}

Maybe_Type Type_erase(Type self, Dynarr_String names)
{
    return Type_subst(self, names, (Dynarr_Type){ 0 });
}

Maybe_Type Eval_resolve(Eval* self, Type type)
{
    Decl* func = self->current;
    return Type_subst(type, func->generics, self->args);
}

void Eval_type_ok(Eval* self, Type type, int line)
{
    int alias = Eval_find(self, DeclKind_Alias, type.name);
    int generic = alias;
    if ((generic < 0))
    {
        generic = Eval_find(self, DeclKind_Struct, type.name);
    }
    if ((((generic >= 0) && (self->decls.data[generic].generics.length != type.args.length)) && (self->decls.data[generic].generics.length > 0)))
    {
        Eval_error(self, line, type.name, "wrong number of type args to", type.name);
    }
    if ((((((((!self->has_c) && (!is_number(type.name))) && (!String_is(type.name, "void"))) && (!Type_is_func(type))) && (Eval_find(self, DeclKind_Struct, type.name) < 0)) && (Eval_find(self, DeclKind_Enum, type.name) < 0)) && (alias < 0)))
    {
        Eval_error(self, line, type.name, "unknown type", type.name);
    }
    for (int i = 0; (i < type.args.length); (i++))
    {
        Eval_type_ok(self, type.args.data[i], line);
    }
    if (((generic >= 0) && (self->decls.data[generic].generics.length == type.args.length)))
    {
        Eval_type_bounds(self, type, (&self->decls.data[generic]), line);
    }
}

static void Eval_type_bounds(Eval* self, Type type, Decl* decl, int line)
{
    for (int i = 0; (i < decl->bounds.length); (i++))
    {
        Bound bound = decl->bounds.data[i];
        int g = 0;
        while (((g < decl->generics.length) && (!String_eq(decl->generics.data[g], bound.name))))
        {
            (g++);
        }
        if (((g < type.args.length) && (!Eval_is_bound(self, type.args.data[g], bound.trait))))
        {
            Eval_error(self, line, type.name, "type does not impl", bound.trait);
        }
    }
}

static Type Eval_open_alias(Eval* self, Type type, int c_too)
{
    int index = Eval_find(self, DeclKind_Alias, type.name);
    int depth = 0;
    Dynarr_Type args = (Dynarr_Type){ 0 };
    while ((((index >= 0) && (c_too || (!self->decls.data[index].is_c))) && (depth < 16)))
    {
        Decl* alias = (&self->decls.data[index]);
        Maybe_Type target = Type_subst(alias->type.data[0], alias->generics, type.args);
        if ((target.kind == MaybeKind_Nothing))
        {
            break;
        }
        target.value.is_ptr += type.is_ptr;
        target.value.is_const = (target.value.is_const || type.is_const);
        type = target.value;
        index = Eval_find(self, DeclKind_Alias, type.name);
        (depth++);
    }
    for (int i = 0; (i < type.args.length); (i++))
    {
        Dynarr_push_Type((&args), Eval_open_alias(self, type.args.data[i], c_too));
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
    if ((type.kind == MaybeKind_Just))
    {
        type.value = Eval_unalias(self, type.value);
    }
    return type;
}

static String Names_key(Decl* decl)
{
    if ((decl->kind == DeclKind_Func))
    {
        return decl->path.data[(decl->path.length - 1)];
    }
    return decl->name;
}

HashMap_String_Dynarr_int Names_new(Dynarr_Decl decls)
{
    HashMap_String_Dynarr_int names = (HashMap_String_Dynarr_int){ 0 };
    for (int i = 0; (i < decls.length); (i++))
    {
        String key = Names_key((&decls.data[i]));
        int at = HashMap_find_String_Dynarr_int((&names), key);
        if ((at < 0))
        {
            HashMap_set_String_Dynarr_int((&names), key, (Dynarr_int){ 0 });
            at = (names.keys.length - 1);
        }
        Dynarr_push_int((&names.values.data[at]), i);
    }
    return names;
}

Dynarr_int Names_of(HashMap_String_Dynarr_int* names, String name)
{
    int at = HashMap_find_String_Dynarr_int(names, name);
    if ((at < 0))
    {
        return (Dynarr_int){ 0 };
    }
    return names->values.data[at];
}

int Eval_find(Eval* self, DeclKind kind, String name)
{
    Dynarr_int found = Names_of((&self->names), name);
    for (int k = 0; (k < found.length); (k++))
    {
        int i = found.data[k];
        if (((self->decls.data[i].kind == kind) && String_eq(self->decls.data[i].name, name)))
        {
            return i;
        }
    }
    return (-1);
}

int Eval_find_func(Eval* self, Dynarr_String path)
{
    Dynarr_int found = Names_of((&self->names), path.data[(path.length - 1)]);
    for (int k = 0; (k < found.length); (k++))
    {
        int i = found.data[k];
        Decl* decl = (&self->decls.data[i]);
        if (((decl->kind == DeclKind_Func) && same_path(decl->path, path)))
        {
            return i;
        }
    }
    return (-1);
}

int Eval_is_enum_member(Eval* self, String name, String member)
{
    int index = Eval_find(self, DeclKind_Enum, name);
    if ((index < 0))
    {
        return 0;
    }
    Decl* decl = (&self->decls.data[index]);
    return has_name(decl->names, member);
}

static int has_name(Dynarr_String names, String name)
{
    for (int i = 0; (i < names.length); (i++))
    {
        if (String_eq(names.data[i], name))
        {
            return 1;
        }
    }
    return 0;
}

static int same_path(Dynarr_String path, Dynarr_String other)
{
    if ((path.length != other.length))
    {
        return 0;
    }
    for (int i = 0; (i < path.length); (i++))
    {
        if ((!String_eq(path.data[i], other.data[i])))
        {
            return 0;
        }
    }
    return 1;
}

static int Eval_generic(Eval* self, String name)
{
    if ((self->current == 0))
    {
        return (-1);
    }
    for (int i = 0; (i < self->current->generics.length); (i++))
    {
        if (String_eq(self->current->generics.data[i], name))
        {
            return i;
        }
    }
    return (-1);
}

int Eval_find_call(Eval* self, Dynarr_String path)
{
    int g = ((path.length == 2) ? Eval_generic(self, path.data[0]) : (-1));
    if ((g < 0))
    {
        return Eval_find_func(self, path);
    }
    Dynarr_String real = (Dynarr_String){ 0 };
    if ((g < self->args.length))
    {
        Dynarr_push_String((&real), self->args.data[g].name);
        Dynarr_push_String((&real), path.data[1]);
        return Eval_find_func(self, real);
    }
    for (int i = 0; (i < self->current->bounds.length); (i++))
    {
        Bound bound = self->current->bounds.data[i];
        if (String_eq(bound.name, path.data[0]))
        {
            real.length = 0;
            Dynarr_push_String((&real), bound.trait);
            Dynarr_push_String((&real), path.data[1]);
            int index = Eval_find_func(self, real);
            if ((index >= 0))
            {
                return index;
            }
        }
    }
    return (-1);
}

int Eval_has_impl(Eval* self, String trait, Type type)
{
    int index = Eval_find(self, DeclKind_Trait, trait);
    if (((index < 0) || (type.is_ptr > 0)))
    {
        return 0;
    }
    for (int i = (index + 1); ((i < self->decls.length) && Eval_is_member((&self->decls.data[i]), trait)); (i++))
    {
        if ((Eval_impl_of(self, (&self->decls.data[i]), type.name) < 0))
        {
            return 0;
        }
    }
    return 1;
}

static int Eval_impl_of(Eval* self, Decl* member, String type)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String((&path), type);
    Dynarr_push_String((&path), member->path.data[1]);
    int index = Eval_find_func(self, path);
    if (((index < 0) || (!String_eq(self->decls.data[index].trait, member->path.data[0]))))
    {
        return (-1);
    }
    return index;
}

void Eval_bounds_ok(Eval* self, Expr* callee, Decl* func, Dynarr_Type args)
{
    for (int i = 0; (i < func->bounds.length); (i++))
    {
        Bound bound = func->bounds.data[i];
        int g = 0;
        while (((g < func->generics.length) && (!String_eq(func->generics.data[g], bound.name))))
        {
            (g++);
        }
        if (((g >= args.length) || (args.data[g].name.len == 0)))
        {
            continue;
        }
        if ((!Eval_is_bound(self, args.data[g], bound.trait)))
        {
            Eval_error(self, callee->line, callee->span, "type does not impl", bound.trait);
        }
    }
}

static int Eval_is_bound(Eval* self, Type arg, String trait)
{
    if (((arg.is_ptr == 0) && (Eval_generic(self, arg.name) >= 0)))
    {
        for (int i = 0; (i < self->current->bounds.length); (i++))
        {
            Bound bound = self->current->bounds.data[i];
            if ((String_eq(bound.name, arg.name) && String_eq(bound.trait, trait)))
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
    if ((decl->trait.len == 0))
    {
        return;
    }
    int trait = Eval_find(self, DeclKind_Trait, decl->trait);
    if ((trait < 0))
    {
        Eval_error(self, decl->line, decl->trait, "unknown trait", decl->trait);
        return;
    }
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String((&path), decl->trait);
    Dynarr_push_String((&path), decl->path.data[(decl->path.length - 1)]);
    int member = Eval_find_func(self, path);
    if ((((decl->path.length != 2) || (member < 0)) || (!Eval_is_member((&self->decls.data[member]), decl->trait))))
    {
        Eval_error(self, decl->line, decl->trait, "not a func of the trait", path.data[1]);
        return;
    }
    Dynarr_Type args = (Dynarr_Type){ 0 };
    Dynarr_push_Type((&args), Eval_impl_type(self, decl));
    if ((!Eval_same_func(decl, (&self->decls.data[member]), args)))
    {
        Eval_error(self, decl->line, decl->trait, "func does not match the trait", path.data[1]);
    }
    Eval_missing(self, decl, trait, index);
}

static Type Eval_impl_type(Eval* self, Decl* decl)
{
    Type type = (Type){ .name = decl->path.data[0], };
    int index = Eval_find(self, DeclKind_Struct, decl->path.data[0]);
    for (int i = 0; (((index >= 0) && (i < self->decls.data[index].generics.length)) && (i < decl->generics.length)); (i++))
    {
        Dynarr_push_Type((&type.args), (Type){ .name = decl->generics.data[i], });
    }
    return type;
}

static void Eval_missing(Eval* self, Decl* decl, int trait, int index)
{
    String type = decl->path.data[0];
    int first = index;
    for (int i = (trait + 1); ((i < self->decls.length) && Eval_is_member((&self->decls.data[i]), decl->trait)); (i++))
    {
        int at = Eval_impl_of(self, (&self->decls.data[i]), type);
        if (((at >= 0) && (at < first)))
        {
            first = at;
        }
    }
    for (int i = (trait + 1); (((first == index) && (i < self->decls.length)) && Eval_is_member((&self->decls.data[i]), decl->trait)); (i++))
    {
        if ((Eval_impl_of(self, (&self->decls.data[i]), type) < 0))
        {
            Eval_error(self, decl->line, decl->trait, "impl is missing func", self->decls.data[i].path.data[1]);
        }
    }
}

static int Eval_is_member(Decl* decl, String trait)
{
    return ((((decl->kind == DeclKind_Func) && (decl->body.data == 0)) && (decl->path.length == 2)) && String_eq(decl->path.data[0], trait));
}

static int Eval_same_func(Decl* func, Decl* member, Dynarr_Type args)
{
    if (((func->fields.length != member->fields.length) || ((func->type.data == 0) != (member->type.data == 0))))
    {
        return 0;
    }
    for (int i = 0; (i < func->fields.length); (i++))
    {
        if ((!Eval_same_subst(func->fields.data[i].type, member->fields.data[i].type, member->generics, args)))
        {
            return 0;
        }
    }
    return ((func->type.data == 0) || Eval_same_subst(func->type.data[0], member->type.data[0], member->generics, args));
}

static int Eval_same_subst(Type got, Type want, Dynarr_String names, Dynarr_Type args)
{
    Maybe_Type type = Type_subst(want, names, args);
    return ((type.kind == MaybeKind_Nothing) || Type_same(got, type.value));
}

Dynarr_Type Eval_type_args(Eval* self, Expr* callee, Decl* func, Dynarr_Maybe_Type got)
{
    if (((callee->types.length > 0) || (func->generics.length == 0)))
    {
        return callee->types;
    }
    Dynarr_Type found = (Dynarr_Type){ 0 };
    for (int i = 0; (i < func->generics.length); (i++))
    {
        Dynarr_push_Type((&found), (Type){ 0 });
    }
    for (int i = 0; ((i < got.length) && (i < func->fields.length)); (i++))
    {
        if ((got.data[i].kind == MaybeKind_Just))
        {
            Eval_unify(self, func->fields.data[i].type, got.data[i].value, func->generics, (&found));
        }
    }
    return found;
}

static void Eval_unify(Eval* self, Type param, Type arg, Dynarr_String names, Dynarr_Type* found)
{
    arg = Eval_expand(self, arg);
    for (int i = 0; (i < names.length); (i++))
    {
        if ((String_eq(param.name, names.data[i]) && (param.args.length == 0)))
        {
            if (((found->data[i].name.len == 0) && (arg.is_ptr >= param.is_ptr)))
            {
                arg.is_ptr -= param.is_ptr;
                arg.is_const = (arg.is_const && (!param.is_const));
                found->data[i] = arg;
            }
            return;
        }
    }
    if ((((!String_eq(param.name, arg.name)) || (param.is_ptr != arg.is_ptr)) || (param.args.length != arg.args.length)))
    {
        return;
    }
    for (int i = 0; (i < param.args.length); (i++))
    {
        Eval_unify(self, param.args.data[i], arg.args.data[i], names, found);
    }
}

Maybe_Type Eval_ret_type(Eval* self, Decl* func, Dynarr_Type args)
{
    Dynarr_Type known = (Dynarr_Type){ 0 };
    for (int i = 0; (i < args.length); (i++))
    {
        Maybe_Type arg = Maybe_just_Type(args.data[i]);
        if ((self->current != 0))
        {
            arg = Eval_resolve(self, args.data[i]);
        }
        if (((args.data[i].name.len == 0) || (arg.kind == MaybeKind_Nothing)))
        {
            return Type_erase(func->type.data[0], func->generics);
        }
        Dynarr_push_Type((&known), arg.value);
    }
    return Type_subst(func->type.data[0], func->generics, known);
}

void Eval_infer_ok(Eval* self, Expr* callee, Decl* func, Dynarr_Type args)
{
    for (int i = 0; (i < args.length); (i++))
    {
        int generic = ((self->current != 0) && (self->current->generics.length > 0));
        if (((args.data[i].name.len == 0) && ((!generic) || (!Eval_uses(func, func->generics.data[i])))))
        {
            Eval_error(self, callee->line, callee->span, "cannot find the type arg, write ::<...> for", func->generics.data[i]);
            return;
        }
    }
}

static int Eval_uses(Decl* func, String name)
{
    Dynarr_String names = (Dynarr_String){ 0 };
    Dynarr_push_String((&names), name);
    for (int i = 0; (i < func->fields.length); (i++))
    {
        if ((Type_erase(func->fields.data[i].type, names).kind == MaybeKind_Nothing))
        {
            return 1;
        }
    }
    return 0;
}

String Inline_value(String code)
{
    while (code.len > 0 && isspace((unsigned char)code.data[0]))
    {
        code.data++;
        code.len--;
    }

    while (code.len > 0 && isspace((unsigned char)code.data[code.len - 1]))
    {
        code.len--;
    }

    if (code.len > 0 && code.data[code.len - 1] == ';')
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
        Eval_error(self, expr->line, expr->span, "an inline value is one C expression; for statements use an inline func body, not", String_from_c_string(";"));
    }
}

void Eval_push_var(Eval* self, Maybe_Type type, String name, int line)
{
    Var var = (Var){ .type = type, .name = name, .line = line, };
    Dynarr_push_Var((&self->vars), var);
}

int Eval_find_var(Eval* self, String name)
{
    int i = (self->vars.length - 1);
    while ((i >= 0))
    {
        if (String_eq(self->vars.data[i].name, name))
        {
            return i;
        }
        (i--);
    }
    return (-1);
}

static void Eval_var(Eval* self, Decl* decl)
{
    Maybe_Type type = Eval_resolve(self, decl->type.data[0]);
    if ((type.kind == MaybeKind_Just))
    {
        Eval_type_ok(self, type.value, decl->line);
    }
    if ((decl->body.data != 0))
    {
        Eval_check(self, decl->line, decl->body.data->span, type, Eval_expr(self, decl->body.data));
    }
    Eval_push_var(self, type, decl->name, decl->line);
}

void Eval_snapshot(Eval* self, int line)
{
    if (((self->stop_line == 0) || (line > self->stop_line)))
    {
        return;
    }
    self->seen = (Dynarr_Var){ 0 };
    self->seen.length = 0;
    for (int i = 0; (i < self->vars.length); (i++))
    {
        Dynarr_push_Var((&self->seen), self->vars.data[i]);
    }
}

Maybe_Type Eval_expr(Eval* self, Expr* expr)
{
    if (((expr->kind == ExprKind_IntLit) && String_is(expr->text, "0")))
    {
        return Maybe_nothing_Type();
    }
    switch (expr->kind)
    {
        case ExprKind_IntLit:
        case ExprKind_BoolLit:
        return Maybe_just_Type(Type_named("int"));
        case ExprKind_FloatLit:
        return Maybe_just_Type(Type_named("double"));
        case ExprKind_CharLit:
        return Maybe_just_Type(Type_named("char"));
        case ExprKind_Path:
        return Eval_path(self, expr);
        case ExprKind_Unary:
        return Eval_unary(self, expr);
        case ExprKind_Binary:
        return Eval_binary(self, expr);
        case ExprKind_Postfix:
        Eval_writable(self, expr->lhs.data, Eval_expr(self, expr->lhs.data));
        return Eval_expr(self, expr->lhs.data);
        case ExprKind_Cond:
        return Eval_cond(self, expr);
        case ExprKind_Assign:
        return Eval_assign(self, expr);
        case ExprKind_Call:
        return Eval_call(self, expr);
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
        case ExprKind_ArrayLit:
        for (int i = 0; (i < expr->args.length); (i++))
        {
            Eval_expr(self, (&expr->args.data[i]));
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
    if (((expr->kind != ExprKind_Path) || (expr->path.length != 1)))
    {
        return 0;
    }
    String name = expr->path.data[0];
    return (((((is_number(name) || String_is(name, "void")) || (Eval_find(self, DeclKind_Struct, name) >= 0)) || (Eval_find(self, DeclKind_Enum, name) >= 0)) || (Eval_find(self, DeclKind_Alias, name) >= 0)) || ((self->current != 0) && has_name(self->current->generics, name)));
}

static Maybe_Type Eval_cast(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
    Eval_expr(self, expr->lhs.data);
    if ((type.kind == MaybeKind_Just))
    {
        Eval_type_ok(self, type.value, expr->line);
    }
    return type;
}

static Maybe_Type Eval_sizeof_expr(Eval* self, Expr* expr)
{
    if ((expr->types.length > 0))
    {
        Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
        if ((type.kind == MaybeKind_Just))
        {
            Eval_type_ok(self, type.value, expr->line);
        }
    }
    else if ((!Eval_type_path(self, expr->lhs.data)))
    {
        Eval_expr(self, expr->lhs.data);
    }
    return Maybe_just_Type(Type_named("unsigned long"));
}

static int is_compare(String op)
{
    return (((((((String_is(op, "==") || String_is(op, "!=")) || String_is(op, "<")) || String_is(op, ">")) || String_is(op, "<=")) || String_is(op, ">=")) || String_is(op, "&&")) || String_is(op, "||"));
}

static Maybe_Type Eval_unary(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_unalias_maybe(self, Eval_expr(self, expr->lhs.data));
    if (String_is(expr->text, "!"))
    {
        return Maybe_just_Type(Type_named("int"));
    }
    if ((type.kind == MaybeKind_Nothing))
    {
        return type;
    }
    if ((String_is(expr->text, "++") || String_is(expr->text, "--")))
    {
        Eval_writable(self, expr->lhs.data, type);
    }
    if (String_is(expr->text, "&"))
    {
        (type.value.is_ptr++);
    }
    else if (String_is(expr->text, "*"))
    {
        if ((type.value.is_ptr == 0))
        {
            Eval_error(self, expr->line, expr->lhs.data->span, "not a pointer", type.value.name);
            return Maybe_nothing_Type();
        }
        (type.value.is_ptr--);
    }
    return type;
}

static Maybe_Type Eval_binary(Eval* self, Expr* expr)
{
    Maybe_Type lhs = Eval_unalias_maybe(self, Eval_expr(self, expr->lhs.data));
    Maybe_Type rhs = Eval_unalias_maybe(self, Eval_expr(self, expr->rhs.data));
    int both = ((lhs.kind == MaybeKind_Just) && (rhs.kind == MaybeKind_Just));
    if ((((both && (lhs.value.is_ptr > 0)) && (rhs.value.is_ptr > 0)) && String_is(expr->text, "-")))
    {
        Eval_check(self, expr->line, expr->span, lhs, rhs);
        return Maybe_just_Type(Type_named("long"));
    }
    if ((((both && (lhs.value.is_ptr > 0)) && Type_is_number(rhs.value)) && (String_is(expr->text, "+") || String_is(expr->text, "-"))))
    {
        return lhs;
    }
    if ((((both && Type_is_number(lhs.value)) && (rhs.value.is_ptr > 0)) && String_is(expr->text, "+")))
    {
        return rhs;
    }
    Eval_check(self, expr->line, expr->span, lhs, rhs);
    if (is_compare(expr->text))
    {
        return Maybe_just_Type(Type_named("int"));
    }
    return lhs;
}

static Maybe_Type Eval_cond(Eval* self, Expr* expr)
{
    Eval_expr(self, expr->lhs.data);
    Maybe_Type a = Eval_expr(self, expr->rhs.data);
    Maybe_Type b = Eval_expr(self, expr->other.data);
    Eval_check(self, expr->line, expr->span, a, b);
    if ((a.kind == MaybeKind_Nothing))
    {
        return b;
    }
    return a;
}

void Eval_writable(Eval* self, Expr* target, Maybe_Type type)
{
    Maybe_Type open = Eval_unalias_maybe(self, type);
    if ((((open.kind == MaybeKind_Just) && open.value.is_const) && (open.value.is_ptr == 0)))
    {
        Eval_error(self, target->line, target->span, "cannot change a const", target->span);
    }
}

static Maybe_Type Eval_assign(Eval* self, Expr* expr)
{
    Maybe_Type lhs = Eval_expr(self, expr->lhs.data);
    Maybe_Type rhs = Eval_expr(self, expr->rhs.data);
    Maybe_Type open = Eval_unalias_maybe(self, lhs);
    Eval_writable(self, expr->lhs.data, lhs);
    if ((((!String_is(expr->text, "=")) && (open.kind == MaybeKind_Just)) && (open.value.is_ptr > 0)))
    {
        return lhs;
    }
    Eval_check(self, expr->line, expr->span, lhs, rhs);
    return lhs;
}

static Maybe_Type Eval_path(Eval* self, Expr* expr)
{
    String last = expr->path.data[(expr->path.length - 1)];
    if ((expr->path.length == 1))
    {
        int var = Eval_find_var(self, last);
        if ((var >= 0))
        {
            return self->vars.data[var].type;
        }
        int global = Eval_find(self, DeclKind_Var, last);
        if ((global >= 0))
        {
            return Maybe_just_Type(self->decls.data[global].type.data[0]);
        }
    }
    if (((expr->path.length == 2) && Eval_is_enum_member(self, expr->path.data[0], last)))
    {
        Type type = (Type){ .name = expr->path.data[0], };
        return Maybe_just_Type(type);
    }
    if (((expr->path.length == 1) && (Eval_find(self, DeclKind_Macro, last) >= 0)))
    {
        return Maybe_nothing_Type();
    }
    int func = Eval_find_call(self, expr->path);
    if (((func < 0) && (!(self->has_c && (expr->path.length == 1)))))
    {
        Eval_error(self, expr->line, expr->span, "unknown name", last);
    }
    if (((func >= 0) && (self->decls.data[func].generics.length == 0)))
    {
        return Maybe_just_Type(Eval_func_type((&self->decls.data[func])));
    }
    return Maybe_nothing_Type();
}

Type Eval_func_type(Decl* decl)
{
    Type type = Type_named("func");
    if ((decl->type.data != 0))
    {
        Dynarr_push_Type((&type.args), decl->type.data[0]);
    }
    else
    {
        Dynarr_push_Type((&type.args), Type_named("void"));
    }
    for (int i = 0; (i < decl->fields.length); (i++))
    {
        Dynarr_push_Type((&type.args), decl->fields.data[i].type);
    }
    return type;
}

static Dynarr_Maybe_Type Eval_args(Eval* self, Expr* expr, Decl* func)
{
    Dynarr_Maybe_Type types = (Dynarr_Maybe_Type){ 0 };
    for (int i = 0; (i < expr->args.length); (i++))
    {
        Maybe_Type got = Eval_expr(self, (&expr->args.data[i]));
        Dynarr_push_Maybe_Type((&types), Eval_unalias_maybe(self, got));
        if (((func != 0) && (i < func->fields.length)))
        {
            Field param = func->fields.data[i];
            Maybe_Type want = Type_erase(param.type, func->generics);
            Eval_check(self, expr->line, expr->args.data[i].span, want, got);
        }
    }
    return types;
}

static Maybe_Type Eval_macro_call(Eval* self, Expr* expr, Decl* macro)
{
    if (((macro->has_params && (macro->names.length != expr->args.length)) && (!(macro->is_variadic && (expr->args.length >= macro->names.length)))))
    {
        Eval_error(self, expr->line, expr->span, "wrong number of args to", macro->name);
    }
    Eval_args(self, expr, 0);
    return Maybe_nothing_Type();
}

static Maybe_Type Eval_call_value(Eval* self, Expr* expr, Maybe_Type callee)
{
    if ((((callee.kind == MaybeKind_Nothing) || (!Type_is_func(callee.value))) || (callee.value.is_ptr > 0)))
    {
        Eval_args(self, expr, 0);
        return Maybe_nothing_Type();
    }
    Type func = callee.value;
    if (((func.args.length - 1) != expr->args.length))
    {
        Eval_error(self, expr->line, expr->span, "wrong number of args to", expr->lhs.data->span);
    }
    for (int i = 0; (i < expr->args.length); (i++))
    {
        Maybe_Type got = Eval_expr(self, (&expr->args.data[i]));
        if (((i + 1) < func.args.length))
        {
            Eval_check(self, expr->line, expr->args.data[i].span, Maybe_just_Type(func.args.data[(i + 1)]), got);
        }
    }
    return Maybe_just_Type(func.args.data[0]);
}

static Maybe_Type Eval_call(Eval* self, Expr* expr)
{
    Expr* callee = expr->lhs.data;
    if (((callee->kind != ExprKind_Path) || ((callee->path.length == 1) && ((Eval_find_var(self, callee->path.data[0]) >= 0) || (Eval_find(self, DeclKind_Var, callee->path.data[0]) >= 0)))))
    {
        return Eval_call_value(self, expr, Eval_unalias_maybe(self, Eval_expr(self, callee)));
    }
    String name = callee->path.data[(callee->path.length - 1)];
    int index = Eval_find_call(self, callee->path);
    if ((((index < 0) && (callee->path.length == 1)) && (Eval_find(self, DeclKind_Macro, name) >= 0)))
    {
        return Eval_macro_call(self, expr, (&self->decls.data[Eval_find(self, DeclKind_Macro, name)]));
    }
    if ((index < 0))
    {
        if (((!self->has_c) || (callee->path.length > 1)))
        {
            Eval_error(self, expr->line, callee->span, "unknown func", name);
        }
        Eval_args(self, expr, 0);
        return Maybe_nothing_Type();
    }
    Decl* func = (&self->decls.data[index]);
    if (((func->fields.length != expr->args.length) && (!(func->is_variadic && (expr->args.length > func->fields.length)))))
    {
        Eval_error(self, expr->line, expr->span, "wrong number of args to", name);
    }
    Dynarr_Type args = Eval_type_args(self, callee, func, Eval_args(self, expr, func));
    Eval_infer_ok(self, callee, func, args);
    Eval_bounds_ok(self, callee, func, args);
    if ((func->type.data == 0))
    {
        return Maybe_just_Type(Type_named("void"));
    }
    return Eval_ret_type(self, func, args);
}

Maybe_Type Eval_field_type(Eval* self, Type owner, String name, int line)
{
    owner = Eval_unalias(self, owner);
    int index = Eval_find(self, DeclKind_Struct, owner.name);
    if (((((index < 0) && self->has_c) && (!Type_is_number(owner))) && (owner.is_ptr <= 1)))
    {
        return Maybe_nothing_Type();
    }
    if ((index < 0))
    {
        Eval_error(self, line, name, "not a struct", owner.name);
        return Maybe_nothing_Type();
    }
    Decl* decl = (&self->decls.data[index]);
    for (int i = 0; (i < decl->fields.length); (i++))
    {
        Field field = decl->fields.data[i];
        if (String_eq(field.name, name))
        {
            return Type_subst(field.type, decl->generics, owner.args);
        }
    }
    int anon = Eval_anon_of(self, decl, name);
    if ((anon >= 0))
    {
        Maybe_Type inner = Type_subst(decl->fields.data[anon].type, decl->generics, owner.args);
        if ((inner.kind == MaybeKind_Just))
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
    for (int i = 0; (i < decl->fields.length); (i++))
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
        return (-1);
    }
    for (int i = 0; (i < decl->fields.length); (i++))
    {
        int inner = Eval_find(self, DeclKind_Struct, decl->fields.data[i].type.name);
        if (((decl->fields.data[i].is_anon && (inner >= 0)) && Eval_has_field((&self->decls.data[inner]), name)))
        {
            return i;
        }
    }
    return (-1);
}

static Maybe_Type Eval_member(Eval* self, Expr* expr)
{
    Maybe_Type owner = Eval_expr(self, expr->lhs.data);
    if ((owner.kind == MaybeKind_Nothing))
    {
        return owner;
    }
    return Eval_field_type(self, owner.value, expr->text, expr->line);
}

static Maybe_Type Eval_struct_lit(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
    if ((type.kind == MaybeKind_Just))
    {
        Eval_type_ok(self, type.value, expr->line);
    }
    for (int i = 0; (i < expr->fields.length); (i++))
    {
        FieldInit init = expr->fields.data[i];
        Maybe_Type got = Eval_expr(self, init.value.data);
        if ((type.kind == MaybeKind_Just))
        {
            Maybe_Type want = Eval_field_type(self, type.value, init.name, expr->line);
            Eval_check(self, expr->line, init.value.data->span, want, got);
        }
    }
    return type;
}

static Maybe_Type Eval_index(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_unalias_maybe(self, Eval_expr(self, expr->lhs.data));
    Maybe_Type at = Eval_expr(self, expr->rhs.data);
    if (((at.kind == MaybeKind_Just) && (!Type_is_number(at.value))))
    {
        Eval_error(self, expr->line, expr->rhs.data->span, "index is not a number", at.value.name);
    }
    if ((type.kind == MaybeKind_Nothing))
    {
        return type;
    }
    if ((type.value.is_ptr == 0))
    {
        return Eval_index_at(self, expr, type.value);
    }
    (type.value.is_ptr--);
    return type;
}

static Maybe_Type Eval_index_at(Eval* self, Expr* expr, Type type)
{
    int at = Eval_index_func(self, type);
    if ((at < 0))
    {
        Eval_error(self, expr->line, expr->lhs.data->span, "cannot index", type.name);
        return Maybe_nothing_Type();
    }
    Decl* func = (&self->decls.data[at]);
    Maybe_Type ret = Type_subst(func->type.data[0], func->generics, type.args);
    if ((ret.kind == MaybeKind_Just))
    {
        (ret.value.is_ptr--);
    }
    return ret;
}

int Eval_index_func(Eval* self, Type type)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String((&path), type.name);
    Dynarr_push_String((&path), String_from_c_string("at"));
    int at = Eval_find_func(self, path);
    if ((((at < 0) || (!String_is(self->decls.data[at].trait, "Index"))) || (self->decls.data[at].type.data == 0)))
    {
        return (-1);
    }
    return at;
}

Maybe_Type Eval_block(Eval* self, Expr* expr)
{
    int vars_len = self->vars.length;
    for (int i = 0; (i < expr->stats.length); (i++))
    {
        Eval_snapshot(self, expr->stats.data[i].line);
        Eval_stat(self, (&expr->stats.data[i]));
        if ((expr->stats.data[i].kind == StatKind_Decl))
        {
            Eval_snapshot(self, expr->stats.data[i].line);
        }
    }
    self->vars.length = vars_len;
    return Maybe_just_Type(Type_named("void"));
}

Maybe_Type Eval_stat(Eval* self, Stat* stat)
{
    if ((stat->kind == StatKind_Expr))
    {
        return Eval_expr(self, stat->expr.data);
    }
    if ((stat->kind == StatKind_Decl))
    {
        Eval_var(self, stat->decl.data);
    }
    else if ((stat->kind == StatKind_For))
    {
        int jump_out = self->jump_out;
        self->jump_out = 0;
        Eval_for_stat(self, stat);
        self->jump_out = jump_out;
    }
    else if ((stat->kind == StatKind_Defer))
    {
        Eval_defer(self, stat);
    }
    else if ((((stat->kind == StatKind_Break) || (stat->kind == StatKind_Continue)) && self->jump_out))
    {
        Eval_error(self, stat->line, String_from_c_string(""), "cannot leave a defer with", String_from_c_string(((stat->kind == StatKind_Break) ? "break" : "continue")));
    }
    else if ((stat->kind == StatKind_Case))
    {
        Eval_expr(self, stat->expr.data);
    }
    else if ((((stat->kind == StatKind_If) || (stat->kind == StatKind_While)) || (stat->kind == StatKind_Switch)))
    {
        int jump_out = self->jump_out;
        if ((stat->kind != StatKind_If))
        {
            self->jump_out = 0;
        }
        Eval_expr(self, stat->expr.data);
        Eval_block(self, stat->body.data);
        self->jump_out = jump_out;
        if ((stat->other.data != 0))
        {
            Eval_stat(self, stat->other.data);
        }
    }
    else if ((stat->kind == StatKind_Return))
    {
        Eval_ret(self, stat);
    }
    return Maybe_just_Type(Type_named("void"));
}

static void Eval_for_stat(Eval* self, Stat* stat)
{
    int vars_len = self->vars.length;
    if ((stat->init.data != 0))
    {
        Eval_stat(self, stat->init.data);
    }
    if ((stat->expr.data != 0))
    {
        Eval_expr(self, stat->expr.data);
    }
    if ((stat->step.data != 0))
    {
        Eval_expr(self, stat->step.data);
    }
    Eval_block(self, stat->body.data);
    self->vars.length = vars_len;
}

static void Eval_defer(Eval* self, Stat* stat)
{
    int jump_out = self->jump_out;
    (self->in_defer++);
    self->jump_out = 1;
    Eval_stat(self, stat->other.data);
    (self->in_defer--);
    self->jump_out = jump_out;
}

static void Eval_ret(Eval* self, Stat* stat)
{
    if ((self->in_defer > 0))
    {
        Eval_error(self, stat->line, String_from_c_string(""), "cannot leave a defer with", String_from_c_string("return"));
    }
    Maybe_Type want = Maybe_just_Type(Type_named("void"));
    Maybe_Type got = Maybe_just_Type(Type_named("void"));
    String span = (String){ 0 };
    if ((self->current->type.data != 0))
    {
        want = Eval_resolve(self, self->current->type.data[0]);
    }
    if ((stat->expr.data != 0))
    {
        got = Eval_expr(self, stat->expr.data);
        span = stat->expr.data->span;
    }
    Eval_check(self, stat->line, span, want, got);
}

void Eval_struct_decl(Eval* self, Decl* decl)
{
    for (int i = 0; (i < decl->fields.length); (i++))
    {
        Maybe_Type type = Type_erase(decl->fields.data[i].type, decl->generics);
        if ((type.kind == MaybeKind_Just))
        {
            Eval_type_ok(self, type.value, decl->fields.data[i].line);
        }
    }
}

void Eval_func(Eval* self, Decl* decl)
{
    self->current = decl;
    self->args.length = 0;
    self->vars.length = 0;
    for (int i = 0; (i < decl->fields.length); (i++))
    {
        Maybe_Type type = Eval_resolve(self, decl->fields.data[i].type);
        if ((type.kind == MaybeKind_Just))
        {
            Eval_type_ok(self, type.value, decl->line);
        }
        Eval_push_var(self, type, decl->fields.data[i].name, decl->fields.data[i].line);
    }
    Eval_snapshot(self, decl->line);
    if ((decl->type.data != 0))
    {
        Maybe_Type ret = Eval_resolve(self, decl->type.data[0]);
        if ((ret.kind == MaybeKind_Just))
        {
            Eval_type_ok(self, ret.value, decl->line);
        }
    }
    if ((decl->body.data == 0))
    {
        if (((decl->path.length != 2) || (Eval_find(self, DeclKind_Trait, decl->path.data[0]) < 0)))
        {
            Eval_error(self, decl->line, String_from_c_string(""), "func has no body", decl->path.data[(decl->path.length - 1)]);
        }
        return;
    }
    if ((decl->body.data->kind == ExprKind_Block))
    {
        Eval_block(self, decl->body.data);
    }
}

static Maybe_Type Maybe_just_Type(Type value)
{
    return (Maybe_Type){ .kind = MaybeKind_Just, .value = value, };
}

static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Diag) * self->capacity);
    }

    self->data[self->length++] = value;
}

static Maybe_Type Maybe_nothing_Type(void)
{
    return (Maybe_Type){ .kind = MaybeKind_Nothing, };
}

static void Dynarr_push_Type(Dynarr_Type* self, Type value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Type) * self->capacity);
    }

    self->data[self->length++] = value;
}

static int HashMap_find_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key)
{
    if ((self->heads.length == 0))
    {
        return (-1);
    }
    for (int i = self->heads.data[(String_hash(key) % self->heads.length)]; (i >= 0); i = self->next.data[i])
    {
        if (String_eq(self->keys.data[i], key))
        {
            return i;
        }
    }
    return (-1);
}

static void HashMap_set_String_Dynarr_int(HashMap_String_Dynarr_int* self, String key, Dynarr_int value)
{
    int at = HashMap_find_String_Dynarr_int(self, key);
    if ((at >= 0))
    {
        self->values.data[at] = value;
        return;
    }
    if (((self->keys.length * 2) >= self->heads.length))
    {
        HashMap_grow_String_Dynarr_int(self);
    }
    int h = (String_hash(key) % self->heads.length);
    Dynarr_push_String((&self->keys), key);
    Dynarr_push_Dynarr_int((&self->values), value);
    Dynarr_push_int((&self->next), self->heads.data[h]);
    self->heads.data[h] = (self->keys.length - 1);
}

static void Dynarr_push_int(Dynarr_int* self, int value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(int) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_push_String(Dynarr_String* self, String value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(String) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_push_Var(Dynarr_Var* self, Var value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Var) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_push_Maybe_Type(Dynarr_Maybe_Type* self, Maybe_Type value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Maybe_Type) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void HashMap_grow_String_Dynarr_int(HashMap_String_Dynarr_int* self)
{
    int size = (self->heads.length * 2);
    if ((size == 0))
    {
        size = 16;
    }
    Dynarr_free_int((&self->heads));
    for (int i = 0; (i < size); (i++))
    {
        Dynarr_push_int((&self->heads), (-1));
    }
    for (int i = 0; (i < self->keys.length); (i++))
    {
        int h = (String_hash(self->keys.data[i]) % size);
        self->next.data[i] = self->heads.data[h];
        self->heads.data[h] = i;
    }
}

static void Dynarr_push_Dynarr_int(Dynarr_Dynarr_int* self, Dynarr_int value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Dynarr_int) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_free_int(Dynarr_int* self)
{
    free(self->data);
    self->data = 0;
    self->length = 0;
    self->capacity = 0;
}

