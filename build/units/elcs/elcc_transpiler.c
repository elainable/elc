#include "elcc_transpiler.h"

static void Transpiler_func_typedef(Transpiler* self, Type type);
static int Transpiler_is_outside(Transpiler* self, Type type);
static void Transpiler_open_guard(Buf* out, Type type, char* kind, String name);
static void Transpiler_close_guard(Buf* out, Type type);
static char* Transpiler_tag(Transpiler* self, Type type);
static void Transpiler_signature(Transpiler* self, Decl* decl);
static void Transpiler_word(Transpiler* self, String word);
static void Transpiler_for_stat(Transpiler* self, Stat* stat);
static void Transpiler_expr_stat(Transpiler* self, Expr* expr);
static void Transpiler_ret(Transpiler* self, Stat* stat);
static void Transpiler_newline(Transpiler* self);
static void Transpiler_var(Transpiler* self, Decl* decl);
static void Transpiler_if_stat(Transpiler* self, Stat* stat);
static void Transpiler_else_stat(Transpiler* self, Stat* stat);
static void Transpiler_if_decl(Transpiler* self, Stat* stat);
static void Transpiler_if_var(Transpiler* self, Stat* stat);
static int Transpiler_is_jump(Stat* stat);
static void Transpiler_jump(Transpiler* self, char* word, int from);
static void Transpiler_ret_defers(Transpiler* self, Stat* stat);
static void Transpiler_loop_body(Transpiler* self, Expr* body, int is_loop);
static void Transpiler_try_check(Transpiler* self, Expr* expr);
static int Transpiler_try_keep(Transpiler* self, Expr* expr);
static Expr Transpiler_try_return(Expr* expr, int kind, Type ret);
static Expr Transpiler_try_field(Expr* expr, char* field);
static void Transpiler_do_block(Transpiler* self, Stat* stat, Expr* block);
static Maybe_Type Transpiler_do_target(Transpiler* self, Stat* stat);
static void Transpiler_do_bind(Transpiler* self, Decl* decl);
static void Transpiler_do_yield(Transpiler* self, Stat* stat);
static Type Transpiler_yield_type(Transpiler* self);
static void Transpiler_do_give(Transpiler* self, Expr* value);
static void Transpiler_sizeof_arg(Transpiler* self, Expr* expr);
static void Transpiler_bool_lit(Transpiler* self, Expr* expr);
static int Transpiler_open(Transpiler* self);
static void Transpiler_close(Transpiler* self, int parens);
static void Transpiler_cond(Transpiler* self, Expr* expr);
static void Transpiler_binary(Transpiler* self, Expr* expr);
static void Transpiler_operand(Transpiler* self, Expr* expr, int level, int is_right);
static int op_level(String op);
static int is_plain(int level, int outer, int is_right);
static void Transpiler_unary(Transpiler* self, Expr* expr);
static void Transpiler_postfix(Transpiler* self, Expr* expr);
static void Transpiler_cast(Transpiler* self, Expr* expr);
static void Transpiler_call(Transpiler* self, Expr* expr);
static void Transpiler_index(Transpiler* self, Expr* expr);
static Dynarr_Maybe_Type Transpiler_arg_types(Transpiler* self, Expr* call);
static void Transpiler_func_ref(Transpiler* self, Expr* expr, Decl* decl);
static void Transpiler_anon(Transpiler* self, Maybe_Type owner, String name);
static void Transpiler_include(Transpiler* self, Decl* decl);
static void Transpiler_macro(Transpiler* self, Decl* decl);
static void Transpiler_global(Transpiler* self, Decl* decl);
static void Transpiler_array_typedef(Transpiler* self, Decl* decl);
static void Transpiler_decl(Transpiler* self, Decl* decl);
static char* Transpiler_guard_name(char* unit);
static void Transpiler_guard(Buf* out, char* unit);
static String Transpiler_inst_text(Decl* decl, Dynarr_Type args);
static int Slice_has_String(Slice_String self, String value);
static Slice_String Dynarr_slice_String(Dynarr_String* self);
static void Dynarr_push_String(Dynarr_String* self, String value);
static void Dynarr_push_Type(Dynarr_Type* self, Type value);
static void Dynarr_push_Inst(Dynarr_Inst* self, Inst value);
static int is_alpha(char c);
static int is_digit(char c);
static void Dynarr_push_Stat(Dynarr_Stat* self, Stat value);
static void Eval_var(Eval* self, Decl* decl);
static Expr* Mem_box_Expr(Expr value);
static Decl* Mem_box_Decl(Decl value);
static void Dynarr_push_Expr(Dynarr_Expr* self, Expr value);
static Maybe_Type Maybe_nothing_Type(void);
static void Dynarr_push_Maybe_Type(Dynarr_Maybe_Type* self, Maybe_Type value);
static Maybe_Type Maybe_just_Type(Type value);
static Maybe_String HashMap_get_String_String(HashMap_String_String* self, String key);
static void HashMap_set_String_String(HashMap_String_String* self, String key, String value);
static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value);
static int Slice_find_String(Slice_String self, String value);
static Slice_String Slice_of_String(String* data, int len);
static Expr* Mem_alloc_Expr(int count);
static Decl* Mem_alloc_Decl(int count);
static int HashMap_find_String_String(HashMap_String_String* self, String key);
static Maybe_String Maybe_nothing_String(void);
static Maybe_String Maybe_just_String(String value);
static void HashMap_grow_String_String(HashMap_String_String* self);
static void Dynarr_push_int(Dynarr_int* self, int value);
static void Dynarr_free_int(Dynarr_int* self);

Transpiler Transpiler_new(Unit* unit)
{
    Eval eval = Eval_new(unit->decls, unit->decls.len, unit->names);
    return (Transpiler){ .eval = eval, .decl_names = Eval_c_name_map(&eval), };
}

void Transpiler_write(Transpiler* self)
{
    for (int i = 0; i < self->eval.decls.len; i++)
    {
        Transpiler_at(self, self->eval.decls.data[i].file, self->eval.decls.data[i].line);
        Transpiler_decl(self, &self->eval.decls.data[i]);
    }
    for (int i = 0; i < self->insts.len; i++)
    {
        Inst inst = self->insts.data[i];
        Transpiler_func(self, inst.decl, inst.args);
    }
    for (int i = 0; i < self->pending.len; i++)
    {
        Transpiler_ensure(self, self->pending.data[i]);
    }
}

String Transpiler_run(Transpiler* self)
{
    Buf c = (Buf){ 0 };
    Transpiler_write(self);
    Buf_add_str(&c, Buf_text(self->includes));
    Buf_add(&c, "\n");
    Buf_add_str(&c, Buf_text(self->types));
    Buf_add(&c, "\n");
    Buf_add_str(&c, Buf_text(self->structs));
    Buf_add_str(&c, Buf_text(self->protos));
    Buf_add_str(&c, Buf_text(self->locals));
    Buf_add(&c, "\n");
    Buf_add_str(&c, Buf_text(self->globals));
    Buf_add_str(&c, Buf_text(self->bodies));
    return Buf_text(c);
}

void Type_mangle(Type self, Buf* out)
{
    if (self.is_const)
    {
        Buf_add(out, "const_");
    }
    String name = Ns_c_name(self.name, 0);
    for (int i = 0; i < name.len; i++)
    {
        if (name.data[i] == ' ' || name.data[i] == '\n' || name.data[i] == '\t')
        {
            Buf_add_char(out, '_');
        }
        else
        {
            Buf_add_char(out, name.data[i]);
        }
    }
    for (int i = 0; i < self.args.len; i++)
    {
        Buf_add(out, "_");
        Type_mangle(self.args.data[i], out);
    }
    for (int i = 0; i < self.is_ptr; i++)
    {
        Buf_add(out, "p");
    }
}

void Transpiler_func_name(Buf* out, Decl* decl, Dynarr_Type args)
{
    for (int i = 0; i < decl->path.len; i++)
    {
        if (i > 0)
        {
            Buf_add(out, "_");
        }
        Buf_add_str(out, Eval_decl_c_name(decl, decl->path.data[i]));
    }
    for (int i = 0; i < args.len; i++)
    {
        Buf_add(out, "_");
        Type_mangle(args.data[i], out);
    }
}

int Transpiler_is_done(Transpiler* self, String name)
{
    for (int i = 0; i < self->done.len; i++)
    {
        if (String_eq(self->done.data[i], name))
        {
            return 1;
        }
    }
    return 0;
}

void Transpiler_ctype(Transpiler* self, Type type)
{
    type = Eval_expand(&self->eval, type);
    Type base = type;
    int index = Eval_find(&self->eval, DeclKind_Struct, type.name);
    base.is_ptr = 0;
    if (Type_is_func(base))
    {
        Transpiler_func_typedef(self, base);
    }
    if (index >= 0 && type.is_ptr > 0)
    {
        Transpiler_declare(self, base);
    }
    else if (index >= 0)
    {
        Transpiler_ensure(self, base);
    }
    if (type.is_const)
    {
        Buf_add(self->out, "const ");
        base.is_const = 0;
    }
    if (base.args.len > 0)
    {
        Type_mangle(base, self->out);
    }
    else
    {
        Buf_add_str(self->out, Eval_c_name(&self->eval, base.name));
    }
    for (int i = 0; i < type.is_ptr; i++)
    {
        Buf_add(self->out, "*");
    }
}

static void Transpiler_func_typedef(Transpiler* self, Type type)
{
    Buf name = (Buf){ 0 };
    Buf def = (Buf){ 0 };
    Buf* out = self->out;
    Type_mangle(type, &name);
    Transpiler_made(self, Buf_text(name), Type_text(type));
    if (Slice_has_String(Dynarr_slice_String(&self->typedefs), Buf_text(name)))
    {
        return;
    }
    Dynarr_push_String(&self->typedefs, Buf_text(name));
    self->out = &def;
    Buf_add(&def, "typedef ");
    Transpiler_ctype(self, type.args.data[0]);
    Buf_add(&def, " (*");
    Buf_add_str(&def, Buf_text(name));
    Buf_add(&def, ")(");
    if (type.args.len == 1)
    {
        Buf_add(&def, "void");
    }
    for (int i = 1; i < type.args.len; i++)
    {
        if (i > 1)
        {
            Buf_add(&def, ", ");
        }
        Transpiler_ctype(self, type.args.data[i]);
    }
    Buf_add(&def, ");\n");
    self->out = out;
    Transpiler_open_guard(&self->types, type, "TYPEDEF", Buf_text(name));
    Buf_add_str(&self->types, Buf_text(def));
    Transpiler_close_guard(&self->types, type);
}

void Transpiler_type(Transpiler* self, Type type)
{
    Maybe_Type resolved = Eval_resolve(&self->eval, type);
    if (resolved.kind == MaybeKind_Nothing)
    {
        Buf_add_str(self->out, Eval_c_name(&self->eval, type.name));
        return;
    }
    Transpiler_ctype(self, resolved.value);
}

static int Transpiler_is_outside(Transpiler* self, Type type)
{
    int index = Eval_find(&self->eval, DeclKind_Struct, type.name);
    if (index >= 0 && self->eval.decls.data[index].is_c)
    {
        return 1;
    }
    return self->unit != 0 && index >= 0 && type.args.len == 0 && self->eval.decls.data[index].unit != self->unit;
}

static void Transpiler_open_guard(Buf* out, Type type, char* kind, String name)
{
    if (type.args.len == 0)
    {
        return;
    }
    Buf_add(out, "#ifndef ELC_");
    Buf_add(out, kind);
    Buf_add(out, "_");
    Buf_add_str(out, name);
    Buf_add(out, "\n#define ELC_");
    Buf_add(out, kind);
    Buf_add(out, "_");
    Buf_add_str(out, name);
    Buf_add(out, "\n");
}

static void Transpiler_close_guard(Buf* out, Type type)
{
    if (type.args.len > 0)
    {
        Buf_add(out, "#endif\n");
    }
}

static char* Transpiler_tag(Transpiler* self, Type type)
{
    int index = Eval_find(&self->eval, DeclKind_Struct, type.name);
    if (index >= 0 && self->eval.decls.data[index].is_union)
    {
        return "union ";
    }
    return "struct ";
}

void Transpiler_declare(Transpiler* self, Type type)
{
    Buf name = (Buf){ 0 };
    Type_mangle(type, &name);
    if (type.args.len > 0)
    {
        Transpiler_made(self, Buf_text(name), Type_text(type));
    }
    if (Slice_has_String(Dynarr_slice_String(&self->typedefs), Buf_text(name)) || Transpiler_is_outside(self, type))
    {
        return;
    }
    Dynarr_push_String(&self->typedefs, Buf_text(name));
    Dynarr_push_Type(&self->pending, type);
    Transpiler_open_guard(&self->types, type, "TYPEDEF", Buf_text(name));
    Buf_add(&self->types, "typedef ");
    Buf_add(&self->types, Transpiler_tag(self, type));
    Buf_add_str(&self->types, Buf_text(name));
    Buf_add(&self->types, " ");
    Buf_add_str(&self->types, Buf_text(name));
    Buf_add(&self->types, ";\n");
    Transpiler_close_guard(&self->types, type);
}

void Transpiler_ensure(Transpiler* self, Type type)
{
    Buf name = (Buf){ 0 };
    Buf body = (Buf){ 0 };
    Buf* out = self->out;
    int index = Eval_find(&self->eval, DeclKind_Struct, type.name);
    Type_mangle(type, &name);
    if (type.args.len > 0)
    {
        Transpiler_made(self, Buf_text(name), Type_text(type));
    }
    if (index < 0 || Transpiler_is_done(self, Buf_text(name)) || Transpiler_is_outside(self, type))
    {
        return;
    }
    Transpiler_declare(self, type);
    Dynarr_push_String(&self->done, Buf_text(name));
    Decl* decl = &self->eval.decls.data[index];
    self->out = &body;
    Transpiler_open_guard(&body, type, "STRUCT", Buf_text(name));
    Buf_add(&body, Transpiler_tag(self, type));
    Buf_add_str(&body, Buf_text(name));
    Buf_add(&body, "\n{\n");
    for (int i = 0; i < decl->fields.len; i++)
    {
        Field field = decl->fields.data[i];
        Maybe_Type field_type = Type_subst(field.type, decl->generics, type.args);
        field_type.value.is_ptr -= field.sizes.len;
        Buf_add(&body, "    ");
        Transpiler_ctype(self, field_type.value);
        Buf_add(&body, " ");
        Buf_add_str(&body, field.name);
        Transpiler_sizes(self, field.sizes);
        Buf_add(&body, ";\n");
    }
    Buf_add(&body, "};\n");
    Transpiler_close_guard(&body, type);
    Buf_add(&body, "\n");
    self->out = out;
    Buf_add_str(&self->structs, Buf_text(body));
}

void Transpiler_enum_decl(Transpiler* self, Decl* decl)
{
    Buf* out = &self->types;
    String name = Eval_decl_c_name(decl, decl->name);
    Buf_add(out, "typedef enum\n{\n");
    for (int i = 0; i < decl->names.len; i++)
    {
        Buf_add(out, "    ");
        Buf_add_str(out, name);
        Buf_add(out, "_");
        Buf_add_str(out, decl->names.data[i]);
        Buf_add(out, ",\n");
    }
    Buf_add(out, "} ");
    Buf_add_str(out, name);
    Buf_add(out, ";\n\n");
}

void Transpiler_func(Transpiler* self, Decl* decl, Dynarr_Type args)
{
    Eval* eval = &self->eval;
    eval->current = decl;
    eval->args = args;
    Transpiler_at(self, decl->file, decl->line);
    eval->args.len = args.len;
    eval->vars.len = 0;
    self->out = &self->protos;
    if (decl->is_static || args.len > 0)
    {
        self->out = &self->locals;
    }
    Transpiler_signature(self, decl);
    Buf_add(self->out, ";\n");
    self->out = &self->bodies;
    Transpiler_line_alone(self, decl->line);
    Transpiler_signature(self, decl);
    Buf_add(self->out, "\n");
    for (int i = 0; i < decl->fields.len; i++)
    {
        Maybe_Type type = Eval_resolve(eval, decl->fields.data[i].type);
        Eval_push_var(eval, type, decl->fields.data[i].name, decl->fields.data[i].line);
    }
    if (decl->body->kind == ExprKind_Inline)
    {
        Transpiler_line_alone(self, decl->body->line);
        Buf_add(self->out, "{");
        Transpiler_raw(self, decl->body->text);
        Buf_add(self->out, "}");
    }
    else
    {
        Transpiler_block(self, decl->body);
    }
    Buf_add(self->out, "\n\n");
}

static void Transpiler_signature(Transpiler* self, Decl* decl)
{
    if (decl->is_static || self->eval.args.len > 0)
    {
        Buf_add(self->out, "static ");
    }
    if (decl->type == 0)
    {
        Buf_add(self->out, "void");
    }
    else
    {
        Transpiler_type(self, decl->type[0]);
    }
    Buf_add(self->out, " ");
    Transpiler_func_name(self->out, decl, self->eval.args);
    Buf_add(self->out, "(");
    if (decl->fields.len == 0)
    {
        Buf_add(self->out, "void");
    }
    for (int i = 0; i < decl->fields.len; i++)
    {
        if (i > 0)
        {
            Buf_add(self->out, ", ");
        }
        Transpiler_type(self, decl->fields.data[i].type);
        Buf_add(self->out, " ");
        Buf_add_str(self->out, decl->fields.data[i].name);
    }
    if (decl->is_variadic)
    {
        Buf_add(self->out, ", ...");
    }
    Buf_add(self->out, ")");
}

void Transpiler_request(Transpiler* self, Decl* decl, Dynarr_Type args)
{
    Buf name = (Buf){ 0 };
    Transpiler_func_name(&name, decl, args);
    Transpiler_made_func(self, Buf_text(name), decl, args);
    if (Transpiler_is_done(self, Buf_text(name)))
    {
        return;
    }
    Inst inst = (Inst){ .decl = decl, .args = args, };
    Dynarr_push_String(&self->done, Buf_text(name));
    Dynarr_push_Inst(&self->insts, inst);
}

void Transpiler_raw(Transpiler* self, String code)
{
    int i = 0;
    while (i < code.len)
    {
        int start = i;
        if (!is_alpha(code.data[i]))
        {
            Buf_add_char(self->out, code.data[i]);
            i++;
            continue;
        }
        while (i < code.len && (is_alpha(code.data[i]) || is_digit(code.data[i])))
        {
            i++;
        }
        String word = (String){ .data = code.data + start, .len = i - start, };
        Transpiler_word(self, word);
    }
}

static void Transpiler_word(Transpiler* self, String word)
{
    Decl* func = self->eval.current;
    for (int i = 0; i < func->generics.len && i < self->eval.args.len; i++)
    {
        if (String_eq(func->generics.data[i], word))
        {
            Transpiler_ctype(self, self->eval.args.data[i]);
            return;
        }
    }
    Buf_add_str(self->out, word);
}

void Transpiler_stat(Transpiler* self, Stat* stat)
{
    if (stat->kind == StatKind_Defer)
    {
        Dynarr_push_Stat(&self->defers, stat->other[0]);
        return;
    }
    Transpiler_line(self, stat->line);
    Transpiler_at(self, self->at_file, stat->line);
    Transpiler_newline(self);
    if (Transpiler_do_stat(self, stat))
    {
        return;
    }
    if (stat->kind == StatKind_Expr || stat->kind == StatKind_Return)
    {
        Transpiler_tries(self, stat->expr);
    }
    else if (stat->kind == StatKind_Decl)
    {
        Transpiler_tries(self, stat->decl->body);
    }
    switch (stat->kind)
    {
        case StatKind_Expr:
        Transpiler_expr_stat(self, stat->expr);
        break;
        case StatKind_Decl:
        Transpiler_var(self, stat->decl);
        break;
        case StatKind_If:
        Transpiler_if_stat(self, stat);
        break;
        case StatKind_While:
        Buf_add(self->out, "while (");
        Transpiler_value(self, stat->expr);
        Buf_add(self->out, ")");
        Transpiler_newline(self);
        Transpiler_loop_body(self, stat->body, 1);
        break;
        case StatKind_For:
        Transpiler_for_stat(self, stat);
        break;
        case StatKind_Switch:
        Buf_add(self->out, "switch (");
        Transpiler_value(self, stat->expr);
        Buf_add(self->out, ")");
        Transpiler_newline(self);
        Transpiler_loop_body(self, stat->body, 0);
        break;
        case StatKind_Case:
        Buf_add(self->out, "case ");
        Transpiler_value(self, stat->expr);
        Buf_add(self->out, ":");
        break;
        case StatKind_Default:
        Buf_add(self->out, "default:");
        break;
        case StatKind_Return:
        Transpiler_ret(self, stat);
        break;
        case StatKind_Break:
        Transpiler_jump(self, "break;", self->break_at);
        break;
        case StatKind_Continue:
        Transpiler_jump(self, "continue;", self->continue_at);
        break;
        case StatKind_Defer:
        case StatKind_Yield:
        break;
        case StatKind_Directive:
        Buf_add_str(self->out, stat->text);
        break;
    }
}

static void Transpiler_for_stat(Transpiler* self, Stat* stat)
{
    int vars_len = self->eval.vars.len;
    Buf_add(self->out, "for (");
    if (stat->init != 0 && stat->init->kind == StatKind_Decl)
    {
        Transpiler_var(self, stat->init->decl);
    }
    else if (stat->init != 0)
    {
        Transpiler_value(self, stat->init->expr);
        Buf_add(self->out, ";");
    }
    else
    {
        Buf_add(self->out, ";");
    }
    if (stat->expr != 0)
    {
        Buf_add(self->out, " ");
        Transpiler_value(self, stat->expr);
    }
    Buf_add(self->out, ";");
    if (stat->step != 0)
    {
        Buf_add(self->out, " ");
        Transpiler_value(self, stat->step);
    }
    Buf_add(self->out, ")");
    Transpiler_newline(self);
    Transpiler_loop_body(self, stat->body, 1);
    self->eval.vars.len = vars_len;
}

static void Transpiler_expr_stat(Transpiler* self, Expr* expr)
{
    if (expr->kind == ExprKind_Block)
    {
        Transpiler_block(self, expr);
    }
    else if (expr->kind == ExprKind_Inline)
    {
        Buf_add(self->out, "{");
        Transpiler_raw(self, expr->text);
        Buf_add(self->out, "}");
    }
    else
    {
        Transpiler_value(self, expr);
        Buf_add(self->out, ";");
    }
}

static void Transpiler_ret(Transpiler* self, Stat* stat)
{
    if (self->defers.len > 0)
    {
        Transpiler_ret_defers(self, stat);
        return;
    }
    Buf_add(self->out, "return");
    if (stat->expr != 0)
    {
        Buf_add(self->out, " ");
        Transpiler_value(self, stat->expr);
    }
    Buf_add(self->out, ";");
}

static void Transpiler_newline(Transpiler* self)
{
    Buf_add(self->out, "\n");
    for (int i = 0; i < self->indent; i++)
    {
        Buf_add(self->out, "    ");
    }
}

void Transpiler_line(Transpiler* self, int line)
{
    if (!self->lines)
    {
        return;
    }
    Buf_add(self->out, "\n#line ");
    Buf_add_int(self->out, line);
    Buf_add(self->out, " \"");
    Buf_add(self->out, self->eval.current->file);
    Buf_add(self->out, "\"");
}

void Transpiler_line_alone(Transpiler* self, int line)
{
    Transpiler_line(self, line);
    if (self->lines)
    {
        Buf_add(self->out, "\n");
    }
}

void Transpiler_block(Transpiler* self, Expr* expr)
{
    int vars_len = self->eval.vars.len;
    int defers_len = self->defers.len;
    Buf_add(self->out, "{");
    self->indent++;
    for (int i = 0; i < expr->stats.len; i++)
    {
        Transpiler_stat(self, &expr->stats.data[i]);
    }
    if (expr->stats.len == 0 || !Transpiler_is_jump(&expr->stats.data[expr->stats.len - 1]))
    {
        Transpiler_run_defers(self, defers_len);
    }
    self->defers.len = defers_len;
    self->indent--;
    Transpiler_newline(self);
    Buf_add(self->out, "}");
    self->eval.vars.len = vars_len;
}

void Transpiler_declarator(Transpiler* self, Type type, String name, Dynarr_Expr sizes)
{
    type.is_ptr -= sizes.len;
    Transpiler_type(self, type);
    Buf_add(self->out, " ");
    Buf_add_str(self->out, name);
    Transpiler_sizes(self, sizes);
}

void Transpiler_sizes(Transpiler* self, Dynarr_Expr sizes)
{
    for (int i = 0; i < sizes.len; i++)
    {
        Buf_add(self->out, "[");
        Transpiler_value(self, &sizes.data[i]);
        Buf_add(self->out, "]");
    }
}

static void Transpiler_var(Transpiler* self, Decl* decl)
{
    if (decl->is_static)
    {
        Buf_add(self->out, "static ");
    }
    Transpiler_declarator(self, decl->type[0], decl->name, decl->sizes);
    if (decl->body != 0)
    {
        Buf_add(self->out, " = ");
        Transpiler_value(self, decl->body);
    }
    Buf_add(self->out, ";");
    Eval_var(&self->eval, decl);
}

static void Transpiler_if_stat(Transpiler* self, Stat* stat)
{
    if (stat->init != 0 && String_is(stat->text, "<-"))
    {
        Transpiler_if_var(self, stat);
        return;
    }
    if (stat->init != 0)
    {
        Transpiler_if_decl(self, stat);
        return;
    }
    Buf_add(self->out, "if (");
    Transpiler_value(self, stat->expr);
    Buf_add(self->out, ")");
    Transpiler_newline(self);
    Transpiler_block(self, stat->body);
    Transpiler_else_stat(self, stat);
}

static void Transpiler_else_stat(Transpiler* self, Stat* stat)
{
    if (stat->other == 0)
    {
        return;
    }
    Transpiler_newline(self);
    Buf_add(self->out, "else");
    if (stat->other->kind == StatKind_If)
    {
        Buf_add(self->out, " ");
        Transpiler_if_stat(self, stat->other);
    }
    else
    {
        Transpiler_newline(self);
        Transpiler_block(self, stat->other->expr);
    }
}

static void Transpiler_if_decl(Transpiler* self, Stat* stat)
{
    int vars_len = self->eval.vars.len;
    Buf_add(self->out, "{");
    self->indent++;
    Transpiler_newline(self);
    Transpiler_tries(self, stat->init->decl->body);
    Transpiler_var(self, stat->init->decl);
    Transpiler_newline(self);
    Buf_add(self->out, "if (");
    Buf_add_str(self->out, stat->init->decl->name);
    Buf_add(self->out, ")");
    Transpiler_newline(self);
    Transpiler_block(self, stat->body);
    Transpiler_else_stat(self, stat);
    self->indent--;
    Transpiler_newline(self);
    Buf_add(self->out, "}");
    self->eval.vars.len = vars_len;
}

static void Transpiler_if_var(Transpiler* self, Stat* stat)
{
    Decl* decl = stat->init->decl;
    Expr* expr = decl->body;
    Maybe_Type type = Transpiler_kept(self, Eval_expr(&self->eval, expr->lhs));
    int vars_len = self->eval.vars.len;
    Buf name = (Buf){ 0 };
    if (type.kind == MaybeKind_Nothing)
    {
        return;
    }
    Buf_addf(&name, "elc_try%d", self->tries++);
    expr->text = Buf_text(name);
    Buf_add(self->out, "{");
    self->indent++;
    Transpiler_newline(self);
    Transpiler_declarator(self, type.value, expr->text, (Dynarr_Expr){ 0 });
    Buf_add(self->out, " = ");
    Transpiler_value(self, expr->lhs);
    Buf_add(self->out, ";");
    Eval_push_var(&self->eval, type, expr->text, expr->line);
    Transpiler_newline(self);
    Buf_add(self->out, "if (");
    Buf_add_str(self->out, expr->text);
    Buf_add(self->out, Eval_try_kind(type.value) == 1 ? ".kind == MaybeKind_Just)" : ".kind == ResultKind_Success)");
    Transpiler_newline(self);
    Decl var = decl[0];
    Expr body = stat->body[0];
    var.body = Mem_box_Expr(Transpiler_try_field(expr, "value"));
    body.stats = (Dynarr_Stat){ 0 };
    Dynarr_push_Stat(&body.stats, (Stat){ .kind = StatKind_Decl, .line = decl->line, .decl = Mem_box_Decl(var), });
    for (int i = 0; i < stat->body->stats.len; i++)
    {
        Dynarr_push_Stat(&body.stats, stat->body->stats.data[i]);
    }
    Transpiler_block(self, &body);
    Transpiler_else_stat(self, stat);
    self->indent--;
    Transpiler_newline(self);
    Buf_add(self->out, "}");
    self->eval.vars.len = vars_len;
}

void Transpiler_run_defers(Transpiler* self, int from)
{
    for (int i = self->defers.len - 1; i >= from; i--)
    {
        Stat defer = self->defers.data[i];
        Transpiler_stat(self, &defer);
    }
}

static int Transpiler_is_jump(Stat* stat)
{
    return stat->kind == StatKind_Return || stat->kind == StatKind_Break || stat->kind == StatKind_Continue;
}

static void Transpiler_jump(Transpiler* self, char* word, int from)
{
    if (self->defers.len > from)
    {
        Buf_add(self->out, "{");
        self->indent++;
        Transpiler_run_defers(self, from);
        Transpiler_newline(self);
    }
    Buf_add(self->out, word);
    if (self->defers.len > from)
    {
        self->indent--;
        Transpiler_newline(self);
        Buf_add(self->out, "}");
    }
}

static void Transpiler_ret_defers(Transpiler* self, Stat* stat)
{
    Buf_add(self->out, "{");
    self->indent++;
    if (stat->expr != 0)
    {
        Transpiler_newline(self);
        Transpiler_declarator(self, self->eval.current->type[0], String_from_c("elc_ret"), (Dynarr_Expr){ 0 });
        Buf_add(self->out, " = ");
        Transpiler_value(self, stat->expr);
        Buf_add(self->out, ";");
    }
    Transpiler_run_defers(self, 0);
    Transpiler_newline(self);
    Buf_add(self->out, stat->expr != 0 ? "return elc_ret;" : "return;");
    self->indent--;
    Transpiler_newline(self);
    Buf_add(self->out, "}");
}

static void Transpiler_loop_body(Transpiler* self, Expr* body, int is_loop)
{
    int break_at = self->break_at;
    int continue_at = self->continue_at;
    self->break_at = self->defers.len;
    if (is_loop)
    {
        self->continue_at = self->defers.len;
    }
    Transpiler_block(self, body);
    self->break_at = break_at;
    self->continue_at = continue_at;
}

void Transpiler_tries(Transpiler* self, Expr* expr)
{
    if (expr == 0 || expr->kind == ExprKind_Block)
    {
        return;
    }
    Transpiler_tries(self, expr->lhs);
    Transpiler_tries(self, expr->rhs);
    Transpiler_tries(self, expr->other);
    for (int i = 0; i < expr->args.len; i++)
    {
        Transpiler_tries(self, &expr->args.data[i]);
    }
    for (int i = 0; i < expr->fields.len; i++)
    {
        Transpiler_tries(self, expr->fields.data[i].value);
    }
    if (expr->kind == ExprKind_Try)
    {
        Transpiler_try_check(self, expr);
    }
}

static void Transpiler_try_check(Transpiler* self, Expr* expr)
{
    int kind = Transpiler_try_keep(self, expr);
    if (kind == 0)
    {
        return;
    }
    Type ret = Eval_expand(&self->eval, Eval_resolve(&self->eval, self->eval.current->type[0]).value);
    Stat stat = (Stat){ .kind = StatKind_Return, .line = expr->line, .expr = Mem_box_Expr(Transpiler_try_return(expr, kind, ret)), };
    if (self->defers.len > 0)
    {
        Transpiler_ret(self, &stat);
        Transpiler_newline(self);
        return;
    }
    Buf_add(self->out, "{");
    self->indent++;
    Transpiler_newline(self);
    Transpiler_ret(self, &stat);
    self->indent--;
    Transpiler_newline(self);
    Buf_add(self->out, "}");
    Transpiler_newline(self);
}

static int Transpiler_try_keep(Transpiler* self, Expr* expr)
{
    Maybe_Type type = Transpiler_kept(self, Eval_expr(&self->eval, expr->lhs));
    Buf name = (Buf){ 0 };
    if (type.kind == MaybeKind_Nothing)
    {
        return 0;
    }
    Buf_addf(&name, "elc_try%d", self->tries++);
    expr->text = Buf_text(name);
    Transpiler_declarator(self, type.value, expr->text, (Dynarr_Expr){ 0 });
    Buf_add(self->out, " = ");
    Transpiler_value(self, expr->lhs);
    Buf_add(self->out, ";");
    Eval_push_var(&self->eval, type, expr->text, expr->line);
    Transpiler_newline(self);
    Buf_add(self->out, "if (");
    Buf_add_str(self->out, expr->text);
    Buf_add(self->out, Eval_try_kind(type.value) == 1 ? ".kind == MaybeKind_Nothing)" : ".kind == ResultKind_Fail)");
    Transpiler_newline(self);
    return Eval_try_kind(type.value);
}

static Expr Transpiler_try_return(Expr* expr, int kind, Type ret)
{
    Expr callee = (Expr){ .kind = ExprKind_Path, .line = expr->line, .types = ret.args, };
    Expr call = (Expr){ .kind = ExprKind_Call, .line = expr->line, };
    Dynarr_push_String(&callee.path, String_from_c(kind == 1 ? "Maybe" : "Result"));
    Dynarr_push_String(&callee.path, String_from_c(kind == 1 ? "nothing" : "fail"));
    if (kind == 2)
    {
        Dynarr_push_Expr(&call.args, Transpiler_try_field(expr, "error"));
    }
    call.lhs = Mem_box_Expr(callee);
    return call;
}

static Expr Transpiler_try_field(Expr* expr, char* field)
{
    Expr var = (Expr){ .kind = ExprKind_Path, .line = expr->line, };
    Dynarr_push_String(&var.path, expr->text);
    return (Expr){ .kind = ExprKind_Member, .line = expr->line, .lhs = Mem_box_Expr(var), .text = String_from_c(field), };
}

void Transpiler_try_value(Transpiler* self, Expr* expr)
{
    Expr value = Transpiler_try_field(expr, "value");
    Transpiler_member(self, &value);
}

Maybe_Type Transpiler_kept(Transpiler* self, Maybe_Type type)
{
    if (type.kind == MaybeKind_Just)
    {
        type.value = Eval_expand(&self->eval, type.value);
    }
    return type;
}

int Transpiler_do_stat(Transpiler* self, Stat* stat)
{
    if (stat->kind == StatKind_Yield)
    {
        Transpiler_do_yield(self, stat);
        return 1;
    }
    if (stat->kind == StatKind_Decl && String_is(stat->text, "<-"))
    {
        Transpiler_do_bind(self, stat->decl);
        return 1;
    }
    Expr* block = Eval_do_place(&self->eval, stat);
    if (block == 0)
    {
        return 0;
    }
    Transpiler_do_block(self, stat, block);
    return 1;
}

static void Transpiler_do_block(Transpiler* self, Stat* stat, Expr* block)
{
    Maybe_Type type = Transpiler_do_target(self, stat);
    String name = self->do_name;
    Type do_type = self->do_type;
    Buf text = (Buf){ 0 };
    if (type.kind == MaybeKind_Nothing)
    {
        return;
    }
    Transpiler_tries(self, stat->expr);
    Buf_addf(&text, "elc_do%d", self->tries++);
    self->do_name = Buf_text(text);
    self->do_type = type.value;
    Transpiler_declarator(self, type.value, self->do_name, (Dynarr_Expr){ 0 });
    Buf_add(self->out, ";");
    Eval_push_var(&self->eval, type, self->do_name, stat->line);
    Transpiler_newline(self);
    Buf_add(self->out, "do");
    Transpiler_newline(self);
    Transpiler_block(self, block);
    Buf_add(self->out, " while (0);");
    Transpiler_newline(self);
    Expr value = (Expr){ .kind = ExprKind_Path, .line = stat->line, };
    Dynarr_push_String(&value.path, self->do_name);
    self->do_name = name;
    self->do_type = do_type;
    if (stat->kind == StatKind_Decl)
    {
        Decl var = stat->decl[0];
        var.body = Mem_box_Expr(value);
        Transpiler_var(self, &var);
    }
    else if (stat->kind == StatKind_Expr)
    {
        Expr assign = stat->expr[0];
        assign.rhs = Mem_box_Expr(value);
        Transpiler_expr_stat(self, &assign);
    }
    else
    {
        Stat ret = stat[0];
        ret.expr = Mem_box_Expr(value);
        Transpiler_ret(self, &ret);
    }
}

static Maybe_Type Transpiler_do_target(Transpiler* self, Stat* stat)
{
    Maybe_Type type = Maybe_nothing_Type();
    if (stat->kind == StatKind_Decl)
    {
        type = Eval_resolve(&self->eval, stat->decl->type[0]);
    }
    else if (stat->kind == StatKind_Expr)
    {
        type = Eval_expr(&self->eval, stat->expr->lhs);
    }
    else
    {
        type = Eval_resolve(&self->eval, self->eval.current->type[0]);
    }
    if (type.kind == MaybeKind_Just)
    {
        type.value = Eval_expand(&self->eval, type.value);
    }
    return type;
}

static void Transpiler_do_bind(Transpiler* self, Decl* decl)
{
    Expr* expr = decl->body;
    Transpiler_tries(self, expr->lhs);
    int kind = Transpiler_try_keep(self, expr);
    Expr gives = Transpiler_try_return(expr, kind, Transpiler_yield_type(self));
    Decl var = decl[0];
    if (kind == 0)
    {
        return;
    }
    Buf_add(self->out, "{");
    self->indent++;
    Transpiler_newline(self);
    Transpiler_do_give(self, &gives);
    self->indent--;
    Transpiler_newline(self);
    Buf_add(self->out, "}");
    Transpiler_newline(self);
    var.body = Mem_box_Expr(Transpiler_try_field(expr, "value"));
    Transpiler_var(self, &var);
}

static void Transpiler_do_yield(Transpiler* self, Stat* stat)
{
    Expr callee = (Expr){ .kind = ExprKind_Path, .line = stat->line, .types = self->do_type.args, };
    Expr call = (Expr){ .kind = ExprKind_Call, .line = stat->line, };
    Type type = Transpiler_yield_type(self);
    callee.types = type.args;
    Transpiler_tries(self, stat->expr);
    if (Eval_try_kind(type) == 0)
    {
        Transpiler_do_give(self, stat->expr);
        return;
    }
    Dynarr_push_String(&callee.path, String_from_c(Eval_try_kind(type) == 1 ? "Maybe" : "Result"));
    Dynarr_push_String(&callee.path, String_from_c(Eval_try_kind(type) == 1 ? "just" : "success"));
    Dynarr_push_Expr(&call.args, stat->expr[0]);
    call.lhs = Mem_box_Expr(callee);
    Transpiler_do_give(self, &call);
}

static Type Transpiler_yield_type(Transpiler* self)
{
    return self->do_name.len > 0 ? self->do_type : Eval_expand(&self->eval, Eval_gives(&self->eval));
}

static void Transpiler_do_give(Transpiler* self, Expr* value)
{
    if (self->do_name.len == 0)
    {
        Stat ret = (Stat){ .kind = StatKind_Return, .line = value->line, .expr = value, };
        Transpiler_ret(self, &ret);
        return;
    }
    Buf_add_str(self->out, self->do_name);
    Buf_add(self->out, " = ");
    Transpiler_value(self, value);
    Buf_add(self->out, ";");
    Transpiler_newline(self);
    Buf_add(self->out, "break;");
}

static void Transpiler_sizeof_arg(Transpiler* self, Expr* expr)
{
    if (expr->types.len > 0)
    {
        Transpiler_type(self, expr->types.data[0]);
    }
    else if (Eval_type_path(&self->eval, expr->lhs))
    {
        Transpiler_type(self, (Type){ .name = expr->lhs->path.data[0], });
    }
    else
    {
        Transpiler_expr(self, expr->lhs);
    }
}

void Transpiler_expr(Transpiler* self, Expr* expr)
{
    switch (expr->kind)
    {
        case ExprKind_IntLit:
        case ExprKind_FloatLit:
        case ExprKind_CharLit:
        case ExprKind_StringLit:
        Buf_add_str(self->out, expr->text);
        break;
        case ExprKind_BoolLit:
        Transpiler_bool_lit(self, expr);
        break;
        case ExprKind_Path:
        Transpiler_path(self, expr);
        break;
        case ExprKind_Unary:
        Transpiler_unary(self, expr);
        break;
        case ExprKind_Binary:
        Transpiler_binary(self, expr);
        break;
        case ExprKind_Cond:
        Transpiler_cond(self, expr);
        break;
        case ExprKind_Assign:
        Transpiler_expr(self, expr->lhs);
        Buf_add(self->out, " ");
        Buf_add_str(self->out, expr->text);
        Buf_add(self->out, " ");
        Transpiler_value(self, expr->rhs);
        break;
        case ExprKind_Postfix:
        Transpiler_postfix(self, expr);
        break;
        case ExprKind_Call:
        Transpiler_call(self, expr);
        break;
        case ExprKind_Index:
        Transpiler_index(self, expr);
        break;
        case ExprKind_Member:
        Transpiler_member(self, expr);
        break;
        case ExprKind_StructLit:
        Transpiler_struct_lit(self, expr);
        break;
        case ExprKind_Cast:
        Transpiler_cast(self, expr);
        break;
        case ExprKind_ArrayLit:
        Buf_add(self->out, "{ ");
        for (int i = 0; i < expr->args.len; i++)
        {
            Transpiler_value(self, &expr->args.data[i]);
            Buf_add(self->out, ", ");
        }
        Buf_add(self->out, "}");
        break;
        case ExprKind_Sizeof:
        Buf_add(self->out, "sizeof(");
        Transpiler_sizeof_arg(self, expr);
        Buf_add(self->out, ")");
        break;
        case ExprKind_Type:
        Transpiler_type(self, expr->types.data[0]);
        break;
        case ExprKind_Try:
        Transpiler_try_value(self, expr);
        break;
        case ExprKind_Inline:
        Buf_add(self->out, "(");
        Transpiler_raw(self, Inline_value(expr->text));
        Buf_add(self->out, ")");
        break;
        default:
        break;
    }
}

static void Transpiler_bool_lit(Transpiler* self, Expr* expr)
{
    if (String_is(expr->text, "true"))
    {
        Buf_add(self->out, "1");
    }
    else
    {
        Buf_add(self->out, "0");
    }
}

void Transpiler_value(Transpiler* self, Expr* expr)
{
    self->bare = expr->kind == ExprKind_Binary || expr->kind == ExprKind_Cond || expr->kind == ExprKind_Unary || expr->kind == ExprKind_Postfix || expr->kind == ExprKind_Cast;
    Transpiler_expr(self, expr);
}

static int Transpiler_open(Transpiler* self)
{
    int parens = !self->bare;
    self->bare = 0;
    if (parens)
    {
        Buf_add(self->out, "(");
    }
    return parens;
}

static void Transpiler_close(Transpiler* self, int parens)
{
    if (parens)
    {
        Buf_add(self->out, ")");
    }
}

static void Transpiler_cond(Transpiler* self, Expr* expr)
{
    int parens = Transpiler_open(self);
    Transpiler_operand(self, expr->lhs, 0, 0);
    Buf_add(self->out, " ? ");
    Transpiler_operand(self, expr->rhs, 0, 0);
    Buf_add(self->out, " : ");
    Transpiler_operand(self, expr->other, 0, 0);
    Transpiler_close(self, parens);
}

static void Transpiler_binary(Transpiler* self, Expr* expr)
{
    int parens = Transpiler_open(self);
    int level = op_level(expr->text);
    Transpiler_operand(self, expr->lhs, level, 0);
    Buf_add(self->out, " ");
    Buf_add_str(self->out, expr->text);
    Buf_add(self->out, " ");
    Transpiler_operand(self, expr->rhs, level, 1);
    Transpiler_close(self, parens);
}

static void Transpiler_operand(Transpiler* self, Expr* expr, int level, int is_right)
{
    if (expr->kind == ExprKind_Unary || expr->kind == ExprKind_Postfix || expr->kind == ExprKind_Cast)
    {
        self->bare = 1;
    }
    else if (expr->kind == ExprKind_Binary)
    {
        self->bare = is_plain(op_level(expr->text), level, is_right);
    }
    Transpiler_expr(self, expr);
}

static int op_level(String op)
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

static int is_plain(int level, int outer, int is_right)
{
    if (level == 0)
    {
        return 0;
    }
    if (level == outer)
    {
        return !is_right && (level <= 2 || level >= 9);
    }
    if (outer <= 2)
    {
        return level >= 6 && level != 8;
    }
    if (outer == 6 || outer == 7)
    {
        return level >= 9;
    }
    return outer == 9 && level == 10;
}

static void Transpiler_unary(Transpiler* self, Expr* expr)
{
    int parens = Transpiler_open(self);
    Buf_add_str(self->out, expr->text);
    Transpiler_expr(self, expr->lhs);
    Transpiler_close(self, parens);
}

static void Transpiler_postfix(Transpiler* self, Expr* expr)
{
    int parens = Transpiler_open(self);
    Transpiler_expr(self, expr->lhs);
    Buf_add_str(self->out, expr->text);
    Transpiler_close(self, parens);
}

static void Transpiler_cast(Transpiler* self, Expr* expr)
{
    int parens = Transpiler_open(self);
    Type type = expr->types.data[0];
    type.is_ptr -= expr->args.len;
    Buf_add(self->out, "(");
    Transpiler_type(self, type);
    Transpiler_sizes(self, expr->args);
    Buf_add(self->out, ")");
    Transpiler_expr(self, expr->lhs);
    Transpiler_close(self, parens);
}

static void Transpiler_call(Transpiler* self, Expr* expr)
{
    Expr* call = self->call;
    self->call = expr;
    Transpiler_expr(self, expr->lhs);
    self->call = call;
    Buf_add(self->out, "(");
    for (int i = 0; i < expr->args.len; i++)
    {
        if (i > 0)
        {
            Buf_add(self->out, ", ");
        }
        Transpiler_value(self, &expr->args.data[i]);
    }
    Buf_add(self->out, ")");
}

static void Transpiler_index(Transpiler* self, Expr* expr)
{
    Maybe_Type type = Eval_unalias_maybe(&self->eval, Eval_expr(&self->eval, expr->lhs));
    int at = -1;
    if (type.kind == MaybeKind_Just && type.value.is_ptr == 0)
    {
        at = Eval_index_func(&self->eval, type.value);
    }
    if (at < 0)
    {
        Transpiler_expr(self, expr->lhs);
        Buf_add(self->out, "[");
        Transpiler_value(self, expr->rhs);
        Buf_add(self->out, "]");
        return;
    }
    Decl* decl = &self->eval.decls.data[at];
    Dynarr_Type args = (Dynarr_Type){ 0 };
    Type kept = Eval_expand(&self->eval, Eval_expr(&self->eval, expr->lhs).value);
    for (int i = 0; i < kept.args.len; i++)
    {
        Dynarr_push_Type(&args, kept.args.data[i]);
    }
    if (decl->generics.len > 0 || (self->unit != 0 && decl->is_static && decl->unit != self->unit))
    {
        Transpiler_request(self, decl, args);
    }
    Buf_add(self->out, "(*");
    Transpiler_func_name(self->out, decl, args);
    Buf_add(self->out, "(");
    Transpiler_expr(self, expr->lhs);
    Buf_add(self->out, ", ");
    Transpiler_value(self, expr->rhs);
    Buf_add(self->out, "))");
}

void Transpiler_path(Transpiler* self, Expr* expr)
{
    String last = expr->path.data[expr->path.len - 1];
    int index = Eval_find_call(&self->eval, expr->path);
    if (expr->path.len == 1 && Eval_find_var(&self->eval, last) >= 0)
    {
        Buf_add_str(self->out, last);
    }
    else if (expr->path.len == 2 && Eval_is_enum_member(&self->eval, expr->path.data[0], last))
    {
        Buf_add_str(self->out, Eval_c_name(&self->eval, expr->path.data[0]));
        Buf_add(self->out, "_");
        Buf_add_str(self->out, last);
    }
    else if (index >= 0)
    {
        if (self->call != 0 && self->call->lhs == expr && Eval_trait_impl(&self->eval, self->call, &self->eval.decls.data[index]) >= 0)
        {
            index = Eval_trait_impl(&self->eval, self->call, &self->eval.decls.data[index]);
        }
        Transpiler_func_ref(self, expr, &self->eval.decls.data[index]);
    }
    else
    {
        Buf_add_str(self->out, Eval_c_name(&self->eval, last));
    }
}

static Dynarr_Maybe_Type Transpiler_arg_types(Transpiler* self, Expr* call)
{
    Dynarr_Maybe_Type types = (Dynarr_Maybe_Type){ 0 };
    for (int i = 0; i < call->args.len; i++)
    {
        Maybe_Type type = Eval_expr(&self->eval, &call->args.data[i]);
        if (type.kind == MaybeKind_Just)
        {
            type.value = Eval_expand(&self->eval, type.value);
        }
        Dynarr_push_Maybe_Type(&types, type);
    }
    return types;
}

static void Transpiler_func_ref(Transpiler* self, Expr* expr, Decl* decl)
{
    Dynarr_Type args = (Dynarr_Type){ 0 };
    Dynarr_Type types = expr->types;
    if (types.len == 0 && decl->generics.len > 0 && self->call != 0 && self->call->lhs == expr)
    {
        types = Eval_type_args(&self->eval, expr, decl, Transpiler_arg_types(self, self->call));
    }
    for (int i = 0; i < types.len; i++)
    {
        Maybe_Type arg = Eval_resolve(&self->eval, types.data[i]);
        Dynarr_push_Type(&args, Eval_expand(&self->eval, arg.value));
    }
    if (decl->generics.len > 0 || (self->unit != 0 && decl->is_static && decl->unit != self->unit))
    {
        Transpiler_request(self, decl, args);
    }
    Transpiler_func_name(self->out, decl, args);
}

void Transpiler_member(Transpiler* self, Expr* expr)
{
    Maybe_Type owner = Eval_unalias_maybe(&self->eval, Eval_expr(&self->eval, expr->lhs));
    Transpiler_expr(self, expr->lhs);
    if (owner.kind == MaybeKind_Just && owner.value.is_ptr > 0)
    {
        Buf_add(self->out, "->");
    }
    else
    {
        Buf_add(self->out, ".");
    }
    Transpiler_anon(self, owner, expr->text);
    Buf_add_str(self->out, expr->text);
}

static void Transpiler_anon(Transpiler* self, Maybe_Type owner, String name)
{
    if (owner.kind == MaybeKind_Nothing)
    {
        return;
    }
    int index = Eval_find(&self->eval, DeclKind_Struct, owner.value.name);
    if (index < 0)
    {
        return;
    }
    int anon = Eval_anon_of(&self->eval, &self->eval.decls.data[index], name);
    if (anon >= 0)
    {
        Buf_add_str(self->out, self->eval.decls.data[index].fields.data[anon].name);
        Buf_add(self->out, ".");
    }
}

void Transpiler_struct_lit(Transpiler* self, Expr* expr)
{
    Buf_add(self->out, "(");
    Transpiler_type(self, expr->types.data[0]);
    Buf_add(self->out, "){ ");
    if (expr->fields.len == 0)
    {
        Buf_add(self->out, "0 ");
    }
    Type type = Eval_unalias(&self->eval, expr->types.data[0]);
    for (int i = 0; i < expr->fields.len; i++)
    {
        Buf_add(self->out, ".");
        Transpiler_anon(self, Maybe_just_Type(type), expr->fields.data[i].name);
        Buf_add_str(self->out, expr->fields.data[i].name);
        Buf_add(self->out, " = ");
        Transpiler_value(self, expr->fields.data[i].value);
        Buf_add(self->out, ", ");
    }
    Buf_add(self->out, "}");
}

static void Transpiler_include(Transpiler* self, Decl* decl)
{
    if (Transpiler_is_done(self, decl->name))
    {
        return;
    }
    Dynarr_push_String(&self->done, decl->name);
    Buf_add(&self->includes, "#include ");
    Buf_add_str(&self->includes, decl->name);
    Buf_add(&self->includes, "\n");
}

static void Transpiler_macro(Transpiler* self, Decl* decl)
{
    int i = 0;
    Buf_add(&self->includes, "#define ");
    Buf_add_str(&self->includes, Eval_decl_c_name(decl, decl->name));
    if (decl->has_params)
    {
        Buf_add(&self->includes, "(");
        while (i < decl->names.len)
        {
            if (i > 0)
            {
                Buf_add(&self->includes, ", ");
            }
            Buf_add_str(&self->includes, decl->names.data[i]);
            i++;
        }
        if (decl->is_variadic && i > 0)
        {
            Buf_add(&self->includes, ", ");
        }
        if (decl->is_variadic)
        {
            Buf_add(&self->includes, "...");
        }
        Buf_add(&self->includes, ")");
    }
    Buf_add_str(&self->includes, decl->code);
    Buf_add(&self->includes, "\n");
}

static void Transpiler_global(Transpiler* self, Decl* decl)
{
    self->eval.current = decl;
    self->out = &self->globals;
    if (decl->is_static)
    {
        Buf_add(self->out, "static ");
    }
    Transpiler_declarator(self, decl->type[0], Eval_decl_c_name(decl, decl->name), decl->sizes);
    if (decl->body != 0)
    {
        Buf_add(self->out, " = ");
        Transpiler_value(self, decl->body);
    }
    Buf_add(self->out, ";\n");
    if (!decl->is_static)
    {
        self->out = &self->protos;
        Buf_add(self->out, "extern ");
        Transpiler_declarator(self, decl->type[0], Eval_decl_c_name(decl, decl->name), decl->sizes);
        Buf_add(self->out, ";\n");
    }
}

static void Transpiler_array_typedef(Transpiler* self, Decl* decl)
{
    Buf* out = self->out;
    Buf line = (Buf){ 0 };
    self->eval.current = decl;
    self->out = &line;
    Buf_add(self->out, "typedef ");
    Transpiler_declarator(self, decl->type[0], Eval_decl_c_name(decl, decl->name), decl->sizes);
    Buf_add(self->out, ";\n");
    self->out = out;
    Buf_add_str(&self->structs, Buf_text(line));
    Buf_free(&line);
}

static void Transpiler_decl(Transpiler* self, Decl* decl)
{
    if (decl->is_c || (self->unit != 0 && decl->unit != self->unit))
    {
        return;
    }
    if (Decl_is_c_header(decl))
    {
        Transpiler_include(self, decl);
    }
    else if (decl->kind == DeclKind_Enum)
    {
        Transpiler_enum_decl(self, decl);
    }
    else if (decl->kind == DeclKind_Struct && decl->generics.len == 0)
    {
        Type type = (Type){ .name = decl->name, };
        Transpiler_ensure(self, type);
    }
    else if (decl->kind == DeclKind_Func && decl->generics.len == 0)
    {
        Transpiler_func(self, decl, (Dynarr_Type){ 0 });
    }
    else if (decl->kind == DeclKind_Var)
    {
        Transpiler_global(self, decl);
    }
    else if (decl->kind == DeclKind_Macro && !decl->is_elc)
    {
        Transpiler_macro(self, decl);
    }
    else if (decl->kind == DeclKind_Inline)
    {
        Buf_add_str(&self->types, decl->code);
        Buf_add(&self->types, "\n");
    }
    else if (decl->kind == DeclKind_Alias && decl->sizes.len > 0)
    {
        Transpiler_array_typedef(self, decl);
    }
}

static char* Transpiler_guard_name(char* unit)
{
    char *name = strdup(unit);

    for (char *c = name; *c; c++)
    {
        *c = isalnum((unsigned char)*c) ? toupper((unsigned char)*c) : '_';
    }

    return name;
}

static void Transpiler_guard(Buf* out, char* unit)
{
    Buf_add(out, "ELC_");
    Buf_add(out, Transpiler_guard_name(unit));
}

String Transpiler_header(Transpiler* self, char* name)
{
    Buf h = (Buf){ 0 };
    Buf_add(&h, "#ifndef ");
    Transpiler_guard(&h, name);
    Buf_add(&h, "\n#define ");
    Transpiler_guard(&h, name);
    Buf_add(&h, "\n\n");
    Buf_add_str(&h, Buf_text(self->includes));
    for (int i = 0; i < self->deps.len; i++)
    {
        Buf_add(&h, "#include \"");
        Buf_add(&h, self->deps.data[i]);
        Buf_add(&h, "\"\n");
    }
    Buf_add(&h, "\n");
    Buf_add_str(&h, Buf_text(self->types));
    Buf_add(&h, "\n");
    Buf_add_str(&h, Buf_text(self->structs));
    Buf_add_str(&h, Buf_text(self->protos));
    Buf_add(&h, "\n#endif\n");
    return Buf_text(h);
}

String Transpiler_source(Transpiler* self, char* name)
{
    Buf c = (Buf){ 0 };
    Buf_add(&c, "#include \"");
    Buf_add(&c, name);
    Buf_add(&c, "\"\n\n");
    Buf_add_str(&c, Buf_text(self->locals));
    Buf_add(&c, "\n");
    Buf_add_str(&c, Buf_text(self->globals));
    Buf_add_str(&c, Buf_text(self->bodies));
    return Buf_text(c);
}

static String Transpiler_inst_text(Decl* decl, Dynarr_Type args)
{
    Buf out = (Buf){ 0 };
    for (int i = 0; i < decl->path.len; i++)
    {
        if (i > 0)
        {
            Buf_add(&out, "::");
        }
        Buf_add_str(&out, decl->path.data[i]);
    }
    Buf_add(&out, "<");
    for (int i = 0; i < args.len; i++)
    {
        if (i > 0)
        {
            Buf_add(&out, ", ");
        }
        Buf_add_str(&out, Type_text(args.data[i]));
    }
    Buf_add(&out, ">");
    return Buf_text(out);
}

void Transpiler_made(Transpiler* self, String c_name, String name)
{
    String other = name;
    {
        Maybe_String elc_try0 = HashMap_get_String_String(&self->decl_names, c_name);
        if (elc_try0.kind == MaybeKind_Just)
        {
            String decl = elc_try0.value;
            other = decl;
        }
        else {
            Maybe_String elc_try1 = HashMap_get_String_String(&self->made, c_name);
            if (elc_try1.kind == MaybeKind_Just)
            {
                String made = elc_try1.value;
                other = made;
            }
            else
            {
                HashMap_set_String_String(&self->made, c_name, name);
                return;
            }
        }
    }
    if (String_eq(other, name) || Slice_has_String(Dynarr_slice_String(&self->clashes), c_name))
    {
        return;
    }
    Buf msg = (Buf){ 0 };
    Buf_addf(&msg, "`%.*s` is `%.*s` in C, as is", name.len, name.data, c_name.len, c_name.data);
    Dynarr_push_String(&self->clashes, c_name);
    Dynarr_push_Diag(&self->diags, (Diag){ .file = self->at_file, .line = self->at_line, .msg = Buf_text(msg).data, .name = other, });
}

void Transpiler_made_func(Transpiler* self, String c_name, Decl* decl, Dynarr_Type args)
{
    if (args.len > 0)
    {
        Transpiler_made(self, c_name, Transpiler_inst_text(decl, args));
    }
}

void Transpiler_at(Transpiler* self, char* file, int line)
{
    self->at_file = file;
    self->at_line = line;
}

static int Slice_has_String(Slice_String self, String value)
{
    return Slice_find_String(self, value) >= 0;
}

static Slice_String Dynarr_slice_String(Dynarr_String* self)
{
    return Slice_of_String(self->data, self->len);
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

static void Dynarr_push_Inst(Dynarr_Inst* self, Inst value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Inst) * self->cap, sizeof(Inst) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static int is_alpha(char c)
{
    return isalpha((unsigned char)c) || c == '_';
}

static int is_digit(char c)
{
    return isdigit((unsigned char)c);
}

static void Dynarr_push_Stat(Dynarr_Stat* self, Stat value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Stat) * self->cap, sizeof(Stat) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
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

static Expr* Mem_box_Expr(Expr value)
{
    Expr* at = Mem_alloc_Expr(1);
    at[0] = value;
    return at;
}

static Decl* Mem_box_Decl(Decl value)
{
    Decl* at = Mem_alloc_Decl(1);
    at[0] = value;
    return at;
}

static void Dynarr_push_Expr(Dynarr_Expr* self, Expr value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Expr) * self->cap, sizeof(Expr) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Maybe_Type Maybe_nothing_Type(void)
{
    return (Maybe_Type){ .kind = MaybeKind_Nothing, };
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

static Maybe_Type Maybe_just_Type(Type value)
{
    return (Maybe_Type){ .kind = MaybeKind_Just, .value = value, };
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

static Expr* Mem_alloc_Expr(int count)
{
    return malloc(sizeof(Expr) * count);
}

static Decl* Mem_alloc_Decl(int count)
{
    return malloc(sizeof(Decl) * count);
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

static Maybe_String Maybe_nothing_String(void)
{
    return (Maybe_String){ .kind = MaybeKind_Nothing, };
}

static Maybe_String Maybe_just_String(String value)
{
    return (Maybe_String){ .kind = MaybeKind_Just, .value = value, };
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

static void Dynarr_free_int(Dynarr_int* self)
{
    Alloc_resize(self->alloc, self->data, sizeof(int) * self->cap, 0);
    self->data = 0;
    self->len = 0;
    self->cap = 0;
}

