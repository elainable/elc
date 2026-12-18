#include "elcc_parser.h"

static int is_alpha(char c);
static int is_digit(char c);
static int symbol_len(char* s);
static void Lexer_skip(Lexer* self);
static int number_len(char* s);
static void Lexer_skip_quoted(Lexer* self);
static int Parser_is_number_word(String word);
static Type Parser_func_type(Parser* self);
static int Parser_is_path_next(Parser self);
static Expr Parser_ternary(Parser* self);
static int Parser_is_assign(Parser* self);
static int precedence(String op);
static String Parser_op(Parser* self);
static Expr Parser_binary(Parser* self, int min);
static int Parser_is_bare_generic(Parser self);
static int Parser_type_parens(Parser self);
static int Parser_type_ahead(Parser* self);
static int Parser_is_type_arg(Parser self);
static Token Parser_after_parens(Parser self);
static int Parser_is_cast(Parser self);
static int Parser_is_array_cast(Parser self);
static Expr Parser_cast(Parser* self);
static Expr Parser_unary(Parser* self);
static int Parser_is_try(Parser self);
static Expr Parser_type_arg(Parser* self);
static Expr Parser_postfix(Parser* self);
static Expr Parser_apply(Parser* self);
static Expr Parser_primary(Parser* self);
static Expr Parser_path(Parser* self);
static int Parser_is_struct_lit(Parser self);
static Expr Parser_struct_lit(Parser* self);
static void Parser_end(Parser* self);
static Stat Parser_directive_stat(Parser* self, Stat stat);
static void Parser_cond(Parser* self, Stat* stat);
static Stat Parser_if_stat(Parser* self, Stat stat);
static int Parser_is_var_cond(Parser self);
static Stat Parser_for_stat(Parser* self, Stat stat);
static Expr Parser_do_block(Parser* self, Token token);
static Expr Parser_do_body(Parser* self);
static void Parser_bind(Parser* self, Stat* stat);
static int Parser_is_var(Parser self);
static int Parser_is_var_init(Parser self);
static int Parser_is_bind(Parser self);
static void Parser_eat_bind(Parser* self);
static int Parser_var_name(Parser* self);
static Stat Parser_var(Parser* self, Stat stat);
static Expr Parser_array_lit(Parser* self);
static Field Parser_field(Parser* self);
static Decl Parser_struct_decl(Parser* self, Decl decl);
static int Parser_is_inner(Parser self);
static Field Parser_inner(Parser* self, Decl* owner);
static Decl Parser_typedef_decl(Parser* self, Decl decl);
static Decl Parser_enum_decl(Parser* self, Decl decl);
static Attr Parser_attr(Parser* self);
static Decl Parser_directive(Parser* self, Decl decl);
static String Parser_quoted(Parser* self);
static Decl Parser_include(Parser* self, Decl decl);
static Decl Parser_import(Parser* self, Decl decl);
static Decl Parser_define(Parser* self, Decl decl);
static void Parser_generics(Parser* self, Decl* decl);
static void Parser_bound(Parser* self, Decl* decl, String name);
static Decl Parser_func(Parser* self, Decl decl);
static void Parser_signature(Parser* self, Decl* decl);
static Expr Parser_lambda(Parser* self, Token start);
static int Parser_is_lambda(Parser self);
static void Parser_lambda_path(Parser* self, Dynarr_String* path);
static Decl Parser_trait_decl(Parser* self, Decl decl);
static Decl Parser_impl_func(Parser* self, Decl decl);
static void Dynarr_push_Decl(Dynarr_Decl* self, Decl value);
static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value);
static void Dynarr_push_Type(Dynarr_Type* self, Type value);
static void Dynarr_push_String(Dynarr_String* self, String value);
static Expr* Mem_box_Expr(Expr value);
static void Dynarr_push_Expr(Dynarr_Expr* self, Expr value);
static void Dynarr_push_FieldInit(Dynarr_FieldInit* self, FieldInit value);
static Stat* Mem_box_Stat(Stat value);
static Decl* Mem_box_Decl(Decl value);
static void Dynarr_push_Stat(Dynarr_Stat* self, Stat value);
static Type* Mem_box_Type(Type value);
static void Dynarr_push_Attr(Dynarr_Attr* self, Attr value);
static void Dynarr_push_Field(Dynarr_Field* self, Field value);
static void Dynarr_push_Bound(Dynarr_Bound* self, Bound value);
static Expr* Mem_alloc_Expr(int count);
static Stat* Mem_alloc_Stat(int count);
static Decl* Mem_alloc_Decl(int count);
static Type* Mem_alloc_Type(int count);

Parser Parser_new(char* src)
{
    Parser parser = (Parser){ .lexer = Lexer_new(src), };
    parser.token = Lexer_next(&parser.lexer);
    return parser;
}

void Parser_file(Parser* self, Dynarr_Decl* decls)
{
    while (self->token.kind != TokenKind_End)
    {
        Dynarr_push_Decl(decls, Parser_decl(self));
        for (int i = 0; i < self->inner.len; i++)
        {
            Dynarr_push_Decl(decls, self->inner.data[i]);
        }
        self->inner.len = 0;
    }
    if (self->lexer.error != 0)
    {
        self->diags.len = 0;
        Diag diag = (Diag){ .line = self->lexer.error_line, .span = (String){ .data = self->lexer.error_at, .len = 1, }, .msg = self->lexer.error, };
        Dynarr_push_Diag(&self->diags, diag);
    }
}

Lexer Lexer_new(char* src)
{
    return (Lexer){ .src = src, .pos = 0, .line = 1, .error = 0, .error_line = 0, .error_at = 0, };
}

void Lexer_stop(Lexer* self)
{
    self->pos += strlen(self->src + self->pos);
}

void Lexer_fail(Lexer* self, char* msg)
{
    if (self->error == 0)
    {
        self->error = msg;
        self->error_line = self->line;
        self->error_at = self->src + self->pos;
    }
    Lexer_stop(self);
}

static int is_alpha(char c)
{
    return isalpha((unsigned char)c) || c == '_';
}

static int is_digit(char c)
{
    return isdigit((unsigned char)c);
}

static int symbol_len(char* s)
{
    const char *ops[] = { "::", "->", "==", "!=", "<=", ">=", "&&", "||", "++", "--",
                          "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<", "?=" };

    if ((s[0] == '<' || s[0] == '>') && s[1] == s[0] && s[2] == '=')
    {
        return 3;
    }

    for (int i = 0; i < 20; i++)
    {
        if (s[0] == ops[i][0] && s[1] == ops[i][1])
        {
            return 2;
        }
    }

    return 1;
}

static void Lexer_skip(Lexer* self)
{
    for (;;)
    {
        char* s = self->src + self->pos;
        if (s[0] == '\n')
        {
            self->line++;
        }
        if (s[0] == ' ' || s[0] == '\t' || s[0] == '\r' || s[0] == '\n')
        {
            self->pos++;
        }
        else if (s[0] == '/' && s[1] == '/')
        {
            while (self->src[self->pos] != '\n' && self->src[self->pos] != 0)
            {
                self->pos++;
            }
        }
        else
        {
            return;
        }
    }
}

static int number_len(char* s)
{
    int len = 1;
    while (is_digit(s[len]) || is_alpha(s[len]) || s[len] == '.' || ((s[len] == '+' || s[len] == '-') && String_has(String_from_c("eEpP"), s[len - 1])))
    {
        len++;
    }
    return len;
}

int Lexer_is_float(String text)
{
    int hex = text.len > 1 && text.data[0] == '0' && (text.data[1] == 'x' || text.data[1] == 'X');
    return String_has(text, '.') || String_has(text, 'p') || String_has(text, 'P') || (!hex && (String_has(text, 'e') || String_has(text, 'E')));
}

String Lexer_raw(Lexer* self)
{
    int start = self->pos;
    int depth = 1;
    while (depth > 0)
    {
        char c = self->src[self->pos];
        if (c == 0)
        {
            Lexer_fail(self, "unclosed inline block");
            return String_from_c("");
        }
        if (c == '"' || c == '\'')
        {
            Lexer_skip_quoted(self);
            continue;
        }
        if (c == '{')
        {
            depth++;
        }
        if (c == '}')
        {
            depth--;
        }
        if (c == '\n')
        {
            self->line++;
        }
        self->pos++;
    }
    return (String){ .data = self->src + start, .len = self->pos - 1 - start, };
}

static void Lexer_skip_quoted(Lexer* self)
{
    char quote = self->src[self->pos];
    self->pos++;
    while (self->src[self->pos] != quote && self->src[self->pos] != 0)
    {
        if (self->src[self->pos] == '\\')
        {
            self->pos++;
        }
        self->pos++;
    }
    if (self->src[self->pos] == quote)
    {
        self->pos++;
    }
}

String Lexer_rest(Lexer* self, Token after)
{
    char *start = after.text.data + after.text.len;
    char *end = start;

    self->line = after.line;

    while (*end && *end != '\n')
    {
        if (end[0] == '\\' && end[1] == '\n')
        {
            self->line++;
            end++;
        }

        end++;
    }

    self->pos = end - self->src;

    return (String){ .data = start, .len = end - start };
}

Token Lexer_next(Lexer* self)
{
    Lexer_skip(self);
    char* s = self->src + self->pos;
    int len = 1;
    TokenKind kind = TokenKind_Symbol;
    if (s[0] == 0)
    {
        kind = TokenKind_End;
        len = 0;
    }
    else if (is_alpha(s[0]))
    {
        kind = TokenKind_Ident;
        while (is_alpha(s[len]) || is_digit(s[len]))
        {
            len++;
        }
    }
    else if (is_digit(s[0]) || (s[0] == '.' && is_digit(s[1])))
    {
        len = number_len(s);
        kind = Lexer_is_float((String){ .data = s, .len = len, }) ? TokenKind_FloatLit : TokenKind_IntLit;
    }
    else if (s[0] == '"' || s[0] == '\'')
    {
        kind = TokenKind_StringLit;
        if (s[0] == '\'')
        {
            kind = TokenKind_CharLit;
        }
        while (s[len] != s[0])
        {
            if (s[len] == 0)
            {
                Lexer_fail(self, "unclosed literal");
                return Lexer_next(self);
            }
            if (s[len] == '\\')
            {
                len++;
            }
            len++;
        }
        len++;
    }
    else
    {
        len = symbol_len(s);
    }
    self->pos += len;
    return (Token){ .kind = kind, .text = (String){ .data = s, .len = len, }, .line = self->line, };
}

void Parser_fail(Parser* self, char* expected)
{
    if (self->diags.len == 0)
    {
        Diag diag = (Diag){ .line = self->token.line, .span = self->token.text, .msg = "expected", .name = String_from_c(expected), .join = ", got", .other = self->token.text, };
        if (expected[0] == 'a' && (expected[1] == ' ' || (expected[1] == 'n' && expected[2] == ' ')))
        {
            Buf msg = (Buf){ 0 };
            Buf_add(&msg, "expected ");
            Buf_add(&msg, expected);
            diag.msg = msg.data;
            diag.name = (String){ 0 };
        }
        Dynarr_push_Diag(&self->diags, diag);
    }
    Lexer_stop(&self->lexer);
    self->token = Lexer_next(&self->lexer);
}

int Parser_until(Parser* self, char* text)
{
    if (self->token.kind == TokenKind_End)
    {
        Parser_fail(self, text);
        return 0;
    }
    return !Parser_eat(self, text);
}

Token Parser_advance(Parser* self)
{
    Token token = self->token;
    self->last = token;
    self->token = Lexer_next(&self->lexer);
    return token;
}

String Parser_span(Parser* self, char* start)
{
    char *end = self->last.text.data + self->last.text.len;

    return (String){ .data = start, .len = end > start ? end - start : 0 };
}

int Parser_is(Parser* self, char* text)
{
    if (self->token.kind != TokenKind_Ident && self->token.kind != TokenKind_Symbol)
    {
        return 0;
    }
    return String_is(self->token.text, text);
}

int Parser_eat(Parser* self, char* text)
{
    if (!Parser_is(self, text))
    {
        return 0;
    }
    Parser_advance(self);
    return 1;
}

void Parser_expect(Parser* self, char* text)
{
    if (!Parser_eat(self, text))
    {
        Parser_fail(self, text);
    }
}

String Parser_ident(Parser* self)
{
    if (self->token.kind != TokenKind_Ident)
    {
        Parser_fail(self, "a name");
    }
    return Parser_advance(self).text;
}

static int Parser_is_number_word(String word)
{
    return String_is(word, "unsigned") || String_is(word, "signed") || String_is(word, "short") || String_is(word, "long") || String_is(word, "int") || String_is(word, "char") || String_is(word, "float") || String_is(word, "double");
}

static Type Parser_func_type(Parser* self)
{
    Type type = (Type){ .name = String_from_c("func"), };
    Dynarr_Type params = (Dynarr_Type){ 0 };
    Type ret = (Type){ .name = String_from_c("void"), };
    Parser_expect(self, "(");
    while (Parser_until(self, ")"))
    {
        Dynarr_push_Type(&params, Parser_type(self));
        Parser_eat(self, ",");
    }
    if (Parser_eat(self, "->"))
    {
        ret = Parser_type(self);
    }
    Dynarr_push_Type(&type.args, ret);
    for (int i = 0; i < params.len; i++)
    {
        Dynarr_push_Type(&type.args, params.data[i]);
    }
    return type;
}

Type Parser_type(Parser* self)
{
    if (Parser_eat(self, "const"))
    {
        Type type = Parser_type(self);
        type.is_const = 1;
        return type;
    }
    if (Parser_eat(self, "func"))
    {
        return Parser_func_type(self);
    }
    char* start = self->token.text.data;
    Type type = (Type){ .name = Parser_ident(self), };
    while (Parser_is_path_next(*self))
    {
        Parser_advance(self);
        type.name = Ns_name(type.name, Parser_ident(self));
    }
    if (String_is(type.name, "struct") || String_is(type.name, "union") || String_is(type.name, "enum"))
    {
        Parser_ident(self);
        type.name = Parser_span(self, start);
    }
    int numeric = Parser_is_number_word(type.name);
    while (numeric && self->token.kind == TokenKind_Ident && Parser_is_number_word(self->token.text))
    {
        Parser_advance(self);
        type.name = Parser_span(self, start);
    }
    if (Parser_eat(self, "<"))
    {
        while (Parser_until(self, ">"))
        {
            Dynarr_push_Type(&type.args, Parser_type(self));
            Parser_eat(self, ",");
        }
    }
    while (Parser_eat(self, "*"))
    {
        type.is_ptr++;
    }
    return type;
}

static int Parser_is_path_next(Parser self)
{
    if (!Parser_eat(&self, "::"))
    {
        return 0;
    }
    return self.token.kind == TokenKind_Ident;
}

String Ns_name(String ns, String name)
{
    if (name.data == ns.data + ns.len + 2 && ns.data[ns.len] == ':' && ns.data[ns.len + 1] == ':')
    {
        return (String){ .data = ns.data, .len = ns.len + 2 + name.len, };
    }
    Buf out = (Buf){ 0 };
    Buf_add_str(&out, ns);
    Buf_add(&out, "::");
    Buf_add_str(&out, name);
    return Buf_text(out);
}

void Parser_names(Parser* self, Dynarr_String* list)
{
    if (!Parser_eat(self, "<"))
    {
        return;
    }
    while (Parser_until(self, ">"))
    {
        Dynarr_push_String(list, Parser_ident(self));
        Parser_eat(self, ",");
    }
}

static Expr Parser_ternary(Parser* self)
{
    Expr cond = Parser_binary(self, 1);
    if (!Parser_is(self, "?"))
    {
        return cond;
    }
    int line = Parser_advance(self).line;
    Expr expr = (Expr){ .kind = ExprKind_Cond, .line = line, .lhs = Mem_box_Expr(cond), .rhs = Mem_box_Expr(Parser_expr(self)), };
    Parser_expect(self, ":");
    expr.other = Mem_box_Expr(Parser_ternary(self));
    expr.span = Parser_span(self, cond.span.data);
    return expr;
}

static int Parser_is_assign(Parser* self)
{
    return Parser_is(self, "=") || Parser_is(self, "+=") || Parser_is(self, "-=") || Parser_is(self, "*=") || Parser_is(self, "/=") || Parser_is(self, "%=") || Parser_is(self, "&=") || Parser_is(self, "|=") || Parser_is(self, "^=") || Parser_is(self, "<<=") || Parser_is(self, ">>=");
}

Expr Parser_expr(Parser* self)
{
    Expr lhs = Parser_apply(self);
    if (!Parser_is_assign(self))
    {
        return lhs;
    }
    Token op = Parser_advance(self);
    Expr expr = (Expr){ .kind = ExprKind_Assign, .line = op.line, .text = op.text, .lhs = Mem_box_Expr(lhs), .rhs = Mem_box_Expr(Parser_expr(self)), };
    expr.span = Parser_span(self, lhs.span.data);
    return expr;
}

static int precedence(String op)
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

static String Parser_op(Parser* self)
{
    String text = self->token.text;
    if (String_is(text, ">") && text.data[1] == '>')
    {
        text.len = 2;
    }
    return text;
}

static Expr Parser_binary(Parser* self, int min)
{
    Expr lhs = Parser_unary(self);
    while (self->token.kind == TokenKind_Symbol && precedence(Parser_op(self)) >= min)
    {
        String text = Parser_op(self);
        int bare = lhs.kind == ExprKind_Path ? Parser_is_bare_generic(*self) : 0;
        if (bare == 2 || (bare == 1 && lhs.path.len > 1))
        {
            Diag diag = (Diag){ .line = self->token.line, .span = self->token.text, .msg = "a generic call is written", .name = String_from_c("f::<T>(...)"), .join = ", got", .other = self->token.text, };
            Dynarr_push_Diag(&self->diags, diag);
            Lexer_stop(&self->lexer);
            self->token = Lexer_next(&self->lexer);
            return lhs;
        }
        Token op = Parser_advance(self);
        if (text.len > op.text.len)
        {
            op.text = text;
            Parser_advance(self);
        }
        Expr rhs = Parser_binary(self, precedence(op.text) + 1);
        lhs = (Expr){ .kind = ExprKind_Binary, .line = op.line, .text = op.text, .lhs = Mem_box_Expr(lhs), .rhs = Mem_box_Expr(rhs), };
        lhs.span = Parser_span(self, lhs.lhs->span.data);
    }
    return lhs;
}

static int Parser_is_bare_generic(Parser self)
{
    int sure = 1;
    if (!Parser_eat(&self, "<"))
    {
        return 0;
    }
    for (;;)
    {
        int kind = Parser_type_ahead(&self);
        if (kind == 0)
        {
            return 0;
        }
        if (kind == 2)
        {
            sure = 2;
        }
        if (!Parser_eat(&self, ","))
        {
            break;
        }
    }
    return (Parser_eat(&self, ">") && Parser_is(&self, "(")) ? sure : 0;
}

static int Parser_type_parens(Parser self)
{
    if (!Parser_eat(&self, "("))
    {
        return 0;
    }
    int sure = Parser_type_ahead(&self);
    return Parser_is(&self, ")") ? sure : 0;
}

static int Parser_type_ahead(Parser* self)
{
    int sure = 0;
    if (self->token.kind != TokenKind_Ident)
    {
        return 0;
    }
    if (Parser_eat(self, "const"))
    {
        if (self->token.kind != TokenKind_Ident)
        {
            return 0;
        }
        sure = 1;
    }
    if (Parser_eat(self, "func"))
    {
        return Parser_is(self, "(") ? 2 : 0;
    }
    Token first = Parser_advance(self);
    while (Parser_is_path_next(*self))
    {
        Parser_advance(self);
        Parser_advance(self);
    }
    if (String_is(first.text, "struct") || String_is(first.text, "union") || String_is(first.text, "enum"))
    {
        sure = self->token.kind == TokenKind_Ident;
        Parser_advance(self);
    }
    if (Parser_is_number_word(first.text))
    {
        sure = 1;
        while (self->token.kind == TokenKind_Ident && Parser_is_number_word(self->token.text))
        {
            Parser_advance(self);
        }
    }
    if (Parser_is(self, "<"))
    {
        int depth = 0;
        sure = 1;
        for (;;)
        {
            depth += Parser_is(self, "<") - Parser_is(self, ">");
            if (self->token.kind == TokenKind_End || Parser_is(self, ")"))
            {
                return 0;
            }
            Parser_advance(self);
            if (depth == 0)
            {
                break;
            }
        }
    }
    while (Parser_eat(self, "*"))
    {
        sure = 1;
    }
    return sure ? 2 : 1;
}

static int Parser_is_type_arg(Parser self)
{
    return Parser_type_ahead(&self) == 2 && (Parser_is(&self, ",") || Parser_is(&self, ")"));
}

static Token Parser_after_parens(Parser self)
{
    int depth = 0;
    for (;;)
    {
        depth += Parser_is(&self, "(") - Parser_is(&self, ")");
        Parser_advance(&self);
        if (depth == 0 || self.token.kind == TokenKind_End)
        {
            break;
        }
    }
    return self.token;
}

static int Parser_is_cast(Parser self)
{
    int kind = Parser_type_parens(self);
    if (kind != 1)
    {
        return kind == 2;
    }
    Token next = Parser_after_parens(self);
    return next.kind == TokenKind_Ident || next.kind == TokenKind_IntLit || next.kind == TokenKind_FloatLit || next.kind == TokenKind_CharLit || next.kind == TokenKind_StringLit || String_is(next.text, "(");
}

static int Parser_is_array_cast(Parser self)
{
    Token next = Parser_after_parens(self);
    return Parser_eat(&self, "(") && Parser_type_ahead(&self) > 0 && Parser_is(&self, "[") && String_is(next.text, "{");
}

static Expr Parser_cast(Parser* self)
{
    char* start = self->token.text.data;
    Expr expr = (Expr){ .kind = ExprKind_Cast, .line = self->token.line, };
    Parser_expect(self, "(");
    Dynarr_push_Type(&expr.types, Parser_type(self));
    Parser_sizes(self, &expr.args, &expr.types.data[0]);
    Parser_expect(self, ")");
    expr.lhs = Mem_box_Expr(expr.args.len > 0 ? Parser_array_lit(self) : Parser_unary(self));
    expr.span = Parser_span(self, start);
    return expr;
}

static Expr Parser_unary(Parser* self)
{
    if (Parser_is(self, "(") && (Parser_is_cast(*self) || Parser_is_array_cast(*self)))
    {
        return Parser_cast(self);
    }
    if (!Parser_is(self, "-") && !Parser_is(self, "!") && !Parser_is(self, "*") && !Parser_is(self, "&") && !Parser_is(self, "~") && !Parser_is(self, "++") && !Parser_is(self, "--"))
    {
        return Parser_postfix(self);
    }
    Token op = Parser_advance(self);
    Expr expr = (Expr){ .kind = ExprKind_Unary, .line = op.line, .text = op.text, .lhs = Mem_box_Expr(Parser_unary(self)), };
    expr.span = Parser_span(self, op.text.data);
    return expr;
}

static int Parser_is_try(Parser self)
{
    if (!Parser_eat(&self, "?"))
    {
        return 0;
    }
    if (self.token.kind == TokenKind_End)
    {
        return 1;
    }
    return self.token.kind == TokenKind_Symbol && !String_is_any(self.token.text, "( - + * & ! ~ ++ -- {");
}

static Expr Parser_type_arg(Parser* self)
{
    char* start = self->token.text.data;
    Expr expr = (Expr){ .kind = ExprKind_Type, .line = self->token.line, };
    Dynarr_push_Type(&expr.types, Parser_type(self));
    expr.span = Parser_span(self, start);
    return expr;
}

static Expr Parser_postfix(Parser* self)
{
    char* start = self->token.text.data;
    Expr expr = Parser_primary(self);
    expr.span = Parser_span(self, start);
    for (;;)
    {
        Expr next = (Expr){ .line = self->token.line, .lhs = Mem_box_Expr(expr), };
        if (Parser_eat(self, "("))
        {
            next.kind = ExprKind_Call;
            while (Parser_until(self, ")"))
            {
                Dynarr_push_Expr(&next.args, Parser_is_type_arg(*self) ? Parser_type_arg(self) : Parser_expr(self));
                Parser_eat(self, ",");
            }
        }
        else if (Parser_eat(self, "["))
        {
            next.kind = ExprKind_Index;
            next.rhs = Mem_box_Expr(Parser_expr(self));
            Parser_expect(self, "]");
        }
        else if (Parser_eat(self, "."))
        {
            next.kind = ExprKind_Member;
            next.text = Parser_ident(self);
        }
        else if (Parser_is(self, "++") || Parser_is(self, "--"))
        {
            next.kind = ExprKind_Postfix;
            next.text = Parser_advance(self).text;
        }
        else if (Parser_is_try(*self))
        {
            next.kind = ExprKind_Try;
            Parser_advance(self);
        }
        else
        {
            return expr;
        }
        next.span = Parser_span(self, start);
        expr = next;
    }
}

static Expr Parser_apply(Parser* self)
{
    Expr f = Parser_ternary(self);
    if (!Parser_is(self, "$"))
    {
        return f;
    }
    Expr call = (Expr){ .kind = ExprKind_Call, .line = Parser_advance(self).line, .lhs = Mem_box_Expr(f), };
    Dynarr_push_Expr(&call.args, Parser_apply(self));
    call.span = Parser_span(self, f.span.data);
    return call;
}

static Expr Parser_primary(Parser* self)
{
    Token token = self->token;
    Expr expr = (Expr){ .line = token.line, .text = token.text, };
    if (Parser_eat(self, "("))
    {
        expr = Parser_expr(self);
        Parser_expect(self, ")");
        return expr;
    }
    if (Parser_eat(self, "inline"))
    {
        return Parser_inline_c(self);
    }
    if (Parser_eat(self, "do"))
    {
        return Parser_do_block(self, token);
    }
    if (Parser_is_lambda(*self))
    {
        return Parser_lambda(self, token);
    }
    if (Parser_eat(self, "sizeof"))
    {
        expr.kind = ExprKind_Sizeof;
        if (Parser_type_parens(*self) == 2)
        {
            Parser_expect(self, "(");
            Dynarr_push_Type(&expr.types, Parser_type(self));
            Parser_expect(self, ")");
        }
        else
        {
            Parser_expect(self, "(");
            expr.lhs = Mem_box_Expr(Parser_expr(self));
            Parser_expect(self, ")");
        }
        expr.span = Parser_span(self, token.text.data);
        return expr;
    }
    if (token.kind == TokenKind_Ident && Parser_is_struct_lit(*self))
    {
        return Parser_struct_lit(self);
    }
    if (Parser_is(self, "true") || Parser_is(self, "false"))
    {
        expr.kind = ExprKind_BoolLit;
    }
    else if (token.kind == TokenKind_Ident)
    {
        return Parser_path(self);
    }
    else if (token.kind == TokenKind_IntLit)
    {
        expr.kind = ExprKind_IntLit;
    }
    else if (token.kind == TokenKind_FloatLit)
    {
        expr.kind = ExprKind_FloatLit;
    }
    else if (token.kind == TokenKind_CharLit)
    {
        expr.kind = ExprKind_CharLit;
    }
    else if (token.kind == TokenKind_StringLit)
    {
        expr.kind = ExprKind_StringLit;
    }
    else
    {
        Parser_fail(self, "an expression");
    }
    Parser_advance(self);
    return expr;
}

static Expr Parser_path(Parser* self)
{
    Expr expr = (Expr){ .kind = ExprKind_Path, .line = self->token.line, };
    Dynarr_push_String(&expr.path, Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        if (!Parser_eat(self, "<"))
        {
            Dynarr_push_String(&expr.path, Parser_ident(self));
            continue;
        }
        while (Parser_until(self, ">"))
        {
            Dynarr_push_Type(&expr.types, Parser_type(self));
            Parser_eat(self, ",");
        }
    }
    return expr;
}

Expr Parser_inline_c(Parser* self)
{
    int line = self->token.line;
    if (!Parser_is(self, "{"))
    {
        Parser_fail(self, "`{`");
    }
    String code = Lexer_raw(&self->lexer);
    Parser_advance(self);
    return (Expr){ .kind = ExprKind_Inline, .line = line, .text = code, };
}

static int Parser_is_struct_lit(Parser self)
{
    int depth = 0;
    if (self.token.kind != TokenKind_Ident)
    {
        return 0;
    }
    Parser_advance(&self);
    while (Parser_is_path_next(self))
    {
        Parser_advance(&self);
        Parser_advance(&self);
    }
    while (Parser_is(&self, "<") || Parser_is(&self, ">") || (depth > 0 && (self.token.kind == TokenKind_Ident || Parser_is(&self, ",") || Parser_is(&self, "*") || Parser_is(&self, "::"))))
    {
        if (Parser_is(&self, "<"))
        {
            depth++;
        }
        if (Parser_is(&self, ">"))
        {
            depth--;
        }
        Parser_advance(&self);
    }
    if (depth != 0 || !Parser_eat(&self, "{"))
    {
        return 0;
    }
    return Parser_is(&self, ".") || Parser_is(&self, "}");
}

static Expr Parser_struct_lit(Parser* self)
{
    Expr expr = (Expr){ .kind = ExprKind_StructLit, .line = self->token.line, };
    Dynarr_push_Type(&expr.types, Parser_type(self));
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Parser_expect(self, ".");
        FieldInit field = (FieldInit){ .name = Parser_ident(self), };
        Parser_expect(self, "=");
        field.value = Mem_box_Expr(Parser_expr(self));
        Dynarr_push_FieldInit(&expr.fields, field);
        Parser_eat(self, ",");
    }
    return expr;
}

Stat Parser_stat(Parser* self)
{
    Stat stat = (Stat){ .kind = StatKind_Expr, .line = self->token.line, };
    if (Parser_eat(self, "if"))
    {
        return Parser_if_stat(self, stat);
    }
    if (Parser_eat(self, "for"))
    {
        return Parser_for_stat(self, stat);
    }
    if (Parser_eat(self, "switch"))
    {
        stat.kind = StatKind_Switch;
        Parser_cond(self, &stat);
        return stat;
    }
    if (Parser_eat(self, "case"))
    {
        stat.kind = StatKind_Case;
        stat.expr = Mem_box_Expr(Parser_expr(self));
        Parser_expect(self, ":");
        return stat;
    }
    if (Parser_eat(self, "default"))
    {
        stat.kind = StatKind_Default;
        Parser_expect(self, ":");
        return stat;
    }
    if (Parser_eat(self, "defer"))
    {
        stat.kind = StatKind_Defer;
        stat.other = Mem_box_Stat(Parser_stat(self));
        return stat;
    }
    if (Parser_eat(self, "while"))
    {
        stat.kind = StatKind_While;
        Parser_cond(self, &stat);
        return stat;
    }
    if (Parser_is(self, "#"))
    {
        return Parser_directive_stat(self, stat);
    }
    if (Parser_is(self, "{"))
    {
        stat.expr = Mem_box_Expr(Parser_block(self));
        return stat;
    }
    if (Parser_eat(self, "return"))
    {
        stat.kind = StatKind_Return;
        if (!Parser_is(self, ";") && !Parser_is(self, "}"))
        {
            stat.expr = Mem_box_Expr(Parser_expr(self));
        }
    }
    else if (Parser_eat(self, "break"))
    {
        stat.kind = StatKind_Break;
    }
    else if (Parser_eat(self, "continue"))
    {
        stat.kind = StatKind_Continue;
    }
    else if (Parser_eat(self, "yield") || Parser_eat(self, "->"))
    {
        stat.kind = StatKind_Yield;
        stat.expr = Mem_box_Expr(Parser_expr(self));
    }
    else if (Parser_is_var(*self))
    {
        stat = Parser_var(self, stat);
        if (Parser_is_bind(*self))
        {
            Parser_bind(self, &stat);
        }
    }
    else
    {
        stat.expr = Mem_box_Expr(Parser_expr(self));
        if (stat.expr->kind == ExprKind_Inline)
        {
            return stat;
        }
    }
    Parser_end(self);
    return stat;
}

static void Parser_end(Parser* self)
{
    if (Parser_eat(self, ";"))
    {
        return;
    }
    if (self->diags.len == 0)
    {
        Diag diag = (Diag){ .line = self->last.line, .span = self->last.text, .msg = "expected", .name = String_from_c(";"), .join = "after", .other = self->last.text, };
        Dynarr_push_Diag(&self->diags, diag);
    }
    Parser_fail(self, ";");
}

static Stat Parser_directive_stat(Parser* self, Stat stat)
{
    Token hash = Parser_advance(self);
    if (Parser_eat(self, "inline"))
    {
        stat.expr = Mem_box_Expr(Parser_inline_c(self));
        return stat;
    }
    stat.kind = StatKind_Directive;
    if (Parser_is(self, "define") || Parser_is(self, "undef"))
    {
        Decl macro = (Decl){ .kind = DeclKind_Macro, .line = stat.line, };
        int is_define = Parser_is(self, "define");
        Parser_advance(self);
        macro.name = Parser_ident(self);
        if (is_define)
        {
            stat.decl = Mem_box_Decl(macro);
        }
    }
    String rest = Lexer_rest(&self->lexer, self->last);
    if (stat.decl != 0)
    {
        stat.decl->code = rest;
        stat.decl->has_params = rest.len > 0 && rest.data[0] == '(';
    }
    stat.text = (String){ .data = hash.text.data, .len = (int)(rest.data + rest.len - hash.text.data), };
    self->token = Lexer_next(&self->lexer);
    return stat;
}

Expr Parser_block(Parser* self)
{
    Expr expr = (Expr){ .kind = ExprKind_Block, .line = self->token.line, };
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Dynarr_push_Stat(&expr.stats, Parser_stat(self));
    }
    return expr;
}

static void Parser_cond(Parser* self, Stat* stat)
{
    Parser_expect(self, "(");
    stat->expr = Mem_box_Expr(Parser_expr(self));
    Parser_expect(self, ")");
    stat->body = Mem_box_Expr(Parser_block(self));
}

static Stat Parser_if_stat(Parser* self, Stat stat)
{
    stat.kind = StatKind_If;
    if (Parser_is_var_cond(*self))
    {
        Parser_expect(self, "(");
        stat.init = Mem_box_Stat(Parser_var(self, (Stat){ .kind = StatKind_Expr, .line = self->token.line, }));
        if (Parser_is_bind(*self))
        {
            Parser_bind(self, stat.init);
            stat.text = stat.init->text;
        }
        Parser_expect(self, ")");
        stat.body = Mem_box_Expr(Parser_block(self));
    }
    else
    {
        Parser_cond(self, &stat);
    }
    if (!Parser_eat(self, "else"))
    {
        return stat;
    }
    if (Parser_is(self, "if"))
    {
        stat.other = Mem_box_Stat(Parser_stat(self));
    }
    else
    {
        Stat other = (Stat){ .kind = StatKind_Expr, .line = self->token.line, };
        other.expr = Mem_box_Expr(Parser_block(self));
        stat.other = Mem_box_Stat(other);
    }
    return stat;
}

static int Parser_is_var_cond(Parser self)
{
    return Parser_eat(&self, "(") && Parser_is_var_init(self);
}

static Stat Parser_for_stat(Parser* self, Stat stat)
{
    stat.kind = StatKind_For;
    Parser_expect(self, "(");
    if (!Parser_is(self, ";"))
    {
        Stat init = (Stat){ .kind = StatKind_Expr, .line = self->token.line, };
        if (Parser_is_var(*self))
        {
            init = Parser_var(self, init);
        }
        else
        {
            init.expr = Mem_box_Expr(Parser_expr(self));
        }
        stat.init = Mem_box_Stat(init);
    }
    Parser_expect(self, ";");
    if (!Parser_is(self, ";"))
    {
        stat.expr = Mem_box_Expr(Parser_expr(self));
    }
    Parser_expect(self, ";");
    if (!Parser_is(self, ")"))
    {
        stat.step = Mem_box_Expr(Parser_expr(self));
    }
    Parser_expect(self, ")");
    stat.body = Mem_box_Expr(Parser_block(self));
    return stat;
}

static Expr Parser_do_block(Parser* self, Token token)
{
    Expr expr = Parser_block(self);
    expr.kind = ExprKind_Do;
    expr.line = token.line;
    expr.span = token.text;
    return expr;
}

static Expr Parser_do_body(Parser* self)
{
    Token token = self->token;
    Expr body = (Expr){ .kind = ExprKind_Block, .line = token.line, };
    Stat ret = (Stat){ .kind = StatKind_Return, .line = token.line, };
    Parser_expect(self, "do");
    Expr block = Parser_do_block(self, token);
    block.text = String_from_c("body");
    ret.expr = Mem_box_Expr(block);
    Dynarr_push_Stat(&body.stats, ret);
    return body;
}

static void Parser_bind(Parser* self, Stat* stat)
{
    Expr unwrap = (Expr){ .kind = ExprKind_Try, .line = self->token.line, };
    Parser_eat_bind(self);
    char* start = self->token.text.data;
    unwrap.lhs = Mem_box_Expr(Parser_expr(self));
    unwrap.span = Parser_span(self, start);
    stat->text = String_from_c("<-");
    stat->decl->body = Mem_box_Expr(unwrap);
}

static int Parser_is_var(Parser self)
{
    Parser_eat(&self, "static");
    if (self.token.kind != TokenKind_Ident)
    {
        return 0;
    }
    if (Parser_eat(&self, "func"))
    {
        return Parser_is(&self, "(");
    }
    return Parser_var_name(&self);
}

static int Parser_is_var_init(Parser self)
{
    if (self.token.kind != TokenKind_Ident || Parser_is(&self, "func") || !Parser_var_name(&self))
    {
        return 0;
    }
    Parser_advance(&self);
    return Parser_is(&self, "=") || Parser_is_bind(self);
}

static int Parser_is_bind(Parser self)
{
    if (Parser_is(&self, "?="))
    {
        return 1;
    }
    if (!Parser_is(&self, "<"))
    {
        return 0;
    }
    char* at = self.token.text.data;
    Parser_advance(&self);
    return Parser_is(&self, "-") && self.token.text.data == at + 1;
}

static void Parser_eat_bind(Parser* self)
{
    if (!Parser_eat(self, "?="))
    {
        Parser_advance(self);
        Parser_advance(self);
    }
}

static int Parser_var_name(Parser* self)
{
    int depth = 0;
    Parser_advance(self);
    while (Parser_is_path_next(*self))
    {
        Parser_advance(self);
        Parser_advance(self);
    }
    while (Parser_is(self, "<") || Parser_is(self, ">") || Parser_is(self, ",") || Parser_is(self, "*") || (depth > 0 && (self->token.kind == TokenKind_Ident || Parser_is(self, "::"))))
    {
        if (Parser_is(self, "<"))
        {
            depth++;
        }
        if (Parser_is(self, ">"))
        {
            depth--;
        }
        Parser_advance(self);
    }
    return depth == 0 && self->token.kind == TokenKind_Ident;
}

static Stat Parser_var(Parser* self, Stat stat)
{
    int is_static = Parser_eat(self, "static");
    Type type = Parser_type(self);
    Decl var = (Decl){ .kind = DeclKind_Var, .line = stat.line, .type = Mem_box_Type(type), .is_static = is_static, };
    var.name = Parser_ident(self);
    Parser_sizes(self, &var.sizes, var.type);
    if (Parser_eat(self, "="))
    {
        if (var.sizes.len > 0 && Parser_is(self, "{"))
        {
            var.body = Mem_box_Expr(Parser_array_lit(self));
        }
        else
        {
            var.body = Mem_box_Expr(Parser_expr(self));
        }
    }
    stat.kind = StatKind_Decl;
    stat.decl = Mem_box_Decl(var);
    return stat;
}

void Parser_sizes(Parser* self, Dynarr_Expr* sizes, Type* type)
{
    while (Parser_eat(self, "["))
    {
        Expr size = (Expr){ .kind = ExprKind_IntLit, .line = self->token.line, };
        if (!Parser_is(self, "]"))
        {
            size = Parser_expr(self);
        }
        Parser_expect(self, "]");
        Dynarr_push_Expr(sizes, size);
        type->is_ptr++;
    }
}

static Expr Parser_array_lit(Parser* self)
{
    char* start = self->token.text.data;
    Expr lit = (Expr){ .kind = ExprKind_ArrayLit, .line = self->token.line, };
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        if (Parser_is(self, "{"))
        {
            Dynarr_push_Expr(&lit.args, Parser_array_lit(self));
        }
        else
        {
            Dynarr_push_Expr(&lit.args, Parser_expr(self));
        }
        Parser_eat(self, ",");
    }
    lit.span = Parser_span(self, start);
    return lit;
}

Decl Parser_decl(Parser* self)
{
    Decl decl = (Decl){ .line = self->token.line, };
    if (Parser_eat(self, "#"))
    {
        return Parser_directive(self, decl);
    }
    while (Parser_is(self, "["))
    {
        Dynarr_push_Attr(&decl.attrs, Parser_attr(self));
    }
    decl.is_static = Parser_eat(self, "static");
    if (Parser_eat(self, "struct"))
    {
        return Parser_struct_decl(self, decl);
    }
    if (Parser_eat(self, "union"))
    {
        decl.is_union = 1;
        return Parser_struct_decl(self, decl);
    }
    if (Parser_eat(self, "enum"))
    {
        return Parser_enum_decl(self, decl);
    }
    if (Parser_eat(self, "trait"))
    {
        return Parser_trait_decl(self, decl);
    }
    if (Parser_eat(self, "impl"))
    {
        return Parser_impl_func(self, decl);
    }
    if (Parser_is(self, "func") && !Parser_is_var(*self))
    {
        Parser_advance(self);
        return Parser_func(self, decl);
    }
    if (Parser_eat(self, "typedef"))
    {
        return Parser_typedef_decl(self, decl);
    }
    if (Parser_is_var(*self))
    {
        Stat stat = Parser_var(self, (Stat){ .line = decl.line, });
        Decl var = stat.decl[0];
        var.is_static = decl.is_static;
        Parser_expect(self, ";");
        return var;
    }
    Parser_fail(self, "a declaration");
    return decl;
}

static Field Parser_field(Parser* self)
{
    Field field = (Field){ .line = self->token.line, .type = Parser_type(self), };
    field.name = Parser_ident(self);
    Parser_sizes(self, &field.sizes, &field.type);
    return field;
}

static Decl Parser_struct_decl(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Struct;
    decl.name = Parser_ident(self);
    Parser_generics(self, &decl);
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        if (Parser_is_inner(*self))
        {
            Dynarr_push_Field(&decl.fields, Parser_inner(self, &decl));
        }
        else
        {
            Dynarr_push_Field(&decl.fields, Parser_field(self));
        }
        Parser_expect(self, ";");
    }
    return decl;
}

static int Parser_is_inner(Parser self)
{
    if (!Parser_is(&self, "union") && !Parser_is(&self, "struct"))
    {
        return 0;
    }
    Parser_advance(&self);
    return Parser_is(&self, "{");
}

static Field Parser_inner(Parser* self, Decl* owner)
{
    Decl inner = (Decl){ .kind = DeclKind_Struct, .line = self->token.line, .is_union = Parser_is(self, "union"), .generics = owner->generics, };
    Buf name = (Buf){ 0 };
    Parser_advance(self);
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Dynarr_push_Field(&inner.fields, Parser_field(self));
        Parser_expect(self, ";");
    }
    Field field = (Field){ .line = self->token.line, };
    if (Parser_is(self, ";"))
    {
        Buf anon = (Buf){ 0 };
        Buf_add(&anon, "anon_");
        Buf_add_int(&anon, owner->fields.len);
        field.name = Buf_text(anon);
        field.is_anon = 1;
    }
    else
    {
        field.name = Parser_ident(self);
    }
    Buf_add_str(&name, owner->name);
    Buf_add(&name, "_");
    Buf_add_str(&name, field.name);
    inner.name = Buf_text(name);
    field.type = (Type){ .name = inner.name, };
    for (int i = 0; i < owner->generics.len; i++)
    {
        Type arg = (Type){ .name = owner->generics.data[i], };
        Dynarr_push_Type(&field.type.args, arg);
    }
    Dynarr_push_Decl(&self->inner, inner);
    return field;
}

static Decl Parser_typedef_decl(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Alias;
    decl.type = Mem_box_Type(Parser_type(self));
    decl.name = Parser_ident(self);
    Parser_names(self, &decl.generics);
    Parser_sizes(self, &decl.sizes, decl.type);
    Parser_expect(self, ";");
    return decl;
}

static Decl Parser_enum_decl(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Enum;
    decl.name = Parser_ident(self);
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Dynarr_push_String(&decl.names, Parser_ident(self));
        Parser_eat(self, ",");
    }
    return decl;
}

static Attr Parser_attr(Parser* self)
{
    Attr attr = (Attr){ 0 };
    Parser_expect(self, "[");
    Parser_expect(self, "[");
    Dynarr_push_String(&attr.path, Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        Dynarr_push_String(&attr.path, Parser_ident(self));
    }
    if (Parser_eat(self, "("))
    {
        while (Parser_until(self, ")"))
        {
            Dynarr_push_Expr(&attr.args, Parser_expr(self));
            Parser_eat(self, ",");
        }
    }
    Parser_expect(self, "]");
    Parser_expect(self, "]");
    return attr;
}

static Decl Parser_directive(Parser* self, Decl decl)
{
    if (Parser_eat(self, "header"))
    {
        decl.kind = DeclKind_Header;
        decl.name = Parser_advance(self).text;
    }
    else if (Parser_eat(self, "module"))
    {
        decl.kind = DeclKind_Module;
        if (self->token.kind == TokenKind_StringLit)
        {
            decl.name = Parser_advance(self).text;
        }
    }
    else if (Parser_eat(self, "include"))
    {
        decl = Parser_include(self, decl);
    }
    else if (Parser_eat(self, "import"))
    {
        decl = Parser_import(self, decl);
    }
    else if (Parser_eat(self, "inline"))
    {
        decl.kind = DeclKind_Inline;
        if (self->token.kind == TokenKind_StringLit)
        {
            decl.name = Parser_advance(self).text;
        }
        decl.code = Parser_inline_c(self).text;
    }
    else if (Parser_eat(self, "define"))
    {
        decl = Parser_define(self, decl);
    }
    else if (Parser_eat(self, "macro"))
    {
        decl = Parser_define(self, decl);
        decl.is_elc = 1;
    }
    else if (Parser_eat(self, "link"))
    {
        decl.kind = DeclKind_Link;
        decl.name = Parser_quoted(self);
    }
    else if (Parser_eat(self, "pkg"))
    {
        decl.kind = DeclKind_Pkg;
        decl.name = Parser_quoted(self);
    }
    else
    {
        Parser_fail(self, "a directive");
    }
    return decl;
}

static String Parser_quoted(Parser* self)
{
    if (self->token.kind != TokenKind_StringLit)
    {
        Parser_fail(self, "a \"name\"");
        return (String){ 0 };
    }
    return Parser_advance(self).text;
}

static Decl Parser_include(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Include;
    if (self->token.kind == TokenKind_StringLit)
    {
        decl.name = Parser_advance(self).text;
        return decl;
    }
    if (Parser_is(self, "<"))
    {
        char* start = self->token.text.data;
        while (Parser_until(self, ">"))
        {
            Parser_advance(self);
        }
        decl.name = Parser_span(self, start);
        return decl;
    }
    decl.kind = DeclKind_Inline;
    Parser_fail(self, "a <header>, an <elcl/x.elc> or a \"./file.elc\"");
    return decl;
}

static Decl Parser_import(Parser* self, Decl decl)
{
    String name = Parser_ident(self);
    Dynarr_String uses = (Dynarr_String){ 0 };
    if (Parser_eat(self, "::"))
    {
        Parser_expect(self, "{");
        while (Parser_until(self, "}"))
        {
            Dynarr_push_String(&uses, Parser_ident(self));
            Parser_eat(self, ",");
        }
    }
    if (self->token.kind != TokenKind_StringLit && !Parser_is(self, "<"))
    {
        decl.kind = DeclKind_Inline;
        Parser_fail(self, "a <header> or a \"./file.elc\"");
        return decl;
    }
    decl = Parser_include(self, decl);
    decl.import = name;
    decl.names = uses;
    return decl;
}

static Decl Parser_define(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Macro;
    decl.name = Parser_ident(self);
    while (Parser_is(self, "::") && self->token.text.data == decl.name.data + decl.name.len)
    {
        if (decl.path.len == 0)
        {
            Dynarr_push_String(&decl.path, decl.name);
        }
        Parser_advance(self);
        decl.name = Parser_ident(self);
        Dynarr_push_String(&decl.path, decl.name);
    }
    if (Parser_is(self, "(") && self->token.text.data == decl.name.data + decl.name.len)
    {
        decl.has_params = 1;
        Parser_advance(self);
        while (Parser_until(self, ")"))
        {
            if (Parser_eat(self, "."))
            {
                Parser_expect(self, ".");
                Parser_expect(self, ".");
                decl.is_variadic = 1;
            }
            else
            {
                Dynarr_push_String(&decl.names, Parser_ident(self));
            }
            Parser_eat(self, ",");
        }
    }
    decl.code = Lexer_rest(&self->lexer, self->last);
    self->token = Lexer_next(&self->lexer);
    return decl;
}

static void Parser_generics(Parser* self, Decl* decl)
{
    if (!Parser_eat(self, "<"))
    {
        return;
    }
    while (Parser_until(self, ">"))
    {
        String name = Parser_ident(self);
        Dynarr_push_String(&decl->generics, name);
        if (Parser_eat(self, ":"))
        {
            Parser_bound(self, decl, name);
        }
        Parser_eat(self, ",");
    }
}

static void Parser_bound(Parser* self, Decl* decl, String name)
{
    Bound bound = (Bound){ .name = name, .trait = Parser_ident(self), };
    Dynarr_push_Bound(&decl->bounds, bound);
    if (Parser_eat(self, "+"))
    {
        Parser_bound(self, decl, name);
    }
}

static Decl Parser_func(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Func;
    Dynarr_push_String(&decl.path, Parser_ident(self));
    Parser_generics(self, &decl);
    while (Parser_eat(self, "::"))
    {
        Dynarr_push_String(&decl.path, Parser_ident(self));
        Parser_generics(self, &decl);
    }
    self->owner = decl.path;
    self->lambdas = 0;
    Parser_signature(self, &decl);
    if (Parser_eat(self, ";"))
    {
        return decl;
    }
    if (Parser_eat(self, "inline"))
    {
        decl.body = Mem_box_Expr(Parser_inline_c(self));
    }
    else if (Parser_is(self, "do"))
    {
        decl.body = Mem_box_Expr(Parser_do_body(self));
    }
    else
    {
        decl.body = Mem_box_Expr(Parser_block(self));
    }
    return decl;
}

static void Parser_signature(Parser* self, Decl* decl)
{
    Parser_expect(self, "(");
    while (Parser_until(self, ")"))
    {
        if (Parser_eat(self, "."))
        {
            Parser_expect(self, ".");
            Parser_expect(self, ".");
            decl->is_variadic = 1;
        }
        else
        {
            Dynarr_push_Field(&decl->fields, Parser_field(self));
        }
        Parser_eat(self, ",");
    }
    if (Parser_eat(self, "->"))
    {
        decl->type = Mem_box_Type(Parser_type(self));
    }
}

static Expr Parser_lambda(Parser* self, Token start)
{
    Parser_expect(self, "func");
    Decl decl = (Decl){ .kind = DeclKind_Func, .line = start.line, .is_static = 1, .is_lambda = 1, };
    Parser_lambda_path(self, &decl.path);
    Parser_signature(self, &decl);
    decl.body = Mem_box_Expr(Parser_block(self));
    Dynarr_push_Decl(&self->inner, decl);
    return (Expr){ .kind = ExprKind_Path, .line = start.line, .path = decl.path, .span = Parser_span(self, start.text.data), };
}

static int Parser_is_lambda(Parser self)
{
    if (!Parser_eat(&self, "func") || !Parser_is(&self, "("))
    {
        return 0;
    }
    Token after = Parser_after_parens(self);
    return String_is(after.text, "{") || String_is(after.text, "->");
}

static void Parser_lambda_path(Parser* self, Dynarr_String* path)
{
    Buf name = (Buf){ 0 };
    for (int i = 0; i < self->owner.len; i++)
    {
        Dynarr_push_String(path, self->owner.data[i]);
    }
    self->lambdas++;
    Buf_add(&name, "lambda_");
    Buf_add_int(&name, self->lambdas);
    Dynarr_push_String(path, Buf_text(name));
}

static Decl Parser_trait_decl(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Trait;
    decl.name = Parser_ident(self);
    Parser_names(self, &decl.generics);
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Decl member = (Decl){ .line = self->token.line, };
        for (int i = 0; i < decl.generics.len; i++)
        {
            Dynarr_push_String(&member.generics, decl.generics.data[i]);
        }
        Dynarr_push_String(&member.path, decl.name);
        Parser_expect(self, "func");
        Dynarr_push_Decl(&self->inner, Parser_func(self, member));
    }
    return decl;
}

static Decl Parser_impl_func(Parser* self, Decl decl)
{
    decl.trait = Parser_ident(self);
    Parser_expect(self, "for");
    return Parser_func(self, decl);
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

static Expr* Mem_box_Expr(Expr value)
{
    Expr* at = Mem_alloc_Expr(1);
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

static void Dynarr_push_FieldInit(Dynarr_FieldInit* self, FieldInit value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(FieldInit) * self->cap, sizeof(FieldInit) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Stat* Mem_box_Stat(Stat value)
{
    Stat* at = Mem_alloc_Stat(1);
    at[0] = value;
    return at;
}

static Decl* Mem_box_Decl(Decl value)
{
    Decl* at = Mem_alloc_Decl(1);
    at[0] = value;
    return at;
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

static Type* Mem_box_Type(Type value)
{
    Type* at = Mem_alloc_Type(1);
    at[0] = value;
    return at;
}

static void Dynarr_push_Attr(Dynarr_Attr* self, Attr value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Attr) * self->cap, sizeof(Attr) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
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

static Expr* Mem_alloc_Expr(int count)
{
    return malloc(sizeof(Expr) * count);
}

static Stat* Mem_alloc_Stat(int count)
{
    return malloc(sizeof(Stat) * count);
}

static Decl* Mem_alloc_Decl(int count)
{
    return malloc(sizeof(Decl) * count);
}

static Type* Mem_alloc_Type(int count)
{
    return malloc(sizeof(Type) * count);
}

