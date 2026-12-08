#define _GNU_SOURCE
#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Server Server;
typedef struct Ptr_Doc Ptr_Doc;
typedef struct Doc Doc;
typedef struct String String;
typedef enum
{
    MaybeKind_Some,
    MaybeKind_None,
} MaybeKind;

typedef struct Buf Buf;
typedef struct Unit Unit;
typedef struct Ptr_Decl Ptr_Decl;
typedef struct Decl Decl;
typedef struct Ptr_Diag Ptr_Diag;
typedef struct Diag Diag;
typedef struct Ptr_charp Ptr_charp;
typedef struct Eval Eval;
typedef struct Ptr_Var Ptr_Var;
typedef struct Var Var;
typedef struct Ptr_Type Ptr_Type;
typedef struct Type Type;
typedef struct Parser Parser;
typedef struct Lexer Lexer;
typedef struct Token Token;
typedef enum
{
    DeclKind_Header,
    DeclKind_Module,
    DeclKind_Include,
    DeclKind_Inline,
    DeclKind_Struct,
    DeclKind_Enum,
    DeclKind_Func,
    DeclKind_Var,
} DeclKind;

typedef struct Attr Attr;
typedef struct Ptr_String Ptr_String;
typedef struct Ptr_Expr Ptr_Expr;
typedef struct Expr Expr;
typedef struct Field Field;
typedef struct Ptr_Attr Ptr_Attr;
typedef struct Ptr_Field Ptr_Field;
typedef enum
{
    ExprKind_Assign,
    ExprKind_Ident,
    ExprKind_Path,
    ExprKind_IntLit,
    ExprKind_FloatLit,
    ExprKind_CharLit,
    ExprKind_StringLit,
    ExprKind_BoolLit,
    ExprKind_Unary,
    ExprKind_Binary,
    ExprKind_Call,
    ExprKind_Index,
    ExprKind_Member,
    ExprKind_StructLit,
    ExprKind_Block,
    ExprKind_Inline,
} ExprKind;

typedef struct FieldInit FieldInit;
typedef struct Ptr_FieldInit Ptr_FieldInit;
typedef struct Ptr_Stat Ptr_Stat;
typedef struct Stat Stat;
typedef enum
{
    StatKind_Expr,
    StatKind_Decl,
    StatKind_If,
    StatKind_While,
    StatKind_Break,
    StatKind_Continue,
    StatKind_Yield,
    StatKind_Return,
} StatKind;

typedef enum
{
    TokenKind_End,
    TokenKind_Ident,
    TokenKind_IntLit,
    TokenKind_FloatLit,
    TokenKind_CharLit,
    TokenKind_StringLit,
    TokenKind_Symbol,
} TokenKind;

typedef struct Maybe_Type Maybe_Type;
typedef struct Maybe_String Maybe_String;
typedef struct Maybe_Unit Maybe_Unit;

struct Ptr_Doc
{
    Doc* data;
};

struct Server
{
    Ptr_Doc docs;
    int docs_len;
};

struct String
{
    char* data;
    int len;
};

struct Buf
{
    char* data;
    int len;
    int cap;
};

struct Ptr_Decl
{
    Decl* data;
};

struct Ptr_Diag
{
    Diag* data;
};

struct Ptr_charp
{
    char** data;
};

struct Unit
{
    Ptr_Decl decls;
    int decls_len;
    int main_len;
    Ptr_Diag diags;
    int diags_len;
    Ptr_charp seen;
    int seen_len;
    char* lib;
    int parsed;
};

struct Ptr_Var
{
    Var* data;
};

struct Ptr_Type
{
    Type* data;
};

struct Eval
{
    Ptr_Decl decls;
    int decls_len;
    Ptr_Var vars;
    int vars_len;
    Decl* current;
    Ptr_Type args;
    int args_len;
    int check_len;
    Ptr_Diag diags;
    int diags_len;
    int stop_line;
    Ptr_Var seen;
    int seen_len;
};

struct Lexer
{
    char* src;
    int pos;
    int line;
    char* error;
    int error_line;
};

struct Token
{
    TokenKind kind;
    String text;
    int line;
};

struct Parser
{
    Lexer lexer;
    Token token;
    Ptr_Diag diags;
    int diags_len;
};

struct Diag
{
    int line;
    char* msg;
    String name;
    char* join;
    String other;
};

struct Type
{
    String name;
    Ptr_Type args;
    int args_len;
    int is_ptr;
};

struct Ptr_String
{
    String* data;
};

struct Ptr_Expr
{
    Expr* data;
};

struct Attr
{
    Ptr_String path;
    int path_len;
    Ptr_Expr args;
    int args_len;
};

struct Field
{
    Type type;
    String name;
    int line;
};

struct Ptr_Attr
{
    Attr* data;
};

struct Ptr_Field
{
    Field* data;
};

struct Decl
{
    DeclKind kind;
    int line;
    char* file;
    int is_static;
    Ptr_Attr attrs;
    int attrs_len;
    String name;
    String code;
    Ptr_String path;
    int path_len;
    Ptr_String names;
    int names_len;
    Ptr_String generics;
    int generics_len;
    Ptr_Field fields;
    int fields_len;
    Ptr_Type type;
    Ptr_Expr body;
};

struct FieldInit
{
    String name;
    Ptr_Expr value;
};

struct Ptr_FieldInit
{
    FieldInit* data;
};

struct Ptr_Stat
{
    Stat* data;
};

struct Expr
{
    ExprKind kind;
    int line;
    String text;
    Ptr_Expr lhs;
    Ptr_Expr rhs;
    Ptr_String path;
    int path_len;
    Ptr_Type types;
    int types_len;
    Ptr_Expr args;
    int args_len;
    Ptr_FieldInit fields;
    int fields_len;
    Ptr_Stat stats;
    int stats_len;
};

struct Stat
{
    StatKind kind;
    int line;
    Ptr_Expr expr;
    Ptr_Decl decl;
    Ptr_Expr body;
    Ptr_Stat other;
};

struct Maybe_Type
{
    MaybeKind kind;
    Type value;
};

struct Var
{
    Maybe_Type type;
    String name;
    int line;
};

struct Maybe_String
{
    MaybeKind kind;
    String value;
};

struct Maybe_Unit
{
    MaybeKind kind;
    Unit value;
};

struct Doc
{
    String uri;
    char* path;
    char* text;
    Maybe_Unit unit;
};

int main(void);
String String_from(char* text);
int String_is(String self, char* text);
int String_eq(String self, String other);
static void Buf_grow(Buf* self, int n);
void Buf_add_char(Buf* self, char c);
void Buf_add_str(Buf* self, String text);
void Buf_add(Buf* self, char* text);
void Buf_add_int(Buf* self, int value);
String Buf_text(Buf self);
void Buf_add_json(Buf* self, String text);
static char* Unit_lib(char* path);
Unit Unit_check(char* path, char* text);
Parser Parser_new(char* src);
void Parser_file(Parser* self, Ptr_Decl* decls, int* len);
String Diag_message(Diag self);
Lexer Lexer_new(char* src);
void Lexer_stop(Lexer* self);
void Lexer_fail(Lexer* self, char* msg);
static int is_alpha(char c);
static int is_digit(char c);
static int is_two(char* s);
static void Lexer_skip(Lexer* self);
String Lexer_raw(Lexer* self);
static void Lexer_skip_quoted(Lexer* self);
Token Lexer_next(Lexer* self);
void Parser_fail(Parser* self, char* expected);
int Parser_until(Parser* self, char* text);
Token Parser_advance(Parser* self);
int Parser_is(Parser* self, char* text);
int Parser_eat(Parser* self, char* text);
void Parser_expect(Parser* self, char* text);
String Parser_ident(Parser* self);
Type Parser_type(Parser* self);
void Parser_names(Parser* self, Ptr_String* list, int* len);
Expr Parser_expr(Parser* self);
static int precedence(String op);
static Expr Parser_binary(Parser* self, int min);
static Expr Parser_unary(Parser* self);
static Expr Parser_postfix(Parser* self);
static Expr Parser_primary(Parser* self);
static Expr Parser_path(Parser* self);
Expr Parser_inline_c(Parser* self);
static int Parser_is_struct_lit(Parser self);
static Expr Parser_struct_lit(Parser* self);
Stat Parser_stat(Parser* self);
static void Parser_end(Parser* self);
Expr Parser_block(Parser* self);
static void Parser_cond(Parser* self, Stat* stat);
static Stat Parser_if_stat(Parser* self, Stat stat);
static Stat Parser_forever(Parser* self, Stat stat);
static int Parser_is_var(Parser self);
static Stat Parser_var(Parser* self, Stat stat);
Decl Parser_decl(Parser* self);
static Field Parser_field(Parser* self);
static Decl Parser_struct_decl(Parser* self, Decl decl);
static Decl Parser_enum_decl(Parser* self, Decl decl);
static Attr Parser_attr(Parser* self);
static Decl Parser_directive(Parser* self, Decl decl);
static Decl Parser_include(Parser* self, Decl decl);
static Decl Parser_func(Parser* self, Decl decl);
Eval Eval_new(Ptr_Decl decls, int decls_len, int check_len);
int Eval_run(Eval* self);
void Eval_error(Eval* self, int line, char* msg, String name);
void Eval_mismatch(Eval* self, int line, Type want, Type got);
void Eval_check(Eval* self, int line, Maybe_Type want, Maybe_Type got);
static int is_number(String name);
Type Type_named(char* name);
int Type_is_number(Type self);
int Type_same(Type self, Type other);
Maybe_Type Type_subst(Type self, Ptr_String names, int names_len, Ptr_Type args, int args_len);
Maybe_Type Type_erase(Type self, Ptr_String names, int names_len);
Maybe_Type Eval_resolve(Eval* self, Type type);
void Eval_type_ok(Eval* self, Type type, int line);
int Eval_find(Eval* self, DeclKind kind, String name);
int Eval_find_func(Eval* self, Ptr_String path, int path_len);
int Eval_is_enum_member(Eval* self, String name, String member);
static int has_name(Ptr_String names, int names_len, String name);
static int same_path(Ptr_String path, int path_len, Ptr_String other, int other_len);
void Eval_push_var(Eval* self, Maybe_Type type, String name, int line);
int Eval_find_var(Eval* self, String name);
static void Eval_var(Eval* self, Decl* decl);
void Eval_snapshot(Eval* self, int line);
Maybe_Type Eval_expr(Eval* self, Expr* expr);
static int is_compare(String op);
static Maybe_Type Eval_unary(Eval* self, Expr* expr);
static Maybe_Type Eval_binary(Eval* self, Expr* expr);
static Maybe_Type Eval_assign(Eval* self, Expr* expr);
static Maybe_Type Eval_path(Eval* self, Expr* expr);
static void Eval_args(Eval* self, Expr* expr, Decl* func);
static Maybe_Type Eval_call(Eval* self, Expr* expr);
Maybe_Type Eval_field_type(Eval* self, Type owner, String name, int line);
static Maybe_Type Eval_member(Eval* self, Expr* expr);
static Maybe_Type Eval_struct_lit(Eval* self, Expr* expr);
static Maybe_Type Eval_index(Eval* self, Expr* expr);
Maybe_Type Eval_block(Eval* self, Expr* expr);
Maybe_Type Eval_stat(Eval* self, Stat* stat);
static void Eval_ret(Eval* self, Stat* stat);
void Eval_struct_decl(Eval* self, Decl* decl);
void Eval_func(Eval* self, Decl* decl);
char* File_read(char* path);
int File_write(char* path, String text);
char* Path_dir(char* path);
char* Path_base(char* path);
char* Path_join(char* dir, String name);
char* Path_real(char* path);
int Path_same(char* path, char* other);
char* Path_from_uri(char* uri);
int Path_contains(char* text, char* part);
char* Path_lower(String name);
char* Path_entry(char* dir, int index);
void Unit_load(Unit* self, char* path, char* text, int is_main);
void Unit_open(Unit* self, char* path);
static void Unit_include(Unit* self, char* from, Decl* decl);
int Unit_is_module(Unit* self);
void Unit_parents(Unit* self, char* path);
char* Io_read(void);
void Io_send(Buf* body);
Maybe_String Json_get(char* json, char* key);
static char* Json_find(char* json, char* key, int* len);
char* Json_text(String raw);
static void Publish_diag(Buf* out, Diag diag);
void Publish_diags(String uri, Ptr_Diag diags, int diags_len);
String Text_line(char* text, int line);
String Text_head(String self, int n);
int Text_int(String raw);
int Text_is_word(char c);
String Text_drop_word(String self);
int Text_ends(String self, char* tail);
int Text_word_start(String self, int column);
int Text_word_end(String self, int column);
int Text_starts(String self, char* head);
int Text_has(String self, char c);
String Text_chain(String self);
String Text_part(String self, int index);
Doc* Server_doc(Server* self, String uri);
Eval Look_eval(Doc* doc, int line);
int Look_var(Eval* eval, String name);
Maybe_Type Look_chain(Eval* eval, String chain);
Decl* Look_struct_of(Eval* eval, String chain);
static void Complete_open(Buf* out, String label, int kind);
static void Complete_item(Buf* out, String label, int kind);
static int Complete_directive(Doc* doc, String before, Buf* out);
static void Complete_items(Doc* doc, int line, String before, Buf* out);
Buf Complete_run(Doc* doc, int line, int column);
static void Complete_members(Eval* eval, String chain, Buf* out);
static void Complete_scoped(Eval* eval, String name, Buf* out);
static void Complete_list(Buf* out, char* words, int kind);
static void Complete_words(Eval* eval, Buf* out);
void Complete_files(Doc* doc, char* prefix, Buf* out);
char* Complete_lib_name(char* file);
void Complete_libs(Doc* doc, Buf* out);
static void Complete_snippet(Buf* out, char* label, char* text);
void Complete_decls(Buf* out);
void Define_location(Buf* out, char* path, int line);
static int Define_find(Doc* doc, int line, int column, Buf* out);
Buf Define_run(Doc* doc, int line, int column);
int Define_member(Eval* eval, String chain, String name, Buf* out);
int Define_scoped(Eval* eval, String scope, String name, Buf* out);
int Define_word(Eval* eval, Doc* doc, String name, Buf* out);
static int Define_find_type(Eval* eval, String name);
static int Define_find_space(Eval* eval, String name);
static void Server_respond(String id, char* result);
void Server_handle(Server* self, char* body);
static void Server_changed(Server* self, char* body);
static Doc* Server_at(Server* self, char* body, int* line, int* column);
static void Server_complete(Server* self, char* body, String id);
static void Server_define(Server* self, char* body, String id);
void Mem_Push_Decl(Ptr_Decl* list, int* len, Decl value);
void Mem_Push_Diag(Ptr_Diag* list, int* len, Diag value);
void Mem_Push_Type(Ptr_Type* list, int* len, Type value);
void Mem_Push_String(Ptr_String* list, int* len, String value);
Ptr_Expr Mem_Box_Expr(Expr value);
void Mem_Push_Expr(Ptr_Expr* list, int* len, Expr value);
void Mem_Push_FieldInit(Ptr_FieldInit* list, int* len, FieldInit value);
void Mem_Push_Stat(Ptr_Stat* list, int* len, Stat value);
Ptr_Stat Mem_Box_Stat(Stat value);
Ptr_Type Mem_Box_Type(Type value);
Ptr_Decl Mem_Box_Decl(Decl value);
void Mem_Push_Attr(Ptr_Attr* list, int* len, Attr value);
void Mem_Push_Field(Ptr_Field* list, int* len, Field value);
Maybe_Type Maybe_none_Type(void);
Maybe_Type Maybe_some_Type(Type value);
void Mem_Push_Var(Ptr_Var* list, int* len, Var value);
void Mem_Push_charp(Ptr_charp* list, int* len, char* value);
Maybe_String Maybe_none_String(void);
Maybe_String Maybe_some_String(String value);
Maybe_Unit Maybe_none_Unit(void);
void Mem_Push_Doc(Ptr_Doc* list, int* len, Doc value);
Maybe_Unit Maybe_some_Unit(Unit value);
Ptr_Expr Mem_Alloc_Expr(int count);
Ptr_Stat Mem_Alloc_Stat(int count);
Ptr_Type Mem_Alloc_Type(int count);
Ptr_Decl Mem_Alloc_Decl(int count);

int main(void)
{
    Server server = (Server){ 0 };
    while (1)
    {
        char* body = Io_read();
        if ((body == 0))
        {
            return 0;
        }
        Server_handle((&server), body);
    }
}

String String_from(char* text)
{
    return (String){ .data = text, .len = ({
            strlen(text);
        }), };
}

int String_is(String self, char* text)
{
    return strlen(text) == (size_t)self.len && memcmp(self.data, text, self.len) == 0;
}

int String_eq(String self, String other)
{
    return self.len == other.len && memcmp(self.data, other.data, self.len) == 0;
}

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
    Buf_add_str(self, String_from(text));
}

void Buf_add_int(Buf* self, int value)
{
    char* text = ({
        static char digits[32];
        snprintf(digits, sizeof(digits), "%d", value);
        digits;
    });
    Buf_add(self, text);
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
        i = (i + 1);
    }
    Buf_add_char(self, '"');
}

static char* Unit_lib(char* path)
{
    char* env = ({
        getenv("ELCL_PATH");
    });
    Buf lib = (Buf){ 0 };
    if ((env != 0))
    {
        return env;
    }
    Buf_add((&lib), Path_dir(path));
    Buf_add((&lib), "/../elc_library");
    return lib.data;
}

Unit Unit_check(char* path, char* text)
{
    Unit unit = (Unit){ .lib = Unit_lib(path), };
    Unit_load((&unit), path, text, 1);
    if ((unit.diags_len > 0))
    {
        return unit;
    }
    unit.parsed = 1;
    if (Unit_is_module((&unit)))
    {
        Unit_parents((&unit), path);
    }
    Eval eval = Eval_new(unit.decls, unit.decls_len, unit.main_len);
    Eval_run((&eval));
    unit.diags = eval.diags;
    unit.diags_len = eval.diags_len;
    return unit;
}

Parser Parser_new(char* src)
{
    Parser parser = (Parser){ .lexer = Lexer_new(src), };
    parser.token = Lexer_next((&parser.lexer));
    return parser;
}

void Parser_file(Parser* self, Ptr_Decl* decls, int* len)
{
    while ((self->token.kind != TokenKind_End))
    {
        Mem_Push_Decl(decls, len, Parser_decl(self));
    }
    if (((self->lexer.error != 0) && (self->diags_len == 0)))
    {
        Diag diag = (Diag){ .line = self->lexer.error_line, .msg = self->lexer.error, };
        Mem_Push_Diag((&self->diags), (&self->diags_len), diag);
    }
}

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

Lexer Lexer_new(char* src)
{
    return (Lexer){ .src = src, .pos = 0, .line = 1, .error = 0, .error_line = 0, };
}

void Lexer_stop(Lexer* self)
{
    self->pos += strlen(self->src + self->pos);
}

void Lexer_fail(Lexer* self, char* msg)
{
    if ((self->error == 0))
    {
        self->error = msg;
        self->error_line = self->line;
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

static int is_two(char* s)
{
    const char *ops[] = { "::", "->", "==", "!=", "<=", ">=", "&&", "||" };
    for (int i = 0; i < 8; i++)
    {
        if (s[0] == ops[i][0] && s[1] == ops[i][1])
        {
            return 1;
        }
    }

    return 0;
}

static void Lexer_skip(Lexer* self)
{
    while (1)
    {
        char* s = (self->src + self->pos);
        if ((s[0] == '\n'))
        {
            self->line = (self->line + 1);
        }
        if (((((s[0] == ' ') || (s[0] == '\t')) || (s[0] == '\r')) || (s[0] == '\n')))
        {
            self->pos = (self->pos + 1);
        }
        else if (((s[0] == '/') && (s[1] == '/')))
        {
            while (((self->src[self->pos] != '\n') && (self->src[self->pos] != 0)))
            {
                self->pos = (self->pos + 1);
            }
        }
        else
        {
            return;
        }
    }
}

String Lexer_raw(Lexer* self)
{
    int start = self->pos;
    int depth = 1;
    while ((depth > 0))
    {
        char c = self->src[self->pos];
        if ((c == 0))
        {
            Lexer_fail(self, "unclosed inline block");
            return String_from("");
        }
        if (((c == '"') || (c == '\'')))
        {
            Lexer_skip_quoted(self);
            continue;
        }
        if ((c == '{'))
        {
            depth = (depth + 1);
        }
        if ((c == '}'))
        {
            depth = (depth - 1);
        }
        if ((c == '\n'))
        {
            self->line = (self->line + 1);
        }
        self->pos = (self->pos + 1);
    }
    return (String){ .data = (self->src + start), .len = ((self->pos - 1) - start), };
}

static void Lexer_skip_quoted(Lexer* self)
{
    char quote = self->src[self->pos];
    self->pos = (self->pos + 1);
    while (((self->src[self->pos] != quote) && (self->src[self->pos] != 0)))
    {
        if ((self->src[self->pos] == '\\'))
        {
            self->pos = (self->pos + 1);
        }
        self->pos = (self->pos + 1);
    }
    if ((self->src[self->pos] == quote))
    {
        self->pos = (self->pos + 1);
    }
}

Token Lexer_next(Lexer* self)
{
    Lexer_skip(self);
    char* s = (self->src + self->pos);
    int len = 1;
    TokenKind kind = TokenKind_Symbol;
    if ((s[0] == 0))
    {
        kind = TokenKind_End;
        len = 0;
    }
    else if (is_alpha(s[0]))
    {
        kind = TokenKind_Ident;
        while ((is_alpha(s[len]) || is_digit(s[len])))
        {
            len = (len + 1);
        }
    }
    else if (is_digit(s[0]))
    {
        kind = TokenKind_IntLit;
        while ((is_digit(s[len]) || (s[len] == '.')))
        {
            if ((s[len] == '.'))
            {
                kind = TokenKind_FloatLit;
            }
            len = (len + 1);
        }
    }
    else if (((s[0] == '"') || (s[0] == '\'')))
    {
        kind = TokenKind_StringLit;
        if ((s[0] == '\''))
        {
            kind = TokenKind_CharLit;
        }
        while ((s[len] != s[0]))
        {
            if ((s[len] == 0))
            {
                Lexer_fail(self, "unclosed literal");
                return Lexer_next(self);
            }
            if ((s[len] == '\\'))
            {
                len = (len + 1);
            }
            len = (len + 1);
        }
        len = (len + 1);
    }
    else if (is_two(s))
    {
        len = 2;
    }
    self->pos = (self->pos + len);
    return (Token){ .kind = kind, .text = (String){ .data = s, .len = len, }, .line = self->line, };
}

void Parser_fail(Parser* self, char* expected)
{
    if ((self->diags_len == 0))
    {
        Diag diag = (Diag){ .line = self->token.line, .msg = "expected", .name = String_from(expected), .join = "but found", .other = self->token.text, };
        Mem_Push_Diag((&self->diags), (&self->diags_len), diag);
    }
    Lexer_stop((&self->lexer));
    self->token = Lexer_next((&self->lexer));
}

int Parser_until(Parser* self, char* text)
{
    if ((self->token.kind == TokenKind_End))
    {
        Parser_fail(self, text);
        return 0;
    }
    return (!Parser_eat(self, text));
}

Token Parser_advance(Parser* self)
{
    Token token = self->token;
    self->token = Lexer_next((&self->lexer));
    return token;
}

int Parser_is(Parser* self, char* text)
{
    if (((self->token.kind != TokenKind_Ident) && (self->token.kind != TokenKind_Symbol)))
    {
        return 0;
    }
    return String_is(self->token.text, text);
}

int Parser_eat(Parser* self, char* text)
{
    if ((!Parser_is(self, text)))
    {
        return 0;
    }
    Parser_advance(self);
    return 1;
}

void Parser_expect(Parser* self, char* text)
{
    if ((!Parser_eat(self, text)))
    {
        Parser_fail(self, text);
    }
}

String Parser_ident(Parser* self)
{
    if ((self->token.kind != TokenKind_Ident))
    {
        Parser_fail(self, "a name");
    }
    return Parser_advance(self).text;
}

Type Parser_type(Parser* self)
{
    Type type = (Type){ .name = Parser_ident(self), };
    if (Parser_eat(self, "<"))
    {
        while (Parser_until(self, ">"))
        {
            Mem_Push_Type((&type.args), (&type.args_len), Parser_type(self));
            Parser_eat(self, ",");
        }
    }
    while (Parser_eat(self, "*"))
    {
        type.is_ptr = (type.is_ptr + 1);
    }
    return type;
}

void Parser_names(Parser* self, Ptr_String* list, int* len)
{
    if ((!Parser_eat(self, "<")))
    {
        return;
    }
    while (Parser_until(self, ">"))
    {
        Mem_Push_String(list, len, Parser_ident(self));
        Parser_eat(self, ",");
    }
}

Expr Parser_expr(Parser* self)
{
    Expr lhs = Parser_binary(self, 1);
    if ((!Parser_is(self, "=")))
    {
        return lhs;
    }
    int line = Parser_advance(self).line;
    return (Expr){ .kind = ExprKind_Assign, .line = line, .lhs = Mem_Box_Expr(lhs), .rhs = Mem_Box_Expr(Parser_expr(self)), };
}

static int precedence(String op)
{
    if (String_is(op, "||"))
    {
        return 1;
    }
    if (String_is(op, "&&"))
    {
        return 2;
    }
    if ((String_is(op, "==") || String_is(op, "!=")))
    {
        return 3;
    }
    if ((((String_is(op, "<") || String_is(op, ">")) || String_is(op, "<=")) || String_is(op, ">=")))
    {
        return 4;
    }
    if ((String_is(op, "+") || String_is(op, "-")))
    {
        return 5;
    }
    if (((String_is(op, "*") || String_is(op, "/")) || String_is(op, "%")))
    {
        return 6;
    }
    return 0;
}

static Expr Parser_binary(Parser* self, int min)
{
    Expr lhs = Parser_unary(self);
    while (((self->token.kind == TokenKind_Symbol) && (precedence(self->token.text) >= min)))
    {
        Token op = Parser_advance(self);
        Expr rhs = Parser_binary(self, (precedence(op.text) + 1));
        lhs = (Expr){ .kind = ExprKind_Binary, .line = op.line, .text = op.text, .lhs = Mem_Box_Expr(lhs), .rhs = Mem_Box_Expr(rhs), };
    }
    return lhs;
}

static Expr Parser_unary(Parser* self)
{
    if (((((!Parser_is(self, "-")) && (!Parser_is(self, "!"))) && (!Parser_is(self, "*"))) && (!Parser_is(self, "&"))))
    {
        return Parser_postfix(self);
    }
    Token op = Parser_advance(self);
    return (Expr){ .kind = ExprKind_Unary, .line = op.line, .text = op.text, .lhs = Mem_Box_Expr(Parser_unary(self)), };
}

static Expr Parser_postfix(Parser* self)
{
    Expr expr = Parser_primary(self);
    while (1)
    {
        Expr next = (Expr){ .line = self->token.line, .lhs = Mem_Box_Expr(expr), };
        if (Parser_eat(self, "("))
        {
            next.kind = ExprKind_Call;
            while (Parser_until(self, ")"))
            {
                Mem_Push_Expr((&next.args), (&next.args_len), Parser_expr(self));
                Parser_eat(self, ",");
            }
        }
        else if (Parser_eat(self, "["))
        {
            next.kind = ExprKind_Index;
            next.rhs = Mem_Box_Expr(Parser_expr(self));
            Parser_expect(self, "]");
        }
        else if (Parser_eat(self, "."))
        {
            next.kind = ExprKind_Member;
            next.text = Parser_ident(self);
        }
        else
        {
            return expr;
        }
        expr = next;
    }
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
    if (Parser_is(self, "{"))
    {
        return Parser_block(self);
    }
    if (Parser_eat(self, "inline"))
    {
        return Parser_inline_c(self);
    }
    if (((token.kind == TokenKind_Ident) && Parser_is_struct_lit((*self))))
    {
        return Parser_struct_lit(self);
    }
    if ((Parser_is(self, "true") || Parser_is(self, "false")))
    {
        expr.kind = ExprKind_BoolLit;
    }
    else if ((token.kind == TokenKind_Ident))
    {
        return Parser_path(self);
    }
    else if ((token.kind == TokenKind_IntLit))
    {
        expr.kind = ExprKind_IntLit;
    }
    else if ((token.kind == TokenKind_FloatLit))
    {
        expr.kind = ExprKind_FloatLit;
    }
    else if ((token.kind == TokenKind_CharLit))
    {
        expr.kind = ExprKind_CharLit;
    }
    else if ((token.kind == TokenKind_StringLit))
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
    Mem_Push_String((&expr.path), (&expr.path_len), Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        if ((!Parser_eat(self, "<")))
        {
            Mem_Push_String((&expr.path), (&expr.path_len), Parser_ident(self));
            continue;
        }
        while (Parser_until(self, ">"))
        {
            Mem_Push_Type((&expr.types), (&expr.types_len), Parser_type(self));
            Parser_eat(self, ",");
        }
    }
    return expr;
}

Expr Parser_inline_c(Parser* self)
{
    int line = self->token.line;
    if ((!Parser_is(self, "{")))
    {
        Parser_fail(self, "`{`");
    }
    String code = Lexer_raw((&self->lexer));
    Parser_advance(self);
    return (Expr){ .kind = ExprKind_Inline, .line = line, .text = code, };
}

static int Parser_is_struct_lit(Parser self)
{
    int depth = 0;
    if ((self.token.kind != TokenKind_Ident))
    {
        return 0;
    }
    Parser_advance((&self));
    while (((Parser_is((&self), "<") || Parser_is((&self), ">")) || ((depth > 0) && (((self.token.kind == TokenKind_Ident) || Parser_is((&self), ",")) || Parser_is((&self), "*")))))
    {
        if (Parser_is((&self), "<"))
        {
            depth = (depth + 1);
        }
        if (Parser_is((&self), ">"))
        {
            depth = (depth - 1);
        }
        Parser_advance((&self));
    }
    if (((depth != 0) || (!Parser_eat((&self), "{"))))
    {
        return 0;
    }
    return (Parser_is((&self), ".") || Parser_is((&self), "}"));
}

static Expr Parser_struct_lit(Parser* self)
{
    Expr expr = (Expr){ .kind = ExprKind_StructLit, .line = self->token.line, };
    Mem_Push_Type((&expr.types), (&expr.types_len), Parser_type(self));
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Parser_expect(self, ".");
        FieldInit field = (FieldInit){ .name = Parser_ident(self), };
        Parser_expect(self, "=");
        field.value = Mem_Box_Expr(Parser_expr(self));
        Mem_Push_FieldInit((&expr.fields), (&expr.fields_len), field);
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
        return Parser_forever(self, stat);
    }
    if (Parser_eat(self, "while"))
    {
        stat.kind = StatKind_While;
        Parser_cond(self, (&stat));
        return stat;
    }
    if (Parser_eat(self, "return"))
    {
        stat.kind = StatKind_Return;
        if (((!Parser_is(self, ";")) && (!Parser_is(self, "}"))))
        {
            stat.expr = Mem_Box_Expr(Parser_expr(self));
        }
    }
    else if (Parser_eat(self, "yield"))
    {
        stat.kind = StatKind_Yield;
        stat.expr = Mem_Box_Expr(Parser_expr(self));
    }
    else if (Parser_eat(self, "break"))
    {
        stat.kind = StatKind_Break;
    }
    else if (Parser_eat(self, "continue"))
    {
        stat.kind = StatKind_Continue;
    }
    else if (Parser_is_var((*self)))
    {
        stat = Parser_var(self, stat);
    }
    else
    {
        stat.expr = Mem_Box_Expr(Parser_expr(self));
        if (((stat.expr.data->kind == ExprKind_Block) || (stat.expr.data->kind == ExprKind_Inline)))
        {
            return stat;
        }
    }
    Parser_end(self);
    return stat;
}

static void Parser_end(Parser* self)
{
    if ((!Parser_is(self, "}")))
    {
        Parser_expect(self, ";");
    }
}

Expr Parser_block(Parser* self)
{
    Expr expr = (Expr){ .kind = ExprKind_Block, .line = self->token.line, };
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Mem_Push_Stat((&expr.stats), (&expr.stats_len), Parser_stat(self));
    }
    return expr;
}

static void Parser_cond(Parser* self, Stat* stat)
{
    Parser_expect(self, "(");
    stat->expr = Mem_Box_Expr(Parser_expr(self));
    Parser_expect(self, ")");
    stat->body = Mem_Box_Expr(Parser_block(self));
}

static Stat Parser_if_stat(Parser* self, Stat stat)
{
    stat.kind = StatKind_If;
    Parser_cond(self, (&stat));
    if ((!Parser_eat(self, "else")))
    {
        return stat;
    }
    if (Parser_is(self, "if"))
    {
        stat.other = Mem_Box_Stat(Parser_stat(self));
    }
    else
    {
        Stat other = (Stat){ .kind = StatKind_Expr, .line = self->token.line, };
        other.expr = Mem_Box_Expr(Parser_block(self));
        stat.other = Mem_Box_Stat(other);
    }
    return stat;
}

static Stat Parser_forever(Parser* self, Stat stat)
{
    Expr one = (Expr){ .kind = ExprKind_IntLit, .line = stat.line, .text = String_from("1"), };
    Parser_expect(self, "(");
    Parser_expect(self, ";");
    Parser_expect(self, ";");
    Parser_expect(self, ")");
    stat.kind = StatKind_While;
    stat.expr = Mem_Box_Expr(one);
    stat.body = Mem_Box_Expr(Parser_block(self));
    return stat;
}

static int Parser_is_var(Parser self)
{
    int depth = 0;
    if ((self.token.kind != TokenKind_Ident))
    {
        return 0;
    }
    Parser_advance((&self));
    while (((((Parser_is((&self), "<") || Parser_is((&self), ">")) || Parser_is((&self), ",")) || Parser_is((&self), "*")) || ((depth > 0) && (self.token.kind == TokenKind_Ident))))
    {
        if (Parser_is((&self), "<"))
        {
            depth = (depth + 1);
        }
        if (Parser_is((&self), ">"))
        {
            depth = (depth - 1);
        }
        Parser_advance((&self));
    }
    return ((depth == 0) && (self.token.kind == TokenKind_Ident));
}

static Stat Parser_var(Parser* self, Stat stat)
{
    Type type = Parser_type(self);
    Decl var = (Decl){ .kind = DeclKind_Var, .line = stat.line, .type = Mem_Box_Type(type), };
    var.name = Parser_ident(self);
    if (Parser_eat(self, "="))
    {
        var.body = Mem_Box_Expr(Parser_expr(self));
    }
    stat.kind = StatKind_Decl;
    stat.decl = Mem_Box_Decl(var);
    return stat;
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
        Mem_Push_Attr((&decl.attrs), (&decl.attrs_len), Parser_attr(self));
    }
    decl.is_static = Parser_eat(self, "static");
    if (Parser_eat(self, "struct"))
    {
        return Parser_struct_decl(self, decl);
    }
    if (Parser_eat(self, "enum"))
    {
        return Parser_enum_decl(self, decl);
    }
    if (Parser_eat(self, "func"))
    {
        return Parser_func(self, decl);
    }
    Parser_fail(self, "a declaration");
    return decl;
}

static Field Parser_field(Parser* self)
{
    int line = self->token.line;
    Type type = Parser_type(self);
    return (Field){ .type = type, .name = Parser_ident(self), .line = line, };
}

static Decl Parser_struct_decl(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Struct;
    decl.name = Parser_ident(self);
    Parser_names(self, (&decl.generics), (&decl.generics_len));
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Mem_Push_Field((&decl.fields), (&decl.fields_len), Parser_field(self));
        Parser_expect(self, ";");
    }
    return decl;
}

static Decl Parser_enum_decl(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Enum;
    decl.name = Parser_ident(self);
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Mem_Push_String((&decl.names), (&decl.names_len), Parser_ident(self));
        Parser_eat(self, ",");
    }
    return decl;
}

static Attr Parser_attr(Parser* self)
{
    Attr attr = (Attr){ 0 };
    Parser_expect(self, "[");
    Parser_expect(self, "[");
    Mem_Push_String((&attr.path), (&attr.path_len), Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        Mem_Push_String((&attr.path), (&attr.path_len), Parser_ident(self));
    }
    if (Parser_eat(self, "("))
    {
        while (Parser_until(self, ")"))
        {
            Mem_Push_Expr((&attr.args), (&attr.args_len), Parser_expr(self));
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
    }
    else if (Parser_eat(self, "include"))
    {
        decl = Parser_include(self, decl);
    }
    else if (Parser_eat(self, "inline"))
    {
        decl.kind = DeclKind_Inline;
        if ((self->token.kind == TokenKind_StringLit))
        {
            decl.name = Parser_advance(self).text;
        }
        decl.code = Parser_inline_c(self).text;
    }
    else
    {
        Parser_fail(self, "a directive");
    }
    return decl;
}

static Decl Parser_include(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Include;
    if ((self->token.kind == TokenKind_StringLit))
    {
        decl.name = Parser_advance(self).text;
        return decl;
    }
    Mem_Push_String((&decl.path), (&decl.path_len), Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        if ((!Parser_eat(self, "{")))
        {
            Mem_Push_String((&decl.path), (&decl.path_len), Parser_ident(self));
            continue;
        }
        while (Parser_until(self, "}"))
        {
            Mem_Push_String((&decl.names), (&decl.names_len), Parser_ident(self));
            Parser_eat(self, ",");
        }
    }
    return decl;
}

static Decl Parser_func(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Func;
    Mem_Push_String((&decl.path), (&decl.path_len), Parser_ident(self));
    Parser_names(self, (&decl.generics), (&decl.generics_len));
    while (Parser_eat(self, "::"))
    {
        Mem_Push_String((&decl.path), (&decl.path_len), Parser_ident(self));
        Parser_names(self, (&decl.generics), (&decl.generics_len));
    }
    Parser_expect(self, "(");
    while (Parser_until(self, ")"))
    {
        Mem_Push_Field((&decl.fields), (&decl.fields_len), Parser_field(self));
        Parser_eat(self, ",");
    }
    if (Parser_eat(self, "->"))
    {
        decl.type = Mem_Box_Type(Parser_type(self));
    }
    if (Parser_eat(self, "inline"))
    {
        decl.body = Mem_Box_Expr(Parser_inline_c(self));
    }
    else
    {
        decl.body = Mem_Box_Expr(Parser_block(self));
    }
    return decl;
}

Eval Eval_new(Ptr_Decl decls, int decls_len, int check_len)
{
    return (Eval){ .decls = decls, .decls_len = decls_len, .check_len = check_len, };
}

int Eval_run(Eval* self)
{
    int i = 0;
    while ((i < self->check_len))
    {
        Decl* decl = (&self->decls.data[i]);
        if ((decl->kind == DeclKind_Struct))
        {
            Eval_struct_decl(self, decl);
        }
        else if ((decl->kind == DeclKind_Func))
        {
            Eval_func(self, decl);
        }
        i = (i + 1);
    }
    return self->diags_len;
}

void Eval_error(Eval* self, int line, char* msg, String name)
{
    Diag diag = (Diag){ .line = line, .msg = msg, .name = name, };
    Mem_Push_Diag((&self->diags), (&self->diags_len), diag);
}

void Eval_mismatch(Eval* self, int line, Type want, Type got)
{
    Diag diag = (Diag){ .line = line, .msg = "type mismatch", .name = want.name, .join = "and", .other = got.name, };
    Mem_Push_Diag((&self->diags), (&self->diags_len), diag);
}

void Eval_check(Eval* self, int line, Maybe_Type want, Maybe_Type got)
{
    if (((want.kind == MaybeKind_None) || (got.kind == MaybeKind_None)))
    {
        return;
    }
    if ((!Type_same(want.value, got.value)))
    {
        Eval_mismatch(self, line, want.value, got.value);
    }
}

static int is_number(String name)
{
    return ((((String_is(name, "int") || String_is(name, "char")) || String_is(name, "long")) || String_is(name, "float")) || String_is(name, "double"));
}

Type Type_named(char* name)
{
    return (Type){ .name = String_from(name), };
}

int Type_is_number(Type self)
{
    return ((self.is_ptr == 0) && is_number(self.name));
}

int Type_same(Type self, Type other)
{
    int i = 0;
    if ((Type_is_number(self) && Type_is_number(other)))
    {
        return 1;
    }
    if ((((!String_eq(self.name, other.name)) || (self.is_ptr != other.is_ptr)) || (self.args_len != other.args_len)))
    {
        return 0;
    }
    while ((i < self.args_len))
    {
        if ((!Type_same(self.args.data[i], other.args.data[i])))
        {
            return 0;
        }
        i = (i + 1);
    }
    return 1;
}

Maybe_Type Type_subst(Type self, Ptr_String names, int names_len, Ptr_Type args, int args_len)
{
    Type out = (Type){ .name = self.name, .is_ptr = self.is_ptr, };
    int i = 0;
    while ((i < names_len))
    {
        if (String_eq(self.name, names.data[i]))
        {
            if ((i >= args_len))
            {
                return Maybe_none_Type();
            }
            out = args.data[i];
            out.is_ptr = (out.is_ptr + self.is_ptr);
            return Maybe_some_Type(out);
        }
        i = (i + 1);
    }
    i = 0;
    while ((i < self.args_len))
    {
        Maybe_Type arg = Type_subst(self.args.data[i], names, names_len, args, args_len);
        if ((arg.kind == MaybeKind_None))
        {
            return arg;
        }
        Mem_Push_Type((&out.args), (&out.args_len), arg.value);
        i = (i + 1);
    }
    return Maybe_some_Type(out);
}

Maybe_Type Type_erase(Type self, Ptr_String names, int names_len)
{
    return Type_subst(self, names, names_len, (Ptr_Type){ 0 }, 0);
}

Maybe_Type Eval_resolve(Eval* self, Type type)
{
    Decl* func = self->current;
    return Type_subst(type, func->generics, func->generics_len, self->args, self->args_len);
}

void Eval_type_ok(Eval* self, Type type, int line)
{
    int i = 0;
    if (((((!is_number(type.name)) && (!String_is(type.name, "void"))) && (Eval_find(self, DeclKind_Struct, type.name) < 0)) && (Eval_find(self, DeclKind_Enum, type.name) < 0)))
    {
        Eval_error(self, line, "unknown type", type.name);
    }
    while ((i < type.args_len))
    {
        Eval_type_ok(self, type.args.data[i], line);
        i = (i + 1);
    }
}

int Eval_find(Eval* self, DeclKind kind, String name)
{
    int i = 0;
    while ((i < self->decls_len))
    {
        if (((self->decls.data[i].kind == kind) && String_eq(self->decls.data[i].name, name)))
        {
            return i;
        }
        i = (i + 1);
    }
    return (-1);
}

int Eval_find_func(Eval* self, Ptr_String path, int path_len)
{
    int i = 0;
    while ((i < self->decls_len))
    {
        Decl* decl = (&self->decls.data[i]);
        if (((decl->kind == DeclKind_Func) && same_path(decl->path, decl->path_len, path, path_len)))
        {
            return i;
        }
        i = (i + 1);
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
    return has_name(decl->names, decl->names_len, member);
}

static int has_name(Ptr_String names, int names_len, String name)
{
    int i = 0;
    while ((i < names_len))
    {
        if (String_eq(names.data[i], name))
        {
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

static int same_path(Ptr_String path, int path_len, Ptr_String other, int other_len)
{
    int i = 0;
    if ((path_len != other_len))
    {
        return 0;
    }
    while ((i < path_len))
    {
        if ((!String_eq(path.data[i], other.data[i])))
        {
            return 0;
        }
        i = (i + 1);
    }
    return 1;
}

void Eval_push_var(Eval* self, Maybe_Type type, String name, int line)
{
    Var var = (Var){ .type = type, .name = name, .line = line, };
    Mem_Push_Var((&self->vars), (&self->vars_len), var);
}

int Eval_find_var(Eval* self, String name)
{
    int i = (self->vars_len - 1);
    while ((i >= 0))
    {
        if (String_eq(self->vars.data[i].name, name))
        {
            return i;
        }
        i = (i - 1);
    }
    return (-1);
}

static void Eval_var(Eval* self, Decl* decl)
{
    Maybe_Type type = Eval_resolve(self, decl->type.data[0]);
    if ((type.kind == MaybeKind_Some))
    {
        Eval_type_ok(self, type.value, decl->line);
    }
    if ((decl->body.data != 0))
    {
        Eval_check(self, decl->line, type, Eval_expr(self, decl->body.data));
    }
    Eval_push_var(self, type, decl->name, decl->line);
}

void Eval_snapshot(Eval* self, int line)
{
    int i = 0;
    if (((self->stop_line == 0) || (line > self->stop_line)))
    {
        return;
    }
    self->seen = (Ptr_Var){ 0 };
    self->seen_len = 0;
    while ((i < self->vars_len))
    {
        Mem_Push_Var((&self->seen), (&self->seen_len), self->vars.data[i]);
        i = (i + 1);
    }
}

Maybe_Type Eval_expr(Eval* self, Expr* expr)
{
    if (((expr->kind == ExprKind_IntLit) && String_is(expr->text, "0")))
    {
        return Maybe_none_Type();
    }
    if (((expr->kind == ExprKind_IntLit) || (expr->kind == ExprKind_BoolLit)))
    {
        return Maybe_some_Type(Type_named("int"));
    }
    if ((expr->kind == ExprKind_FloatLit))
    {
        return Maybe_some_Type(Type_named("double"));
    }
    if ((expr->kind == ExprKind_CharLit))
    {
        return Maybe_some_Type(Type_named("char"));
    }
    if ((expr->kind == ExprKind_Path))
    {
        return Eval_path(self, expr);
    }
    if ((expr->kind == ExprKind_Unary))
    {
        return Eval_unary(self, expr);
    }
    if ((expr->kind == ExprKind_Binary))
    {
        return Eval_binary(self, expr);
    }
    if ((expr->kind == ExprKind_Assign))
    {
        return Eval_assign(self, expr);
    }
    if ((expr->kind == ExprKind_Call))
    {
        return Eval_call(self, expr);
    }
    if ((expr->kind == ExprKind_Index))
    {
        return Eval_index(self, expr);
    }
    if ((expr->kind == ExprKind_Member))
    {
        return Eval_member(self, expr);
    }
    if ((expr->kind == ExprKind_StructLit))
    {
        return Eval_struct_lit(self, expr);
    }
    if ((expr->kind == ExprKind_Block))
    {
        return Eval_block(self, expr);
    }
    return Maybe_none_Type();
}

static int is_compare(String op)
{
    return (((((((String_is(op, "==") || String_is(op, "!=")) || String_is(op, "<")) || String_is(op, ">")) || String_is(op, "<=")) || String_is(op, ">=")) || String_is(op, "&&")) || String_is(op, "||"));
}

static Maybe_Type Eval_unary(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_expr(self, expr->lhs.data);
    if (String_is(expr->text, "!"))
    {
        return Maybe_some_Type(Type_named("int"));
    }
    if ((type.kind == MaybeKind_None))
    {
        return type;
    }
    if (String_is(expr->text, "&"))
    {
        type.value.is_ptr = (type.value.is_ptr + 1);
    }
    else if (String_is(expr->text, "*"))
    {
        if ((type.value.is_ptr == 0))
        {
            Eval_error(self, expr->line, "not a pointer", type.value.name);
            return Maybe_none_Type();
        }
        type.value.is_ptr = (type.value.is_ptr - 1);
    }
    return type;
}

static Maybe_Type Eval_binary(Eval* self, Expr* expr)
{
    Maybe_Type lhs = Eval_expr(self, expr->lhs.data);
    Maybe_Type rhs = Eval_expr(self, expr->rhs.data);
    if ((((((lhs.kind == MaybeKind_Some) && (rhs.kind == MaybeKind_Some)) && (lhs.value.is_ptr > 0)) && Type_is_number(rhs.value)) && (String_is(expr->text, "+") || String_is(expr->text, "-"))))
    {
        return lhs;
    }
    Eval_check(self, expr->line, lhs, rhs);
    if (is_compare(expr->text))
    {
        return Maybe_some_Type(Type_named("int"));
    }
    return lhs;
}

static Maybe_Type Eval_assign(Eval* self, Expr* expr)
{
    Maybe_Type lhs = Eval_expr(self, expr->lhs.data);
    Maybe_Type rhs = Eval_expr(self, expr->rhs.data);
    Eval_check(self, expr->line, lhs, rhs);
    return lhs;
}

static Maybe_Type Eval_path(Eval* self, Expr* expr)
{
    String last = expr->path.data[(expr->path_len - 1)];
    if ((expr->path_len == 1))
    {
        int var = Eval_find_var(self, last);
        if ((var >= 0))
        {
            return self->vars.data[var].type;
        }
    }
    if (((expr->path_len == 2) && Eval_is_enum_member(self, expr->path.data[0], last)))
    {
        Type type = (Type){ .name = expr->path.data[0], };
        return Maybe_some_Type(type);
    }
    if ((Eval_find_func(self, expr->path, expr->path_len) < 0))
    {
        Eval_error(self, expr->line, "unknown name", last);
    }
    return Maybe_none_Type();
}

static void Eval_args(Eval* self, Expr* expr, Decl* func)
{
    int i = 0;
    while ((i < expr->args_len))
    {
        Maybe_Type got = Eval_expr(self, (&expr->args.data[i]));
        if (((func != 0) && (i < func->fields_len)))
        {
            Field param = func->fields.data[i];
            Maybe_Type want = Type_erase(param.type, func->generics, func->generics_len);
            Eval_check(self, expr->line, want, got);
        }
        i = (i + 1);
    }
}

static Maybe_Type Eval_call(Eval* self, Expr* expr)
{
    Expr* callee = expr->lhs.data;
    if ((callee->kind != ExprKind_Path))
    {
        Eval_expr(self, callee);
        Eval_args(self, expr, 0);
        return Maybe_none_Type();
    }
    String name = callee->path.data[(callee->path_len - 1)];
    int index = Eval_find_func(self, callee->path, callee->path_len);
    if ((index < 0))
    {
        Eval_error(self, expr->line, "unknown func", name);
        Eval_args(self, expr, 0);
        return Maybe_none_Type();
    }
    Decl* func = (&self->decls.data[index]);
    if ((func->fields_len != expr->args_len))
    {
        Eval_error(self, expr->line, "wrong number of args to", name);
    }
    Eval_args(self, expr, func);
    if ((func->type.data == 0))
    {
        return Maybe_some_Type(Type_named("void"));
    }
    return Type_erase(func->type.data[0], func->generics, func->generics_len);
}

Maybe_Type Eval_field_type(Eval* self, Type owner, String name, int line)
{
    int index = Eval_find(self, DeclKind_Struct, owner.name);
    int i = 0;
    if ((index < 0))
    {
        Eval_error(self, line, "not a struct", owner.name);
        return Maybe_none_Type();
    }
    Decl* decl = (&self->decls.data[index]);
    while ((i < decl->fields_len))
    {
        Field field = decl->fields.data[i];
        if (String_eq(field.name, name))
        {
            return Type_subst(field.type, decl->generics, decl->generics_len, owner.args, owner.args_len);
        }
        i = (i + 1);
    }
    Eval_error(self, line, "no field", name);
    return Maybe_none_Type();
}

static Maybe_Type Eval_member(Eval* self, Expr* expr)
{
    Maybe_Type owner = Eval_expr(self, expr->lhs.data);
    if ((owner.kind == MaybeKind_None))
    {
        return owner;
    }
    return Eval_field_type(self, owner.value, expr->text, expr->line);
}

static Maybe_Type Eval_struct_lit(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_resolve(self, expr->types.data[0]);
    int i = 0;
    if ((type.kind == MaybeKind_Some))
    {
        Eval_type_ok(self, type.value, expr->line);
    }
    while ((i < expr->fields_len))
    {
        FieldInit init = expr->fields.data[i];
        Maybe_Type got = Eval_expr(self, init.value.data);
        if ((type.kind == MaybeKind_Some))
        {
            Maybe_Type want = Eval_field_type(self, type.value, init.name, expr->line);
            Eval_check(self, expr->line, want, got);
        }
        i = (i + 1);
    }
    return type;
}

static Maybe_Type Eval_index(Eval* self, Expr* expr)
{
    Maybe_Type type = Eval_expr(self, expr->lhs.data);
    Maybe_Type at = Eval_expr(self, expr->rhs.data);
    if (((at.kind == MaybeKind_Some) && (!Type_is_number(at.value))))
    {
        Eval_error(self, expr->line, "index is not a number", at.value.name);
    }
    if ((type.kind == MaybeKind_None))
    {
        return type;
    }
    if ((type.value.is_ptr == 0))
    {
        Eval_error(self, expr->line, "cannot index", type.value.name);
        return Maybe_none_Type();
    }
    type.value.is_ptr = (type.value.is_ptr - 1);
    return type;
}

Maybe_Type Eval_block(Eval* self, Expr* expr)
{
    int vars_len = self->vars_len;
    Maybe_Type result = Maybe_some_Type(Type_named("void"));
    int i = 0;
    while ((i < expr->stats_len))
    {
        Eval_snapshot(self, expr->stats.data[i].line);
        Maybe_Type type = Eval_stat(self, (&expr->stats.data[i]));
        if ((expr->stats.data[i].kind == StatKind_Decl))
        {
            Eval_snapshot(self, expr->stats.data[i].line);
        }
        if ((expr->stats.data[i].kind == StatKind_Yield))
        {
            result = type;
        }
        i = (i + 1);
    }
    self->vars_len = vars_len;
    return result;
}

Maybe_Type Eval_stat(Eval* self, Stat* stat)
{
    if (((stat->kind == StatKind_Expr) || (stat->kind == StatKind_Yield)))
    {
        return Eval_expr(self, stat->expr.data);
    }
    if ((stat->kind == StatKind_Decl))
    {
        Eval_var(self, stat->decl.data);
    }
    else if (((stat->kind == StatKind_If) || (stat->kind == StatKind_While)))
    {
        Eval_expr(self, stat->expr.data);
        Eval_block(self, stat->body.data);
        if ((stat->other.data != 0))
        {
            Eval_stat(self, stat->other.data);
        }
    }
    else if ((stat->kind == StatKind_Return))
    {
        Eval_ret(self, stat);
    }
    return Maybe_some_Type(Type_named("void"));
}

static void Eval_ret(Eval* self, Stat* stat)
{
    Maybe_Type want = Maybe_some_Type(Type_named("void"));
    Maybe_Type got = Maybe_some_Type(Type_named("void"));
    if ((self->current->type.data != 0))
    {
        want = Eval_resolve(self, self->current->type.data[0]);
    }
    if ((stat->expr.data != 0))
    {
        got = Eval_expr(self, stat->expr.data);
    }
    Eval_check(self, stat->line, want, got);
}

void Eval_struct_decl(Eval* self, Decl* decl)
{
    int i = 0;
    while ((i < decl->fields_len))
    {
        Maybe_Type type = Type_erase(decl->fields.data[i].type, decl->generics, decl->generics_len);
        if ((type.kind == MaybeKind_Some))
        {
            Eval_type_ok(self, type.value, decl->line);
        }
        i = (i + 1);
    }
}

void Eval_func(Eval* self, Decl* decl)
{
    int i = 0;
    self->current = decl;
    self->args_len = 0;
    self->vars_len = 0;
    while ((i < decl->fields_len))
    {
        Maybe_Type type = Eval_resolve(self, decl->fields.data[i].type);
        if ((type.kind == MaybeKind_Some))
        {
            Eval_type_ok(self, type.value, decl->line);
        }
        Eval_push_var(self, type, decl->fields.data[i].name, decl->fields.data[i].line);
        i = (i + 1);
    }
    Eval_snapshot(self, decl->line);
    if ((decl->type.data != 0))
    {
        Maybe_Type ret = Eval_resolve(self, decl->type.data[0]);
        if ((ret.kind == MaybeKind_Some))
        {
            Eval_type_ok(self, ret.value, decl->line);
        }
    }
    if ((decl->body.data->kind == ExprKind_Block))
    {
        Eval_block(self, decl->body.data);
    }
}

char* File_read(char* path)
{
    FILE *f = fopen(path, "rb");

    if (!f)
    {
        return 0;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    char *text = calloc(size + 1, 1);

    fread(text, 1, size, f);
    fclose(f);

    return text;
}

int File_write(char* path, String text)
{
    FILE *f = fopen(path, "wb");

    if (!f)
    {
        return 0;
    }

    fwrite(text.data, 1, text.len, f);
    fclose(f);

    return 1;
}

char* Path_dir(char* path)
{
    char *slash = strrchr(path, '/');

    if (!slash)
    {
        return ".";
    }

    return strndup(path, slash - path);
}

char* Path_base(char* path)
{
    char *slash = strrchr(path, '/');

    return slash ? slash + 1 : path;
}

char* Path_join(char* dir, String name)
{
    Buf path = (Buf){ 0 };
    Buf_add((&path), dir);
    Buf_add((&path), "/");
    Buf_add_str((&path), name);
    return path.data;
}

char* Path_real(char* path)
{
    char *real = realpath(path, 0);

    return real ? real : strdup(path);
}

int Path_same(char* path, char* other)
{
    return strcmp(path, other) == 0;
}

char* Path_from_uri(char* uri)
{
    char    *out = malloc(strlen(uri) + 1);
    int     n = 0;

    if (strncmp(uri, "file://", 7) == 0)
    {
        uri += 7;
    }

    for (int i = 0; uri[i]; i++)
    {
        unsigned code = 0;

        if (uri[i] == '%' && sscanf(uri + i + 1, "%2x", &code) == 1)
        {
            out[n++] = code;
            i += 2;
        }
        else
        {
            out[n++] = uri[i];
        }
    }

    out[n] = 0;

    return out;
}

int Path_contains(char* text, char* part)
{
    return strstr(text, part) != 0;
}

char* Path_lower(String name)
{
    char *out = malloc(name.len + 1);

    for (int i = 0; i < name.len; i++)
    {
        out[i] = tolower((unsigned char)name.data[i]);
    }

    out[name.len] = 0;

    return out;
}

char* Path_entry(char* dir, int index)
{
    DIR             *d = opendir(dir);
    struct dirent   *entry;
    char            *found = 0;

    if (!d)
    {
        return 0;
    }

    while (!found && (entry = readdir(d)))
    {
        size_t len = strlen(entry->d_name);

        if (len > 4 && strcmp(entry->d_name + len - 4, ".elc") == 0 && index-- == 0)
        {
            found = malloc(strlen(dir) + len + 2);
            sprintf(found, "%s/%s", dir, entry->d_name);
        }
    }

    closedir(d);

    return found;
}

void Unit_load(Unit* self, char* path, char* text, int is_main)
{
    Parser parser = Parser_new(text);
    Ptr_Decl decls = (Ptr_Decl){ 0 };
    int decls_len = 0;
    int i = 0;
    Mem_Push_charp((&self->seen), (&self->seen_len), Path_real(path));
    Parser_file((&parser), (&decls), (&decls_len));
    while ((i < decls_len))
    {
        decls.data[i].file = path;
        i = (i + 1);
    }
    i = 0;
    if (is_main)
    {
        self->diags = parser.diags;
        self->diags_len = parser.diags_len;
    }
    else if ((parser.diags_len > 0))
    {
        return;
    }
    while ((i < decls_len))
    {
        Mem_Push_Decl((&self->decls), (&self->decls_len), decls.data[i]);
        i = (i + 1);
    }
    if (is_main)
    {
        self->main_len = self->decls_len;
    }
    i = 0;
    while ((i < decls_len))
    {
        if ((decls.data[i].kind == DeclKind_Include))
        {
            Unit_include(self, path, (&decls.data[i]));
        }
        i = (i + 1);
    }
}

void Unit_open(Unit* self, char* path)
{
    char* real = Path_real(path);
    int i = 0;
    while ((i < self->seen_len))
    {
        if (Path_same(self->seen.data[i], real))
        {
            return;
        }
        i = (i + 1);
    }
    char* text = File_read(path);
    if ((text != 0))
    {
        Unit_load(self, path, text, 0);
    }
}

static void Unit_include(Unit* self, char* from, Decl* decl)
{
    int i = 0;
    if ((decl->path_len == 0))
    {
        String name = (String){ .data = (decl->name.data + 1), .len = (decl->name.len - 2), };
        Unit_open(self, Path_join(Path_dir(from), name));
        return;
    }
    while ((i < decl->names_len))
    {
        Buf path = (Buf){ 0 };
        Buf_add((&path), self->lib);
        Buf_add((&path), "/");
        Buf_add_str((&path), decl->path.data[0]);
        Buf_add((&path), "_");
        Buf_add((&path), Path_lower(decl->names.data[i]));
        Buf_add((&path), ".elc");
        Unit_open(self, path.data);
        i = (i + 1);
    }
}

int Unit_is_module(Unit* self)
{
    int i = 0;
    while ((i < self->main_len))
    {
        if ((self->decls.data[i].kind == DeclKind_Module))
        {
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

void Unit_parents(Unit* self, char* path)
{
    char* dir = Path_dir(path);
    Buf pattern = (Buf){ 0 };
    int i = 0;
    Buf_add((&pattern), "#include \"./");
    Buf_add((&pattern), Path_base(path));
    Buf_add((&pattern), "\"");
    while (1)
    {
        char* entry = Path_entry(dir, i);
        if ((entry == 0))
        {
            return;
        }
        char* text = File_read(entry);
        if (((text != 0) && Path_contains(text, pattern.data)))
        {
            Unit_open(self, entry);
            if (Path_contains(text, "#module"))
            {
                Unit_parents(self, entry);
            }
        }
        i = (i + 1);
    }
}

char* Io_read(void)
{
    char    line[256];
    int     len = -1;

    while (fgets(line, sizeof(line), stdin))
    {
        if (strncmp(line, "Content-Length:", 15) == 0)
        {
            len = atoi(line + 15);
        }

        if (strcmp(line, "\r\n") == 0 || strcmp(line, "\n") == 0)
        {
            break;
        }
    }

    if (len < 0)
    {
        return 0;
    }

    char *body = calloc(len + 1, 1);

    if (fread(body, 1, len, stdin) != (size_t)len)
    {
        free(body);
        return 0;
    }

    return body;
}

void Io_send(Buf* body)
{
    printf("Content-Length: %d\r\n\r\n", body->len);
    fwrite(body->data, 1, body->len, stdout);
    fflush(stdout);
}

Maybe_String Json_get(char* json, char* key)
{
    int len = 0;
    char* value = Json_find(json, key, (&len));
    if ((value == 0))
    {
        return Maybe_none_String();
    }
    String raw = (String){ .data = value, .len = len, };
    return Maybe_some_String(raw);
}

static char* Json_find(char* json, char* key, int* len)
{
    char    pattern[64];
    char    *at = json;

    snprintf(pattern, sizeof(pattern), "\"%s\"", key);

    while ((at = strstr(at, pattern)))
    {
        char *value = at + strlen(pattern);

        while (*value == ' ' || *value == '\t' || *value == '\r' || *value == '\n')
        {
            value++;
        }

        if (*value != ':')
        {
            at++;
            continue;
        }

        value++;

        while (*value == ' ' || *value == '\t' || *value == '\r' || *value == '\n')
        {
            value++;
        }

        char    *end = value;
        int     depth = 0;

        do
        {
            if (*end == '"')
            {
                for (end++; *end && *end != '"'; end++)
                {
                    end += *end == '\\';
                }
            }
            else if (*end == '{' || *end == '[')
            {
                depth++;
            }
            else if (*end == '}' || *end == ']')
            {
                depth--;
            }

            if (*end)
            {
                end++;
            }
        }
        while (*end && depth > 0);

        if (*value != '"' && *value != '{' && *value != '[')
        {
            end = value + strcspn(value, ",}] \t\r\n");
        }

        *len = end - value;
        return value;
    }

    return 0;
}

char* Json_text(String raw)
{
    char    *out = malloc(raw.len + 1);
    int     n = 0;

    for (int i = 1; i < raw.len - 1; i++)
    {
        char c = raw.data[i];

        if (c != '\\')
        {
            out[n++] = c;
            continue;
        }

        c = raw.data[++i];

        switch (c)
        {
        case 'n':
            out[n++] = '\n';
            break;
        case 't':
            out[n++] = '\t';
            break;
        case 'r':
            out[n++] = '\r';
            break;
        case 'u':
        {
            unsigned code = 0;

            sscanf(raw.data + i + 1, "%4x", &code);
            i += 4;

            if (code < 0x80)
            {
                out[n++] = code;
            }
            else if (code < 0x800)
            {
                out[n++] = 0xc0 | (code >> 6);
                out[n++] = 0x80 | (code & 0x3f);
            }
            else
            {
                out[n++] = 0xe0 | (code >> 12);
                out[n++] = 0x80 | ((code >> 6) & 0x3f);
                out[n++] = 0x80 | (code & 0x3f);
            }

            break;
        }
        default:
            out[n++] = c;
            break;
        }
    }

    out[n] = 0;

    return out;
}

static void Publish_diag(Buf* out, Diag diag)
{
    Buf_add(out, "{\"range\":{\"start\":{\"line\":");
    Buf_add_int(out, (diag.line - 1));
    Buf_add(out, ",\"character\":0},\"end\":{\"line\":");
    Buf_add_int(out, (diag.line - 1));
    Buf_add(out, ",\"character\":1000}},\"severity\":1,\"source\":\"elc\",\"message\":");
    Buf_add_json(out, Diag_message(diag));
    Buf_add(out, "}");
}

void Publish_diags(String uri, Ptr_Diag diags, int diags_len)
{
    Buf out = (Buf){ 0 };
    int i = 0;
    Buf_add((&out), "{\"jsonrpc\":\"2.0\",\"method\":\"textDocument/publishDiagnostics\",");
    Buf_add((&out), "\"params\":{\"uri\":");
    Buf_add_str((&out), uri);
    Buf_add((&out), ",\"diagnostics\":[");
    while ((i < diags_len))
    {
        if ((i > 0))
        {
            Buf_add((&out), ",");
        }
        Publish_diag((&out), diags.data[i]);
        i = (i + 1);
    }
    Buf_add((&out), "]}}");
    Io_send((&out));
}

String Text_line(char* text, int line)
{
    while (line > 0 && *text)
    {
        line -= *text++ == '\n';
    }

    return (String){ .data = text, .len = strcspn(text, "\n") };
}

String Text_head(String self, int n)
{
    if ((n < self.len))
    {
        self.len = n;
    }
    return self;
}

int Text_int(String raw)
{
    return atoi(raw.data);
}

int Text_is_word(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

String Text_drop_word(String self)
{
    while (((self.len > 0) && Text_is_word(self.data[(self.len - 1)])))
    {
        self.len = (self.len - 1);
    }
    return self;
}

int Text_ends(String self, char* tail)
{
    String end = String_from(tail);
    if ((self.len < end.len))
    {
        return 0;
    }
    String last = (String){ .data = ((self.data + self.len) - end.len), .len = end.len, };
    return String_eq(last, end);
}

int Text_word_start(String self, int column)
{
    if ((column > self.len))
    {
        column = self.len;
    }
    while (((column > 0) && Text_is_word(self.data[(column - 1)])))
    {
        column = (column - 1);
    }
    return column;
}

int Text_word_end(String self, int column)
{
    if ((column > self.len))
    {
        column = self.len;
    }
    while (((column < self.len) && Text_is_word(self.data[column])))
    {
        column = (column + 1);
    }
    return column;
}

int Text_starts(String self, char* head)
{
    String start = String_from(head);
    if ((self.len < start.len))
    {
        return 0;
    }
    return String_eq(Text_head(self, start.len), start);
}

int Text_has(String self, char c)
{
    int i = 0;
    while ((i < self.len))
    {
        if ((self.data[i] == c))
        {
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

String Text_chain(String self)
{
    int start = self.len;
    while (((start > 0) && (Text_is_word(self.data[(start - 1)]) || (self.data[(start - 1)] == '.'))))
    {
        start = (start - 1);
    }
    return (String){ .data = (self.data + start), .len = (self.len - start), };
}

String Text_part(String self, int index)
{
    int start = 0;
    int end = 0;
    while ((end <= self.len))
    {
        if (((end == self.len) || (self.data[end] == '.')))
        {
            if ((index == 0))
            {
                return (String){ .data = (self.data + start), .len = (end - start), };
            }
            index = (index - 1);
            start = (end + 1);
        }
        end = (end + 1);
    }
    return (String){ .data = self.data, .len = 0, };
}

Doc* Server_doc(Server* self, String uri)
{
    int i = 0;
    while ((i < self->docs_len))
    {
        if (String_eq(self->docs.data[i].uri, uri))
        {
            return (&self->docs.data[i]);
        }
        i = (i + 1);
    }
    Doc doc = (Doc){ .uri = uri, .path = Path_from_uri(Json_text(uri)), .unit = Maybe_none_Unit(), };
    Mem_Push_Doc((&self->docs), (&self->docs_len), doc);
    return (&self->docs.data[(self->docs_len - 1)]);
}

Eval Look_eval(Doc* doc, int line)
{
    Unit unit = doc->unit.value;
    Eval eval = Eval_new(unit.decls, unit.decls_len, unit.main_len);
    eval.stop_line = (line + 1);
    Eval_run((&eval));
    return eval;
}

int Look_var(Eval* eval, String name)
{
    int i = (eval->seen_len - 1);
    while (((i >= 0) && (!String_eq(eval->seen.data[i].name, name))))
    {
        i = (i - 1);
    }
    return i;
}

Maybe_Type Look_chain(Eval* eval, String chain)
{
    int index = Look_var(eval, Text_part(chain, 0));
    int i = 1;
    if ((index < 0))
    {
        return Maybe_none_Type();
    }
    Maybe_Type type = eval->seen.data[index].type;
    while (((type.kind == MaybeKind_Some) && (Text_part(chain, i).len > 0)))
    {
        type = Eval_field_type(eval, type.value, Text_part(chain, i), 0);
        i = (i + 1);
    }
    return type;
}

Decl* Look_struct_of(Eval* eval, String chain)
{
    Maybe_Type type = Look_chain(eval, chain);
    if ((type.kind == MaybeKind_None))
    {
        return 0;
    }
    int index = Eval_find(eval, DeclKind_Struct, type.value.name);
    if ((index < 0))
    {
        return 0;
    }
    return (&eval->decls.data[index]);
}

static void Complete_open(Buf* out, String label, int kind)
{
    if ((out->len > 1))
    {
        Buf_add(out, ",");
    }
    Buf_add(out, "{\"label\":");
    Buf_add_json(out, label);
    Buf_add(out, ",\"kind\":");
    Buf_add_int(out, kind);
}

static void Complete_item(Buf* out, String label, int kind)
{
    Complete_open(out, label, kind);
    Buf_add(out, "}");
}

static int Complete_directive(Doc* doc, String before, Buf* out)
{
    if ((!Text_starts(before, "#")))
    {
        return 0;
    }
    if ((before.len == 1))
    {
        Complete_list(out, "header module include inline ", 14);
    }
    else if ((Text_starts(before, "#include") && Text_ends(before, "\"./")))
    {
        Complete_files(doc, "", out);
    }
    else if ((Text_starts(before, "#include") && Text_ends(before, "\"")))
    {
        Complete_files(doc, "./", out);
    }
    else if ((Text_starts(before, "#include") && Text_has(before, '{')))
    {
        Complete_libs(doc, out);
    }
    return 1;
}

static void Complete_items(Doc* doc, int line, String before, Buf* out)
{
    if (Complete_directive(doc, before, out))
    {
        return;
    }
    if ((before.len == 0))
    {
        Complete_decls(out);
        return;
    }
    if ((doc->unit.kind == MaybeKind_None))
    {
        return;
    }
    Eval eval = Look_eval(doc, line);
    if (Text_ends(before, "."))
    {
        before.len = (before.len - 1);
        Complete_members((&eval), Text_chain(before), out);
    }
    else if (Text_ends(before, "::"))
    {
        before.len = (before.len - 2);
        Complete_scoped((&eval), Text_chain(before), out);
    }
    else
    {
        Complete_words((&eval), out);
    }
}

Buf Complete_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    String before = Text_drop_word(Text_head(Text_line(doc->text, line), column));
    Buf_add((&out), "[");
    Complete_items(doc, line, before, (&out));
    Buf_add((&out), "]");
    return out;
}

static void Complete_members(Eval* eval, String chain, Buf* out)
{
    Decl* decl = Look_struct_of(eval, chain);
    int i = 0;
    while (((decl != 0) && (i < decl->fields_len)))
    {
        Complete_item(out, decl->fields.data[i].name, 5);
        i = (i + 1);
    }
}

static void Complete_scoped(Eval* eval, String name, Buf* out)
{
    int index = Eval_find(eval, DeclKind_Enum, name);
    int i = 0;
    while (((index >= 0) && (i < eval->decls.data[index].names_len)))
    {
        Complete_item(out, eval->decls.data[index].names.data[i], 20);
        i = (i + 1);
    }
    i = 0;
    while ((i < eval->decls_len))
    {
        Decl* decl = (&eval->decls.data[i]);
        if ((((decl->kind == DeclKind_Func) && (decl->path_len > 1)) && String_eq(decl->path.data[0], name)))
        {
            Complete_item(out, decl->path.data[1], 3);
        }
        i = (i + 1);
    }
}

static void Complete_list(Buf* out, char* words, int kind)
{
    int i = 0;
    int start = 0;
    while ((words[i] != 0))
    {
        if ((words[i] == ' '))
        {
            Complete_item(out, (String){ .data = (words + start), .len = (i - start), }, kind);
            start = (i + 1);
        }
        i = (i + 1);
    }
}

static void Complete_words(Eval* eval, Buf* out)
{
    Ptr_String spaces = (Ptr_String){ 0 };
    int spaces_len = 0;
    int i = 0;
    Complete_list(out, "func struct enum static return if else while for break continue yield inline ", 14);
    Complete_list(out, "int char long float double void ", 22);
    while ((i < eval->decls_len))
    {
        Decl* decl = (&eval->decls.data[i]);
        if ((decl->kind == DeclKind_Struct))
        {
            Complete_item(out, decl->name, 22);
        }
        else if ((decl->kind == DeclKind_Enum))
        {
            Complete_item(out, decl->name, 13);
        }
        else if (((decl->kind == DeclKind_Func) && (decl->path_len == 1)))
        {
            Complete_item(out, decl->path.data[0], 3);
        }
        else if ((((decl->kind == DeclKind_Func) && (!has_name(spaces, spaces_len, decl->path.data[0]))) && (Eval_find(eval, DeclKind_Struct, decl->path.data[0]) < 0)))
        {
            Mem_Push_String((&spaces), (&spaces_len), decl->path.data[0]);
            Complete_item(out, decl->path.data[0], 9);
        }
        i = (i + 1);
    }
    i = 0;
    while ((i < eval->seen_len))
    {
        Complete_item(out, eval->seen.data[i].name, 6);
        i = (i + 1);
    }
}

void Complete_files(Doc* doc, char* prefix, Buf* out)
{
    char* dir = Path_dir(doc->path);
    char* self_name = Path_base(doc->path);
    int i = 0;
    while (1)
    {
        char* entry = Path_entry(dir, i);
        if ((entry == 0))
        {
            return;
        }
        char* name = Path_base(entry);
        Buf label = (Buf){ 0 };
        Buf_add((&label), prefix);
        Buf_add((&label), name);
        if ((!Path_same(name, self_name)))
        {
            Complete_item(out, Buf_text(label), 17);
        }
        i = (i + 1);
    }
}

char* Complete_lib_name(char* file)
{
    size_t len = strlen(file);

    if (strncmp(file, "elcl_", 5) != 0 || len < 10 || strcmp(file + len - 4, ".elc") != 0)
    {
        return 0;
    }

    char *name = strndup(file + 5, len - 9);

    if (strchr(name, '_'))
    {
        free(name);
        return 0;
    }

    name[0] = toupper((unsigned char)name[0]);

    return name;
}

void Complete_libs(Doc* doc, Buf* out)
{
    char* lib = Unit_lib(doc->path);
    int i = 0;
    while (1)
    {
        char* entry = Path_entry(lib, i);
        if ((entry == 0))
        {
            return;
        }
        char* name = Complete_lib_name(Path_base(entry));
        if ((name != 0))
        {
            Complete_item(out, String_from(name), 9);
        }
        i = (i + 1);
    }
}

static void Complete_snippet(Buf* out, char* label, char* text)
{
    Complete_open(out, String_from(label), 15);
    Buf_add(out, ",\"insertTextFormat\":2,\"insertText\":");
    Buf_add_json(out, String_from(text));
    Buf_add(out, "}");
}

void Complete_decls(Buf* out)
{
    Complete_snippet(out, "struct", "struct ${1:Name}\n{\n    ${2:int} ${3:field};\n}");
    Complete_snippet(out, "enum", "enum ${1:Name}\n{\n    ${2:Member},\n}");
    Complete_snippet(out, "func", "func ${1:Name}::${2:name}(${3}) -> ${4:int}\n{\n    $0\n}");
    Complete_list(out, "static ", 14);
}

void Define_location(Buf* out, char* path, int line)
{
    Buf uri = (Buf){ 0 };
    Buf_add((&uri), "file://");
    Buf_add((&uri), Path_real(path));
    Buf_add(out, "{\"uri\":");
    Buf_add_json(out, Buf_text(uri));
    Buf_add(out, ",\"range\":{\"start\":{\"line\":");
    Buf_add_int(out, (line - 1));
    Buf_add(out, ",\"character\":0},\"end\":{\"line\":");
    Buf_add_int(out, (line - 1));
    Buf_add(out, ",\"character\":0}}}");
}

static int Define_find(Doc* doc, int line, int column, Buf* out)
{
    String text = Text_line(doc->text, line);
    int start = Text_word_start(text, column);
    String before = Text_head(text, start);
    String name = (String){ .data = (text.data + start), .len = (Text_word_end(text, column) - start), };
    if (((doc->unit.kind == MaybeKind_None) || (name.len == 0)))
    {
        return 0;
    }
    Eval eval = Look_eval(doc, line);
    if (Text_ends(before, "."))
    {
        before.len = (before.len - 1);
        return Define_member((&eval), Text_chain(before), name, out);
    }
    if (Text_ends(before, "::"))
    {
        before.len = (before.len - 2);
        return Define_scoped((&eval), Text_chain(before), name, out);
    }
    return Define_word((&eval), doc, name, out);
}

Buf Define_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    if ((!Define_find(doc, line, column, (&out))))
    {
        Buf_add((&out), "null");
    }
    return out;
}

int Define_member(Eval* eval, String chain, String name, Buf* out)
{
    Decl* decl = Look_struct_of(eval, chain);
    int i = 0;
    while (((decl != 0) && (i < decl->fields_len)))
    {
        if (String_eq(decl->fields.data[i].name, name))
        {
            Define_location(out, decl->file, decl->fields.data[i].line);
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

int Define_scoped(Eval* eval, String scope, String name, Buf* out)
{
    Ptr_String path = (Ptr_String){ 0 };
    int path_len = 0;
    Mem_Push_String((&path), (&path_len), scope);
    Mem_Push_String((&path), (&path_len), name);
    int index = Eval_find_func(eval, path, path_len);
    if (((index < 0) && Eval_is_enum_member(eval, scope, name)))
    {
        index = Eval_find(eval, DeclKind_Enum, scope);
    }
    if ((index < 0))
    {
        return 0;
    }
    Define_location(out, eval->decls.data[index].file, eval->decls.data[index].line);
    return 1;
}

int Define_word(Eval* eval, Doc* doc, String name, Buf* out)
{
    int i = Look_var(eval, name);
    if ((i >= 0))
    {
        Define_location(out, doc->path, eval->seen.data[i].line);
        return 1;
    }
    i = Define_find_type(eval, name);
    if ((i < 0))
    {
        i = Define_find_space(eval, name);
    }
    if ((i < 0))
    {
        return 0;
    }
    Define_location(out, eval->decls.data[i].file, eval->decls.data[i].line);
    return 1;
}

static int Define_find_type(Eval* eval, String name)
{
    int index = Eval_find(eval, DeclKind_Struct, name);
    if ((index < 0))
    {
        index = Eval_find(eval, DeclKind_Enum, name);
    }
    return index;
}

static int Define_find_space(Eval* eval, String name)
{
    Ptr_String path = (Ptr_String){ 0 };
    int path_len = 0;
    int i = 0;
    Mem_Push_String((&path), (&path_len), name);
    int index = Eval_find_func(eval, path, path_len);
    while (((index < 0) && (i < eval->decls_len)))
    {
        Decl* decl = (&eval->decls.data[i]);
        if (((decl->kind == DeclKind_Func) && String_eq(decl->path.data[0], name)))
        {
            index = i;
        }
        i = (i + 1);
    }
    return index;
}

static void Server_respond(String id, char* result)
{
    Buf out = (Buf){ 0 };
    Buf_add((&out), "{\"jsonrpc\":\"2.0\",\"id\":");
    Buf_add_str((&out), id);
    Buf_add((&out), ",\"result\":");
    Buf_add((&out), result);
    Buf_add((&out), "}");
    Io_send((&out));
}

void Server_handle(Server* self, char* body)
{
    Maybe_String method = Json_get(body, "method");
    Maybe_String id = Json_get(body, "id");
    if ((method.kind == MaybeKind_None))
    {
        return;
    }
    if (String_is(method.value, "\"initialize\""))
    {
        char* caps = "{\"textDocumentSync\":1,\"definitionProvider\":true,\"completionProvider\":{\"triggerCharacters\":[\".\",\":\",\"#\",\"\\\"\",\"/\",\"{\"]}}";
        Buf result = (Buf){ 0 };
        Buf_add((&result), "{\"capabilities\":");
        Buf_add((&result), caps);
        Buf_add((&result), "}");
        Server_respond(id.value, result.data);
    }
    else if ((String_is(method.value, "\"textDocument/didOpen\"") || String_is(method.value, "\"textDocument/didChange\"")))
    {
        Server_changed(self, body);
    }
    else if (String_is(method.value, "\"textDocument/definition\""))
    {
        Server_define(self, body, id.value);
    }
    else if (String_is(method.value, "\"textDocument/completion\""))
    {
        Server_complete(self, body, id.value);
    }
    else if (String_is(method.value, "\"shutdown\""))
    {
        Server_respond(id.value, "null");
    }
    else if (String_is(method.value, "\"exit\""))
    {
        {
            exit(0);
        }
    }
    else if ((id.kind == MaybeKind_Some))
    {
        Server_respond(id.value, "null");
    }
}

static void Server_changed(Server* self, char* body)
{
    Maybe_String uri = Json_get(body, "uri");
    Maybe_String text = Json_get(body, "text");
    if (((uri.kind == MaybeKind_None) || (text.kind == MaybeKind_None)))
    {
        return;
    }
    Doc* doc = Server_doc(self, uri.value);
    Unit unit = Unit_check(doc->path, Json_text(text.value));
    doc->text = Json_text(text.value);
    if (unit.parsed)
    {
        doc->unit = Maybe_some_Unit(unit);
    }
    Publish_diags(uri.value, unit.diags, unit.diags_len);
}

static Doc* Server_at(Server* self, char* body, int* line, int* column)
{
    Maybe_String uri = Json_get(body, "uri");
    Maybe_String at_line = Json_get(body, "line");
    Maybe_String at_column = Json_get(body, "character");
    if ((((uri.kind == MaybeKind_None) || (at_line.kind == MaybeKind_None)) || (at_column.kind == MaybeKind_None)))
    {
        return 0;
    }
    line[0] = Text_int(at_line.value);
    column[0] = Text_int(at_column.value);
    return Server_doc(self, uri.value);
}

static void Server_complete(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, (&line), (&column));
    if ((doc == 0))
    {
        Server_respond(id, "[]");
        return;
    }
    Server_respond(id, Complete_run(doc, line, column).data);
}

static void Server_define(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, (&line), (&column));
    if ((doc == 0))
    {
        Server_respond(id, "null");
        return;
    }
    Server_respond(id, Define_run(doc, line, column).data);
}

void Mem_Push_Decl(Ptr_Decl* list, int* len, Decl value)
{
    list->data = realloc(list->data, sizeof(Decl) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_Diag(Ptr_Diag* list, int* len, Diag value)
{
    list->data = realloc(list->data, sizeof(Diag) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_Type(Ptr_Type* list, int* len, Type value)
{
    list->data = realloc(list->data, sizeof(Type) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_String(Ptr_String* list, int* len, String value)
{
    list->data = realloc(list->data, sizeof(String) * (*len + 1));
    list->data[(*len)++] = value;
}

Ptr_Expr Mem_Box_Expr(Expr value)
{
    Ptr_Expr ptr = Mem_Alloc_Expr(1);
    ptr.data[0] = value;
    return ptr;
}

void Mem_Push_Expr(Ptr_Expr* list, int* len, Expr value)
{
    list->data = realloc(list->data, sizeof(Expr) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_FieldInit(Ptr_FieldInit* list, int* len, FieldInit value)
{
    list->data = realloc(list->data, sizeof(FieldInit) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_Stat(Ptr_Stat* list, int* len, Stat value)
{
    list->data = realloc(list->data, sizeof(Stat) * (*len + 1));
    list->data[(*len)++] = value;
}

Ptr_Stat Mem_Box_Stat(Stat value)
{
    Ptr_Stat ptr = Mem_Alloc_Stat(1);
    ptr.data[0] = value;
    return ptr;
}

Ptr_Type Mem_Box_Type(Type value)
{
    Ptr_Type ptr = Mem_Alloc_Type(1);
    ptr.data[0] = value;
    return ptr;
}

Ptr_Decl Mem_Box_Decl(Decl value)
{
    Ptr_Decl ptr = Mem_Alloc_Decl(1);
    ptr.data[0] = value;
    return ptr;
}

void Mem_Push_Attr(Ptr_Attr* list, int* len, Attr value)
{
    list->data = realloc(list->data, sizeof(Attr) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_Field(Ptr_Field* list, int* len, Field value)
{
    list->data = realloc(list->data, sizeof(Field) * (*len + 1));
    list->data[(*len)++] = value;
}

Maybe_Type Maybe_none_Type(void)
{
    return (Maybe_Type){ .kind = MaybeKind_None, };
}

Maybe_Type Maybe_some_Type(Type value)
{
    return (Maybe_Type){ .kind = MaybeKind_Some, .value = value, };
}

void Mem_Push_Var(Ptr_Var* list, int* len, Var value)
{
    list->data = realloc(list->data, sizeof(Var) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_charp(Ptr_charp* list, int* len, char* value)
{
    list->data = realloc(list->data, sizeof(char*) * (*len + 1));
    list->data[(*len)++] = value;
}

Maybe_String Maybe_none_String(void)
{
    return (Maybe_String){ .kind = MaybeKind_None, };
}

Maybe_String Maybe_some_String(String value)
{
    return (Maybe_String){ .kind = MaybeKind_Some, .value = value, };
}

Maybe_Unit Maybe_none_Unit(void)
{
    return (Maybe_Unit){ .kind = MaybeKind_None, };
}

void Mem_Push_Doc(Ptr_Doc* list, int* len, Doc value)
{
    list->data = realloc(list->data, sizeof(Doc) * (*len + 1));
    list->data[(*len)++] = value;
}

Maybe_Unit Maybe_some_Unit(Unit value)
{
    return (Maybe_Unit){ .kind = MaybeKind_Some, .value = value, };
}

Ptr_Expr Mem_Alloc_Expr(int count)
{
    return (Ptr_Expr){ .data = ({
            malloc(sizeof(Expr) * count);
        }), };
}

Ptr_Stat Mem_Alloc_Stat(int count)
{
    return (Ptr_Stat){ .data = ({
            malloc(sizeof(Stat) * count);
        }), };
}

Ptr_Type Mem_Alloc_Type(int count)
{
    return (Ptr_Type){ .data = ({
            malloc(sizeof(Type) * count);
        }), };
}

Ptr_Decl Mem_Alloc_Decl(int count)
{
    return (Ptr_Decl){ .data = ({
            malloc(sizeof(Decl) * count);
        }), };
}

