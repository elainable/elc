#define _GNU_SOURCE
#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Unit Unit;
typedef struct Diag Diag;
typedef struct String String;
typedef struct Ptr_Decl Ptr_Decl;
typedef struct Decl Decl;
typedef struct Ptr_Diag Ptr_Diag;
typedef struct Ptr_charp Ptr_charp;
typedef struct Transpiler Transpiler;
typedef struct Eval Eval;
typedef struct Ptr_Var Ptr_Var;
typedef struct Var Var;
typedef struct Ptr_Type Ptr_Type;
typedef struct Type Type;
typedef struct Buf Buf;
typedef struct Ptr_String Ptr_String;
typedef struct Ptr_Inst Ptr_Inst;
typedef struct Inst Inst;
typedef enum
{
    MaybeKind_Some,
    MaybeKind_None,
} MaybeKind;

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
    DeclKind_Alias,
} DeclKind;

typedef struct Attr Attr;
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
typedef struct CReader CReader;
typedef struct Ptr_CToken Ptr_CToken;
typedef struct CToken CToken;

    #include <fcntl.h>
    #include <sys/wait.h>
    #include <unistd.h>


struct String
{
    char* data;
    int len;
};

struct Diag
{
    char* file;
    int line;
    String span;
    char* msg;
    String name;
    char* join;
    String other;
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
    Ptr_charp texts;
    int texts_len;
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
    char* file;
    Ptr_Type args;
    int args_len;
    int check_len;
    Ptr_Diag diags;
    int diags_len;
    int stop_line;
    Ptr_Var seen;
    int seen_len;
};

struct Buf
{
    char* data;
    int len;
    int cap;
};

struct Ptr_String
{
    String* data;
};

struct Ptr_Inst
{
    Inst* data;
};

struct Transpiler
{
    Eval eval;
    Buf includes;
    Buf types;
    Buf structs;
    Buf protos;
    Buf bodies;
    Buf* out;
    Ptr_String done;
    int done_len;
    Ptr_String typedefs;
    int typedefs_len;
    Ptr_Type pending;
    int pending_len;
    Ptr_Inst insts;
    int insts_len;
    int indent;
};

struct Lexer
{
    char* src;
    int pos;
    int line;
    char* error;
    int error_line;
    char* error_at;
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
    Token last;
    Ptr_Diag diags;
    int diags_len;
};

struct Type
{
    String name;
    Ptr_Type args;
    int args_len;
    int is_ptr;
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
    int is_c;
    Ptr_Attr attrs;
    int attrs_len;
    String name;
    String code;
    String c_name;
    int is_variadic;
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
    String span;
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

struct Ptr_CToken
{
    CToken* data;
};

struct CReader
{
    Ptr_CToken tokens;
    int tokens_len;
    Ptr_Decl decls;
    int decls_len;
};

struct CToken
{
    Token token;
    char* file;
    int line;
};

struct Inst
{
    Decl* decl;
    Ptr_Type args;
    int args_len;
};

static void print_diag(Unit* unit, Diag diag);
int main(int argc, char** argv);
static void print_usage(void);
String String_from(char* text);
int String_is(String self, char* text);
int String_eq(String self, String other);
String String_head(String self, int n);
int String_starts(String self, char* head);
int String_ends(String self, char* tail);
int String_has(String self, char c);
static void Buf_grow(Buf* self, int n);
void Buf_add_char(Buf* self, char c);
void Buf_add_str(Buf* self, String text);
void Buf_add(Buf* self, char* text);
void Buf_add_int(Buf* self, int value);
String Buf_text(Buf self);
void Buf_add_json(Buf* self, String text);
char* File_read(char* path);
int File_write(char* path, String text);
static char* Unit_lib(char* path);
char* Unit_text(Unit* self, char* path);
Unit Unit_check(char* path, char* text);
char* Path_dir(char* path);
char* Path_base(char* path);
char* Path_join(char* dir, String name);
char* Path_real(char* path);
int Path_same(char* path, char* other);
char* Path_from_uri(char* uri);
char* Path_entry(char* dir, char* ext, int index);
Parser Parser_new(char* src);
void Parser_file(Parser* self, Ptr_Decl* decls, int* len);
String Diag_message(Diag self);
int Diag_where(char* text, char* at, int* line, int* column);
int Diag_column(Diag self, char* text);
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
String Parser_span(Parser* self, char* start);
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
void Eval_error(Eval* self, int line, String span, char* msg, String name);
void Eval_mismatch(Eval* self, int line, String span, Type want, Type got);
void Eval_check(Eval* self, int line, String span, Maybe_Type want, Maybe_Type got);
static int is_number(String name);
Type Type_named(char* name);
int Type_is_number(Type self);
int Type_is_void_ptr(Type self);
int Type_same(Type self, Type other);
void Type_add_text(Type self, Buf* out);
String Type_text(Type self);
Maybe_Type Type_subst(Type self, Ptr_String names, int names_len, Ptr_Type args, int args_len);
Maybe_Type Type_erase(Type self, Ptr_String names, int names_len);
Maybe_Type Eval_resolve(Eval* self, Type type);
void Eval_type_ok(Eval* self, Type type, int line);
Type Eval_unalias(Eval* self, Type type);
Maybe_Type Eval_unalias_maybe(Eval* self, Maybe_Type type);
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
int Unit_contains(char* text, char* part);
char* Unit_lower(String name);
char* Unit_find(char* text, char* part);
String Unit_quoted(char* at);
void Unit_load(Unit* self, char* path, char* text, int is_main);
void Unit_open(Unit* self, char* path);
static int Unit_has_header(Unit* self, char* name);
static void Unit_header(Unit* self, String name);
static void Unit_include(Unit* self, char* from, Decl* decl);
void Unit_orphan(Unit* self, char* path);
int Unit_is_module(Unit* self);
static int Unit_includes(char* text, char* from, char* real);
static int Unit_parents_in(Unit* self, char* dir, char* real);
int Unit_parents(Unit* self, char* path);
static CReader* CReader_cache(String name, CReader* reader);
CReader CReader_header(String name);
void CReader_add(CReader* self, Decl decl);
int CReader_find(CReader* self, DeclKind kind, String name);
char* C_cpp(char* header, int macros);
int C_int(String text);
char* C_unquote(String text);
static int C_is_noise(String word);
static int C_is_wrapper(String word);
static Token C_skip_group(Lexer* lexer, Token token);
void CReader_tokenize(CReader* self, char* text);
String CReader_text(CReader* self, int i);
int CReader_is(CReader* self, int i, char* text);
int CReader_is_ident(CReader* self, int i);
static int CReader_is_open(CReader* self, int i);
static int CReader_is_close(CReader* self, int i);
int CReader_find_at(CReader* self, int start, int end, char* text);
int CReader_closing(CReader* self, int open);
void CReader_read(CReader* self);
static int C_is_number_word(String word);
static int C_is_tag_word(String word);
static char* C_number_name(char* name, String word);
String CReader_tag(CReader* self, int keyword);
Type CReader_type(CReader* self, int start, int end);
int CReader_name_at(CReader* self, int start, int end);
void CReader_decl(CReader* self, int start, int end);
int CReader_body(CReader* self, int start, int end);
void CReader_members(CReader* self, int open, int close);
void CReader_global(CReader* self, int name, Type type);
void CReader_fields(CReader* self, int start, int end, int index);
static void CReader_field(CReader* self, int start, int end, int index);
static void CReader_var(CReader* self, int start, int end);
void CReader_func(CReader* self, int start, int paren);
static void CReader_params(CReader* self, int start, int end, Decl* decl);
static void CReader_param(CReader* self, int start, int end, Decl* decl);
void CReader_alias(CReader* self, int name, Type type);
void CReader_typedef(CReader* self, int start, int end);
static void CReader_typedef_struct(CReader* self, int start, int open, int name);
static int C_is_builtin_number(String word);
static Maybe_Type C_macro_type(Lexer* lexer, Token* token, int line);
void CReader_macros(CReader* self, char* text);
Transpiler Transpiler_new(Ptr_Decl decls, int decls_len);
String Transpiler_run(Transpiler* self);
void Type_mangle(Type self, Buf* out);
void Transpiler_func_name(Buf* out, Decl* decl, Ptr_Type args, int args_len);
int Transpiler_is_done(Transpiler* self, String name);
void Transpiler_ctype(Transpiler* self, Type type);
void Transpiler_type(Transpiler* self, Type type);
void Transpiler_declare(Transpiler* self, Type type);
void Transpiler_ensure(Transpiler* self, Type type);
void Transpiler_enum_decl(Transpiler* self, Decl* decl);
void Transpiler_func(Transpiler* self, Decl* decl, Ptr_Type args, int args_len);
static void Transpiler_signature(Transpiler* self, Decl* decl);
void Transpiler_request(Transpiler* self, Decl* decl, Ptr_Type args, int args_len);
void Transpiler_raw(Transpiler* self, String code);
static void Transpiler_word(Transpiler* self, String word);
void Transpiler_stat(Transpiler* self, Stat* stat);
static void Transpiler_expr_stat(Transpiler* self, Expr* expr);
static void Transpiler_ret(Transpiler* self, Stat* stat);
static void Transpiler_newline(Transpiler* self);
void Transpiler_block(Transpiler* self, Expr* expr);
static void Transpiler_var(Transpiler* self, Decl* decl);
static void Transpiler_if_stat(Transpiler* self, Stat* stat);
void Transpiler_expr(Transpiler* self, Expr* expr);
static void Transpiler_bool_lit(Transpiler* self, Expr* expr);
static void Transpiler_binary(Transpiler* self, Expr* expr);
static void Transpiler_call(Transpiler* self, Expr* expr);
void Transpiler_path(Transpiler* self, Expr* expr);
static void Transpiler_func_ref(Transpiler* self, Expr* expr, Decl* decl);
void Transpiler_member(Transpiler* self, Expr* expr);
void Transpiler_struct_lit(Transpiler* self, Expr* expr);
static void Transpiler_include(Transpiler* self, Decl* decl);
static void Transpiler_decl(Transpiler* self, Decl* decl);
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
void Mem_Push_CToken(Ptr_CToken* list, int* len, CToken value);
void Mem_Push_Inst(Ptr_Inst* list, int* len, Inst value);
Ptr_Expr Mem_Alloc_Expr(int count);
Ptr_Stat Mem_Alloc_Stat(int count);
Ptr_Type Mem_Alloc_Type(int count);
Ptr_Decl Mem_Alloc_Decl(int count);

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
    int i = 0;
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
    while ((i < unit.diags_len))
    {
        print_diag((&unit), unit.diags.data[i]);
        i = (i + 1);
    }
    if ((unit.diags_len > 0))
    {
        return 1;
    }
    Transpiler transpiler = Transpiler_new(unit.decls, unit.decls_len);
    if ((!File_write(argv[2], Transpiler_run((&transpiler)))))
    {
        print_usage();
        return 1;
    }
    return 0;
}

static void print_usage(void)
{
    fprintf(stderr, "usage: elcc file.elc out.c\n");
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

String String_head(String self, int n)
{
    if ((n < self.len))
    {
        self.len = n;
    }
    return self;
}

int String_starts(String self, char* head)
{
    String start = String_from(head);
    if ((self.len < start.len))
    {
        return 0;
    }
    return String_eq(String_head(self, start.len), start);
}

int String_ends(String self, char* tail)
{
    String end = String_from(tail);
    if ((self.len < end.len))
    {
        return 0;
    }
    String last = (String){ .data = ((self.data + self.len) - end.len), .len = end.len, };
    return String_eq(last, end);
}

int String_has(String self, char c)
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

char* Unit_text(Unit* self, char* path)
{
    char* real = Path_real(path);
    int i = 0;
    while ((i < self->seen_len))
    {
        if (Path_same(self->seen.data[i], real))
        {
            return self->texts.data[i];
        }
        i = (i + 1);
    }
    return 0;
}

Unit Unit_check(char* path, char* text)
{
    Unit unit = (Unit){ .lib = Unit_lib(path), };
    Unit_load((&unit), path, text, 1);
    if ((unit.parsed && Unit_is_module((&unit))))
    {
        if ((!Unit_parents((&unit), path)))
        {
            Unit_orphan((&unit), path);
        }
    }
    if ((unit.diags_len > 0))
    {
        return unit;
    }
    Eval eval = Eval_new(unit.decls, unit.decls_len, unit.decls_len);
    Eval_run((&eval));
    unit.diags = eval.diags;
    unit.diags_len = eval.diags_len;
    return unit;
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
    if (String_starts(name, "./"))
    {
        name.data = (name.data + 2);
        name.len = (name.len - 2);
    }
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

char* Path_entry(char* dir, char* ext, int index)
{
    size_t          ext_len = strlen(ext);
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

        if (len > ext_len && strcmp(entry->d_name + len - ext_len, ext) == 0 && index-- == 0)
        {
            found = malloc(strlen(dir) + len + 2);
            sprintf(found, "%s/%s", dir, entry->d_name);
        }
    }

    closedir(d);

    return found;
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
    if ((self->lexer.error != 0))
    {
        self->diags_len = 0;
        Diag diag = (Diag){ .line = self->lexer.error_line, .span = (String){ .data = self->lexer.error_at, .len = 1, }, .msg = self->lexer.error, };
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
    if ((self->error == 0))
    {
        self->error = msg;
        self->error_line = self->line;
        self->error_at = (self->src + self->pos);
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
        Diag diag = (Diag){ .line = self->token.line, .span = self->token.text, .msg = "expected", .name = String_from(expected), .join = "but found", .other = self->token.text, };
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
    self->last = token;
    self->token = Lexer_next((&self->lexer));
    return token;
}

String Parser_span(Parser* self, char* start)
{
    char *end = self->last.text.data + self->last.text.len;

    return (String){ .data = start, .len = end > start ? end - start : 0 };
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
    Expr expr = (Expr){ .kind = ExprKind_Assign, .line = line, .lhs = Mem_Box_Expr(lhs), .rhs = Mem_Box_Expr(Parser_expr(self)), };
    expr.span = Parser_span(self, lhs.span.data);
    return expr;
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
        lhs.span = Parser_span(self, lhs.lhs.data->span.data);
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
    Expr expr = (Expr){ .kind = ExprKind_Unary, .line = op.line, .text = op.text, .lhs = Mem_Box_Expr(Parser_unary(self)), };
    expr.span = Parser_span(self, op.text.data);
    return expr;
}

static Expr Parser_postfix(Parser* self)
{
    char* start = self->token.text.data;
    Expr expr = Parser_primary(self);
    expr.span = Parser_span(self, start);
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
        next.span = Parser_span(self, start);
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
        self->file = decl->file;
        if (decl->is_c)
        {
            i = (i + 1);
            continue;
        }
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

void Eval_error(Eval* self, int line, String span, char* msg, String name)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = msg, .name = name, };
    Mem_Push_Diag((&self->diags), (&self->diags_len), diag);
}

void Eval_mismatch(Eval* self, int line, String span, Type want, Type got)
{
    Diag diag = (Diag){ .file = self->file, .line = line, .span = span, .msg = "type mismatch", .name = Type_text(want), .join = "and", .other = Type_text(got), };
    Mem_Push_Diag((&self->diags), (&self->diags_len), diag);
}

void Eval_check(Eval* self, int line, String span, Maybe_Type want, Maybe_Type got)
{
    if (((want.kind == MaybeKind_None) || (got.kind == MaybeKind_None)))
    {
        return;
    }
    want = Eval_unalias_maybe(self, want);
    got = Eval_unalias_maybe(self, got);
    if ((!Type_same(want.value, got.value)))
    {
        Eval_mismatch(self, line, span, want.value, got.value);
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

int Type_is_void_ptr(Type self)
{
    return ((self.is_ptr == 1) && String_is(self.name, "void"));
}

int Type_same(Type self, Type other)
{
    int i = 0;
    if ((Type_is_number(self) && Type_is_number(other)))
    {
        return 1;
    }
    if (((Type_is_void_ptr(self) && (other.is_ptr > 0)) || (Type_is_void_ptr(other) && (self.is_ptr > 0))))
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

void Type_add_text(Type self, Buf* out)
{
    int i = 0;
    Buf_add_str(out, self.name);
    if ((self.args_len > 0))
    {
        Buf_add(out, "<");
        while ((i < self.args_len))
        {
            if ((i > 0))
            {
                Buf_add(out, ", ");
            }
            Type_add_text(self.args.data[i], out);
            i = (i + 1);
        }
        Buf_add(out, ">");
    }
    i = 0;
    while ((i < self.is_ptr))
    {
        Buf_add(out, "*");
        i = (i + 1);
    }
}

String Type_text(Type self)
{
    Buf out = (Buf){ 0 };
    Type_add_text(self, (&out));
    return Buf_text(out);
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
    if ((((((!is_number(type.name)) && (!String_is(type.name, "void"))) && (Eval_find(self, DeclKind_Struct, type.name) < 0)) && (Eval_find(self, DeclKind_Enum, type.name) < 0)) && (Eval_find(self, DeclKind_Alias, type.name) < 0)))
    {
        Eval_error(self, line, type.name, "unknown type", type.name);
    }
    while ((i < type.args_len))
    {
        Eval_type_ok(self, type.args.data[i], line);
        i = (i + 1);
    }
}

Type Eval_unalias(Eval* self, Type type)
{
    int index = Eval_find(self, DeclKind_Alias, type.name);
    int depth = 0;
    while (((index >= 0) && (depth < 16)))
    {
        Type target = self->decls.data[index].type.data[0];
        target.is_ptr = (target.is_ptr + type.is_ptr);
        type = target;
        index = Eval_find(self, DeclKind_Alias, type.name);
        depth = (depth + 1);
    }
    return type;
}

Maybe_Type Eval_unalias_maybe(Eval* self, Maybe_Type type)
{
    if ((type.kind == MaybeKind_Some))
    {
        type.value = Eval_unalias(self, type.value);
    }
    return type;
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
        Eval_check(self, decl->line, decl->body.data->span, type, Eval_expr(self, decl->body.data));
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
            Eval_error(self, expr->line, expr->lhs.data->span, "not a pointer", type.value.name);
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
    Eval_check(self, expr->line, expr->span, lhs, rhs);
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
    Eval_check(self, expr->line, expr->span, lhs, rhs);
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
        int global = Eval_find(self, DeclKind_Var, last);
        if ((global >= 0))
        {
            return Maybe_some_Type(self->decls.data[global].type.data[0]);
        }
    }
    if (((expr->path_len == 2) && Eval_is_enum_member(self, expr->path.data[0], last)))
    {
        Type type = (Type){ .name = expr->path.data[0], };
        return Maybe_some_Type(type);
    }
    if ((Eval_find_func(self, expr->path, expr->path_len) < 0))
    {
        Eval_error(self, expr->line, expr->span, "unknown name", last);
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
            Eval_check(self, expr->line, expr->args.data[i].span, want, got);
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
        Eval_error(self, expr->line, callee->span, "unknown func", name);
        Eval_args(self, expr, 0);
        return Maybe_none_Type();
    }
    Decl* func = (&self->decls.data[index]);
    if (((func->fields_len != expr->args_len) && (!(func->is_variadic && (expr->args_len > func->fields_len)))))
    {
        Eval_error(self, expr->line, expr->span, "wrong number of args to", name);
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
    owner = Eval_unalias(self, owner);
    int index = Eval_find(self, DeclKind_Struct, owner.name);
    int i = 0;
    if ((index < 0))
    {
        Eval_error(self, line, name, "not a struct", owner.name);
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
    Eval_error(self, line, name, "no field", name);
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
            Eval_check(self, expr->line, init.value.data->span, want, got);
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
        Eval_error(self, expr->line, expr->rhs.data->span, "index is not a number", at.value.name);
    }
    if ((type.kind == MaybeKind_None))
    {
        return type;
    }
    if ((type.value.is_ptr == 0))
    {
        Eval_error(self, expr->line, expr->lhs.data->span, "cannot index", type.value.name);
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
    int i = 0;
    while ((i < decl->fields_len))
    {
        Maybe_Type type = Type_erase(decl->fields.data[i].type, decl->generics, decl->generics_len);
        if ((type.kind == MaybeKind_Some))
        {
            Eval_type_ok(self, type.value, decl->fields.data[i].line);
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

int Unit_contains(char* text, char* part)
{
    return strstr(text, part) != 0;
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

char* Unit_find(char* text, char* part)
{
    return strstr(text, part);
}

String Unit_quoted(char* at)
{
    return (String){ .data = at + 1, .len = strcspn(at + 1, "\"\n") };
}

void Unit_load(Unit* self, char* path, char* text, int is_main)
{
    Parser parser = Parser_new(text);
    Ptr_Decl decls = (Ptr_Decl){ 0 };
    int decls_len = 0;
    int i = 0;
    Mem_Push_charp((&self->seen), (&self->seen_len), Path_real(path));
    Mem_Push_charp((&self->texts), (&self->texts_len), text);
    Parser_file((&parser), (&decls), (&decls_len));
    while ((i < decls_len))
    {
        decls.data[i].file = path;
        i = (i + 1);
    }
    i = 0;
    while ((i < parser.diags_len))
    {
        parser.diags.data[i].file = path;
        Mem_Push_Diag((&self->diags), (&self->diags_len), parser.diags.data[i]);
        i = (i + 1);
    }
    i = 0;
    if (is_main)
    {
        self->parsed = (parser.diags_len == 0);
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

static int Unit_has_header(Unit* self, char* name)
{
    int i = 0;
    while ((i < self->seen_len))
    {
        if (Path_same(self->seen.data[i], name))
        {
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

static void Unit_header(Unit* self, String name)
{
    Buf key = (Buf){ 0 };
    int i = 0;
    Buf_add_str((&key), name);
    if (Unit_has_header(self, key.data))
    {
        return;
    }
    Mem_Push_charp((&self->seen), (&self->seen_len), key.data);
    Mem_Push_charp((&self->texts), (&self->texts_len), 0);
    CReader reader = CReader_header(name);
    while ((i < reader.decls_len))
    {
        Decl decl = reader.decls.data[i];
        if ((decl.file == 0))
        {
            decl.file = key.data;
        }
        Mem_Push_Decl((&self->decls), (&self->decls_len), decl);
        i = (i + 1);
    }
}

static void Unit_include(Unit* self, char* from, Decl* decl)
{
    int i = 0;
    if (((decl->path_len == 0) && String_starts(decl->name, "<")))
    {
        Unit_header(self, decl->name);
        return;
    }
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
        Buf_add((&path), Unit_lower(decl->names.data[i]));
        Buf_add((&path), ".elc");
        Unit_open(self, path.data);
        i = (i + 1);
    }
}

void Unit_orphan(Unit* self, char* path)
{
    int i = 0;
    while ((self->decls.data[i].kind != DeclKind_Module))
    {
        i = (i + 1);
    }
    Diag diag = (Diag){ .file = path, .line = self->decls.data[i].line, .msg = "this #module is not included from a #header file, so its types are unknown", };
    Mem_Push_Diag((&self->diags), (&self->diags_len), diag);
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

static int Unit_includes(char* text, char* from, char* real)
{
    char* at = Unit_find(text, "#include \"");
    while ((at != 0))
    {
        String name = Unit_quoted((at + 9));
        if (Path_same(Path_real(Path_join(Path_dir(from), name)), real))
        {
            return 1;
        }
        at = Unit_find((at + 1), "#include \"");
    }
    return 0;
}

static int Unit_parents_in(Unit* self, char* dir, char* real)
{
    int rooted = 0;
    int i = 0;
    while (1)
    {
        char* entry = Path_entry(dir, ".elc", i);
        if ((entry == 0))
        {
            return rooted;
        }
        char* text = File_read(entry);
        if ((((text != 0) && (Unit_text(self, entry) == 0)) && Unit_includes(text, entry, real)))
        {
            Unit_open(self, entry);
            if (((!Unit_contains(text, "#module")) || Unit_parents(self, entry)))
            {
                rooted = 1;
            }
        }
        i = (i + 1);
    }
}

int Unit_parents(Unit* self, char* path)
{
    char* real = Path_real(path);
    char* dir = Path_dir(real);
    int rooted = 0;
    int up = 0;
    while ((up < 3))
    {
        if (Unit_parents_in(self, dir, real))
        {
            rooted = 1;
        }
        dir = Path_dir(dir);
        up = (up + 1);
    }
    return rooted;
}

static CReader* CReader_cache(String name, CReader* reader)
{
    static char     *names[256];
    static CReader  readers[256];
    static int      len;

    for (int i = 0; i < len; i++)
    {
        if (strlen(names[i]) == (size_t)name.len && memcmp(names[i], name.data, name.len) == 0)
        {
            return &readers[i];
        }
    }

    if (!reader || len == 256)
    {
        return 0;
    }

    names[len] = strndup(name.data, name.len);
    readers[len] = *reader;

    return &readers[len++];
}

CReader CReader_header(String name)
{
    CReader* cached = CReader_cache(name, 0);
    CReader reader = (CReader){ 0 };
    Buf header = (Buf){ 0 };
    if ((cached != 0))
    {
        return (*cached);
    }
    Buf_add_str((&header), name);
    char* text = C_cpp(header.data, 0);
    char* macros = C_cpp(header.data, 1);
    if ((text != 0))
    {
        CReader_tokenize((&reader), text);
        CReader_read((&reader));
    }
    if ((macros != 0))
    {
        CReader_macros((&reader), macros);
    }
    CReader_cache(name, (&reader));
    return reader;
}

void CReader_add(CReader* self, Decl decl)
{
    decl.is_c = 1;
    Mem_Push_Decl((&self->decls), (&self->decls_len), decl);
}

int CReader_find(CReader* self, DeclKind kind, String name)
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

char* C_cpp(char* header, int macros)
{
    for (char *c = header; *c; c++)
    {
        if (!isalnum((unsigned char)*c) && !strchr("<>._-/+", *c))
        {
            return 0;
        }
    }

    int to[2];
    int from[2];

    if (pipe(to) != 0 || pipe(from) != 0)
    {
        return 0;
    }

    pid_t pid = fork();

    if (pid == 0)
    {
        char    *cpp = getenv("ELC_CPP");
        int     null = open("/dev/null", O_WRONLY);

        dup2(to[0], 0);
        dup2(from[1], 1);
        dup2(null, 2);
        close(to[1]);
        close(from[0]);

        if (!cpp)
        {
            cpp = "cpp";
        }

        if (macros)
        {
            execlp(cpp, cpp, "-dM", "-", (char *)0);
        }
        else
        {
            execlp(cpp, cpp, "-", (char *)0);
        }

        _exit(1);
    }

    close(to[0]);
    close(from[1]);
    dprintf(to[1], "#include %s\n", header);
    close(to[1]);

    char    *text = 0;
    size_t  len = 0;
    size_t  cap = 0;
    ssize_t n;

    do
    {
        if (len + 4097 > cap)
        {
            cap = (len + 4097) * 2;
            text = realloc(text, cap);
        }

        n = read(from[0], text + len, 4096);

        if (n > 0)
        {
            len += n;
        }
    }
    while (n > 0);

    close(from[0]);
    waitpid(pid, 0, 0);

    if (len == 0)
    {
        free(text);
        return 0;
    }

    text[len] = 0;

    return text;
}

int C_int(String text)
{
    return atoi(text.data);
}

char* C_unquote(String text)
{
    return strndup(text.data + 1, text.len - 2);
}

static int C_is_noise(String word)
{
    return ((((((((((((((((String_is(word, "extern") || String_is(word, "static")) || String_is(word, "inline")) || String_is(word, "__inline")) || String_is(word, "__inline__")) || String_is(word, "const")) || String_is(word, "__const")) || String_is(word, "volatile")) || String_is(word, "__volatile__")) || String_is(word, "restrict")) || String_is(word, "__restrict")) || String_is(word, "__restrict__")) || String_is(word, "__extension__")) || String_is(word, "register")) || String_is(word, "_Noreturn")) || String_is(word, "_Nullable")) || String_is(word, "_Nonnull"));
}

static int C_is_wrapper(String word)
{
    return ((((String_is(word, "__attribute__") || String_is(word, "__asm__")) || String_is(word, "__asm")) || String_is(word, "asm")) || String_is(word, "__declspec"));
}

static Token C_skip_group(Lexer* lexer, Token token)
{
    int depth = 0;
    if ((!String_is(token.text, "(")))
    {
        return token;
    }
    while (1)
    {
        if (String_is(token.text, "("))
        {
            depth = (depth + 1);
        }
        if (String_is(token.text, ")"))
        {
            depth = (depth - 1);
        }
        token = Lexer_next(lexer);
        if (((depth == 0) || (token.kind == TokenKind_End)))
        {
            return token;
        }
    }
}

void CReader_tokenize(CReader* self, char* text)
{
    Lexer lexer = Lexer_new(text);
    Token token = Lexer_next((&lexer));
    char* file = "";
    int base = 0;
    int marker = 0;
    while ((token.kind != TokenKind_End))
    {
        int line = token.line;
        if (((token.kind == TokenKind_Symbol) && String_is(token.text, "#")))
        {
            token = Lexer_next((&lexer));
            if ((token.kind == TokenKind_IntLit))
            {
                base = C_int(token.text);
                marker = line;
                token = Lexer_next((&lexer));
            }
            if (((token.kind == TokenKind_StringLit) && (token.line == line)))
            {
                file = C_unquote(token.text);
            }
            while (((token.kind != TokenKind_End) && (token.line == line)))
            {
                token = Lexer_next((&lexer));
            }
        }
        else if (((token.kind == TokenKind_Ident) && C_is_wrapper(token.text)))
        {
            token = C_skip_group((&lexer), Lexer_next((&lexer)));
        }
        else if (((token.kind == TokenKind_Ident) && C_is_noise(token.text)))
        {
            token = Lexer_next((&lexer));
        }
        else
        {
            CToken ctoken = (CToken){ .token = token, .file = file, .line = (((base + token.line) - marker) - 1), };
            Mem_Push_CToken((&self->tokens), (&self->tokens_len), ctoken);
            token = Lexer_next((&lexer));
        }
    }
}

String CReader_text(CReader* self, int i)
{
    return self->tokens.data[i].token.text;
}

int CReader_is(CReader* self, int i, char* text)
{
    if (((i < 0) || (i >= self->tokens_len)))
    {
        return 0;
    }
    Token token = self->tokens.data[i].token;
    return (((token.kind != TokenKind_StringLit) && (token.kind != TokenKind_CharLit)) && String_is(token.text, text));
}

int CReader_is_ident(CReader* self, int i)
{
    return (((i >= 0) && (i < self->tokens_len)) && (self->tokens.data[i].token.kind == TokenKind_Ident));
}

static int CReader_is_open(CReader* self, int i)
{
    return ((CReader_is(self, i, "(") || CReader_is(self, i, "[")) || CReader_is(self, i, "{"));
}

static int CReader_is_close(CReader* self, int i)
{
    return ((CReader_is(self, i, ")") || CReader_is(self, i, "]")) || CReader_is(self, i, "}"));
}

int CReader_find_at(CReader* self, int start, int end, char* text)
{
    int depth = 0;
    int i = start;
    while ((i < end))
    {
        if (((depth == 0) && CReader_is(self, i, text)))
        {
            return i;
        }
        if (CReader_is_open(self, i))
        {
            depth = (depth + 1);
        }
        else if (CReader_is_close(self, i))
        {
            depth = (depth - 1);
        }
        i = (i + 1);
    }
    return (-1);
}

int CReader_closing(CReader* self, int open)
{
    int depth = 0;
    int i = open;
    while ((i < self->tokens_len))
    {
        if (CReader_is_open(self, i))
        {
            depth = (depth + 1);
        }
        else if (CReader_is_close(self, i))
        {
            depth = (depth - 1);
        }
        if ((depth == 0))
        {
            return i;
        }
        i = (i + 1);
    }
    return self->tokens_len;
}

void CReader_read(CReader* self)
{
    int start = 0;
    int i = 0;
    while ((i < self->tokens_len))
    {
        if ((CReader_is(self, i, "{") && CReader_is(self, (i - 1), ")")))
        {
            i = CReader_closing(self, i);
            CReader_decl(self, start, i);
            start = (i + 1);
        }
        else if (CReader_is_open(self, i))
        {
            i = CReader_closing(self, i);
        }
        else if (CReader_is(self, i, ";"))
        {
            CReader_decl(self, start, i);
            start = (i + 1);
        }
        i = (i + 1);
    }
}

static int C_is_number_word(String word)
{
    return (((((((((String_is(word, "int") || String_is(word, "char")) || String_is(word, "short")) || String_is(word, "long")) || String_is(word, "signed")) || String_is(word, "unsigned")) || String_is(word, "float")) || String_is(word, "double")) || String_is(word, "void")) || String_is(word, "_Bool"));
}

static int C_is_tag_word(String word)
{
    return ((String_is(word, "struct") || String_is(word, "union")) || String_is(word, "enum"));
}

static char* C_number_name(char* name, String word)
{
    String current = String_from(name);
    if (String_is(word, "void"))
    {
        return "void";
    }
    if (String_is(word, "double"))
    {
        return "double";
    }
    if ((String_is(word, "float") && (!String_is(current, "double"))))
    {
        return "float";
    }
    if (String_is(word, "char"))
    {
        return "char";
    }
    if ((String_is(word, "long") && String_is(current, "int")))
    {
        return "long";
    }
    return name;
}

String CReader_tag(CReader* self, int keyword)
{
    String name = CReader_text(self, (keyword + 1));
    Buf c_name = (Buf){ 0 };
    if ((CReader_find(self, DeclKind_Struct, name) >= 0))
    {
        return name;
    }
    Buf_add_str((&c_name), CReader_text(self, keyword));
    Buf_add((&c_name), " ");
    Buf_add_str((&c_name), name);
    Decl decl = (Decl){ .kind = DeclKind_Struct, .name = name, .c_name = Buf_text(c_name), .file = self->tokens.data[(keyword + 1)].file, .line = self->tokens.data[(keyword + 1)].line, };
    CReader_add(self, decl);
    return name;
}

Type CReader_type(CReader* self, int start, int end)
{
    Type type = Type_named("int");
    char* number = "int";
    String name = String_from("");
    int i = start;
    while ((i < end))
    {
        String word = CReader_text(self, i);
        if ((CReader_is(self, i, "*") || CReader_is(self, i, "[")))
        {
            type.is_ptr = (type.is_ptr + 1);
            i = CReader_closing(self, i);
        }
        else if (((C_is_tag_word(word) && String_is(word, "enum")) && CReader_is_ident(self, (i + 1))))
        {
            i = (i + 1);
        }
        else if ((C_is_tag_word(word) && CReader_is_ident(self, (i + 1))))
        {
            name = CReader_tag(self, i);
            i = (i + 1);
        }
        else if (C_is_number_word(word))
        {
            number = C_number_name(number, word);
        }
        else if (CReader_is_ident(self, i))
        {
            name = word;
        }
        i = (i + 1);
    }
    if ((name.len > 0))
    {
        type.name = name;
    }
    else
    {
        type.name = String_from(number);
    }
    return type;
}

int CReader_name_at(CReader* self, int start, int end)
{
    int name = (-1);
    int i = start;
    while (((i < end) && (!CReader_is(self, i, "["))))
    {
        if (CReader_is_ident(self, i))
        {
            name = i;
        }
        i = (i + 1);
    }
    return name;
}

void CReader_decl(CReader* self, int start, int end)
{
    if ((start >= end))
    {
        return;
    }
    if (CReader_is(self, start, "typedef"))
    {
        CReader_typedef(self, (start + 1), end);
        return;
    }
    int open = CReader_find_at(self, start, end, "{");
    int paren = CReader_find_at(self, start, end, "(");
    if (((open >= 0) && ((paren < 0) || (open < paren))))
    {
        CReader_body(self, start, end);
    }
    else if (((paren > start) && CReader_is_ident(self, (paren - 1))))
    {
        CReader_func(self, start, paren);
    }
    else if ((paren < 0))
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
        return (-1);
    }
    if (((!CReader_is_ident(self, (start + 1))) || (open != (start + 2))))
    {
        return (-1);
    }
    int index = CReader_find(self, DeclKind_Struct, CReader_tag(self, start));
    CReader_fields(self, (open + 1), close, index);
    return index;
}

void CReader_members(CReader* self, int open, int close)
{
    int i = (open + 1);
    int want = 1;
    while ((i < close))
    {
        if ((want && CReader_is_ident(self, i)))
        {
            CReader_global(self, i, Type_named("int"));
            want = 0;
        }
        if (CReader_is(self, i, ","))
        {
            want = 1;
        }
        i = (i + 1);
    }
}

void CReader_global(CReader* self, int name, Type type)
{
    Decl decl = (Decl){ .kind = DeclKind_Var, .name = CReader_text(self, name), .type = Mem_Box_Type(type), .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    CReader_add(self, decl);
}

void CReader_fields(CReader* self, int start, int end, int index)
{
    int i = start;
    while ((i < end))
    {
        int stop = CReader_find_at(self, i, end, ";");
        if ((stop < 0))
        {
            return;
        }
        CReader_field(self, i, stop, index);
        i = (stop + 1);
    }
}

static void CReader_field(CReader* self, int start, int end, int index)
{
    int name = CReader_name_at(self, start, end);
    if ((((((name <= start) || (CReader_find_at(self, start, end, "{") >= 0)) || (CReader_find_at(self, start, end, ":") >= 0)) || (CReader_find_at(self, start, end, "(") >= 0)) || (CReader_find_at(self, start, end, ",") >= 0)))
    {
        return;
    }
    Field field = (Field){ .type = CReader_type(self, start, name), .name = CReader_text(self, name), .line = self->tokens.data[name].line, };
    if ((CReader_find_at(self, name, end, "[") >= 0))
    {
        field.type.is_ptr = (field.type.is_ptr + 1);
    }
    Decl* decl = (&self->decls.data[index]);
    Mem_Push_Field((&decl->fields), (&decl->fields_len), field);
}

static void CReader_var(CReader* self, int start, int end)
{
    int name = CReader_name_at(self, start, end);
    if ((C_is_tag_word(CReader_text(self, start)) && ((end - start) == 2)))
    {
        CReader_type(self, start, end);
        return;
    }
    if (((name <= start) || (CReader_find_at(self, start, end, ",") >= 0)))
    {
        return;
    }
    Type type = CReader_type(self, start, name);
    if ((CReader_find_at(self, name, end, "[") >= 0))
    {
        type.is_ptr = (type.is_ptr + 1);
    }
    CReader_global(self, name, type);
}

void CReader_func(CReader* self, int start, int paren)
{
    int name = (paren - 1);
    int close = CReader_closing(self, paren);
    Decl decl = (Decl){ .kind = DeclKind_Func, .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    Mem_Push_String((&decl.path), (&decl.path_len), CReader_text(self, name));
    Type ret = CReader_type(self, start, name);
    if (((!String_is(ret.name, "void")) || (ret.is_ptr > 0)))
    {
        decl.type = Mem_Box_Type(ret);
    }
    CReader_params(self, (paren + 1), close, (&decl));
    CReader_add(self, decl);
}

static void CReader_params(CReader* self, int start, int end, Decl* decl)
{
    int i = start;
    while ((i < end))
    {
        int stop = CReader_find_at(self, i, end, ",");
        if ((stop < 0))
        {
            stop = end;
        }
        CReader_param(self, i, stop, decl);
        i = (stop + 1);
    }
}

static void CReader_param(CReader* self, int start, int end, Decl* decl)
{
    if ((start >= end))
    {
        return;
    }
    if (CReader_is(self, start, "."))
    {
        decl->is_variadic = 1;
        return;
    }
    if ((((end - start) == 1) && CReader_is(self, start, "void")))
    {
        return;
    }
    int name = CReader_name_at(self, start, end);
    Field param = (Field){ .name = String_from("arg"), .line = decl->line, };
    if ((CReader_find_at(self, start, end, "(") >= 0))
    {
        param.type = Type_named("void");
        param.type.is_ptr = 1;
    }
    else if ((((name > start) && (name == (end - 1))) && (!C_is_number_word(CReader_text(self, name)))))
    {
        param.type = CReader_type(self, start, name);
        param.name = CReader_text(self, name);
    }
    else if (((name > start) && CReader_is(self, (name + 1), "[")))
    {
        param.type = CReader_type(self, start, name);
        param.type.is_ptr = (param.type.is_ptr + 1);
        param.name = CReader_text(self, name);
    }
    else
    {
        param.type = CReader_type(self, start, end);
    }
    Mem_Push_Field((&decl->fields), (&decl->fields_len), param);
}

void CReader_alias(CReader* self, int name, Type type)
{
    Decl decl = (Decl){ .kind = DeclKind_Alias, .name = CReader_text(self, name), .type = Mem_Box_Type(type), .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    CReader_add(self, decl);
}

void CReader_typedef(CReader* self, int start, int end)
{
    int open = CReader_find_at(self, start, end, "{");
    int paren = CReader_find_at(self, start, end, "(");
    int after = start;
    if (((paren >= 0) && ((open < 0) || (paren < open))))
    {
        int inner = CReader_name_at(self, paren, CReader_closing(self, paren));
        Type fn = Type_named("void");
        fn.is_ptr = 1;
        if ((inner > paren))
        {
            CReader_alias(self, inner, fn);
        }
        return;
    }
    if ((open >= 0))
    {
        after = (CReader_closing(self, open) + 1);
    }
    int name = CReader_name_at(self, after, end);
    if (((name < after) || (CReader_find_at(self, after, end, ",") >= 0)))
    {
        return;
    }
    if ((CReader_is(self, start, "struct") || CReader_is(self, start, "union")))
    {
        CReader_typedef_struct(self, start, open, name);
    }
    else
    {
        CReader_alias(self, name, CReader_type(self, start, name));
    }
}

static void CReader_typedef_struct(CReader* self, int start, int open, int name)
{
    int tag = (-1);
    if (((CReader_find_at(self, start, name, "*") >= 0) && (open < 0)))
    {
        CReader_alias(self, name, CReader_type(self, start, name));
        return;
    }
    if ((open >= 0))
    {
        tag = CReader_body(self, start, (CReader_closing(self, open) + 1));
    }
    else if (CReader_is_ident(self, (start + 1)))
    {
        tag = CReader_find(self, DeclKind_Struct, CReader_tag(self, start));
    }
    Decl decl = (Decl){ .kind = DeclKind_Struct, .name = CReader_text(self, name), .c_name = CReader_text(self, name), .file = self->tokens.data[name].file, .line = self->tokens.data[name].line, };
    if ((tag >= 0))
    {
        decl.fields = self->decls.data[tag].fields;
        decl.fields_len = self->decls.data[tag].fields_len;
    }
    CReader_add(self, decl);
    if (((tag < 0) && (open >= 0)))
    {
        CReader_fields(self, (open + 1), CReader_closing(self, open), (self->decls_len - 1));
    }
}

static int C_is_builtin_number(String word)
{
    if (word.len < 5 || strncmp(word.data, "__", 2) != 0 || strncmp(word.data + word.len - 2, "__", 2) != 0)
    {
        return 0;
    }

    for (int i = 2; i < word.len - 2; i++)
    {
        if (!isupper((unsigned char)word.data[i]) && !isdigit((unsigned char)word.data[i]) && word.data[i] != '_')
        {
            return 0;
        }
    }

    return 1;
}

static Maybe_Type C_macro_type(Lexer* lexer, Token* token, int line)
{
    Type type = Type_named("int");
    int numbers = 0;
    int strings = 0;
    int voids = 0;
    int others = 0;
    Token prev = token[0];
    while (((token->kind != TokenKind_End) && (token->line == line)))
    {
        if ((((token->kind == TokenKind_IntLit) || (token->kind == TokenKind_FloatLit)) || C_is_builtin_number(token->text)))
        {
            numbers = (numbers + 1);
        }
        else if ((token->kind == TokenKind_StringLit))
        {
            strings = (strings + 1);
        }
        else if (String_is(token->text, "void"))
        {
            voids = (voids + 1);
        }
        else if (((token->kind == TokenKind_Ident) && (prev.kind != TokenKind_IntLit)))
        {
            others = (others + 1);
        }
        prev = token[0];
        token[0] = Lexer_next(lexer);
    }
    if (((others > 0) || (((numbers + strings) + voids) == 0)))
    {
        return Maybe_none_Type();
    }
    if ((strings > 0))
    {
        type = Type_named("char");
    }
    else if ((voids > 0))
    {
        type = Type_named("void");
    }
    if (((strings > 0) || (voids > 0)))
    {
        type.is_ptr = 1;
    }
    return Maybe_some_Type(type);
}

void CReader_macros(CReader* self, char* text)
{
    Lexer lexer = Lexer_new(text);
    Token token = Lexer_next((&lexer));
    while ((token.kind != TokenKind_End))
    {
        int line = token.line;
        token = Lexer_next((&lexer));
        token = Lexer_next((&lexer));
        Token name = token;
        token = Lexer_next((&lexer));
        if ((((((name.kind != TokenKind_Ident) || (name.line != line)) || (name.text.data[name.text.len] == '(')) || (name.text.data[0] == '_')) || (CReader_find(self, DeclKind_Var, name.text) >= 0)))
        {
            while (((token.kind != TokenKind_End) && (token.line == line)))
            {
                token = Lexer_next((&lexer));
            }
            continue;
        }
        Maybe_Type type = C_macro_type((&lexer), (&token), line);
        if ((type.kind == MaybeKind_Some))
        {
            Decl decl = (Decl){ .kind = DeclKind_Var, .name = name.text, .type = Mem_Box_Type(type.value), };
            CReader_add(self, decl);
        }
    }
}

Transpiler Transpiler_new(Ptr_Decl decls, int decls_len)
{
    return (Transpiler){ .eval = Eval_new(decls, decls_len, decls_len), };
}

String Transpiler_run(Transpiler* self)
{
    Buf c = (Buf){ 0 };
    int i = 0;
    while ((i < self->eval.decls_len))
    {
        Transpiler_decl(self, (&self->eval.decls.data[i]));
        i = (i + 1);
    }
    i = 0;
    while ((i < self->insts_len))
    {
        Inst inst = self->insts.data[i];
        Transpiler_func(self, inst.decl, inst.args, inst.args_len);
        i = (i + 1);
    }
    i = 0;
    while ((i < self->pending_len))
    {
        Transpiler_ensure(self, self->pending.data[i]);
        i = (i + 1);
    }
    Buf_add((&c), "#define _GNU_SOURCE\n");
    Buf_add((&c), "#include <ctype.h>\n");
    Buf_add((&c), "#include <dirent.h>\n");
    Buf_add((&c), "#include <stdio.h>\n");
    Buf_add((&c), "#include <stdlib.h>\n");
    Buf_add((&c), "#include <string.h>\n");
    Buf_add_str((&c), Buf_text(self->includes));
    Buf_add((&c), "\n");
    Buf_add_str((&c), Buf_text(self->types));
    Buf_add((&c), "\n");
    Buf_add_str((&c), Buf_text(self->structs));
    Buf_add_str((&c), Buf_text(self->protos));
    Buf_add((&c), "\n");
    Buf_add_str((&c), Buf_text(self->bodies));
    return Buf_text(c);
}

void Type_mangle(Type self, Buf* out)
{
    int i = 0;
    Buf_add_str(out, self.name);
    while ((i < self.args_len))
    {
        Buf_add(out, "_");
        Type_mangle(self.args.data[i], out);
        i = (i + 1);
    }
    i = 0;
    while ((i < self.is_ptr))
    {
        Buf_add(out, "p");
        i = (i + 1);
    }
}

void Transpiler_func_name(Buf* out, Decl* decl, Ptr_Type args, int args_len)
{
    int i = 0;
    while ((i < decl->path_len))
    {
        if ((i > 0))
        {
            Buf_add(out, "_");
        }
        Buf_add_str(out, decl->path.data[i]);
        i = (i + 1);
    }
    i = 0;
    while ((i < args_len))
    {
        Buf_add(out, "_");
        Type_mangle(args.data[i], out);
        i = (i + 1);
    }
}

int Transpiler_is_done(Transpiler* self, String name)
{
    int i = 0;
    while ((i < self->done_len))
    {
        if (String_eq(self->done.data[i], name))
        {
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

void Transpiler_ctype(Transpiler* self, Type type)
{
    Type base = type;
    int index = Eval_find((&self->eval), DeclKind_Struct, type.name);
    int i = 0;
    base.is_ptr = 0;
    if (((index >= 0) && self->eval.decls.data[index].is_c))
    {
        Buf_add_str(self->out, self->eval.decls.data[index].c_name);
    }
    else
    {
        if (((index >= 0) && (type.is_ptr > 0)))
        {
            Transpiler_declare(self, base);
        }
        else if ((index >= 0))
        {
            Transpiler_ensure(self, base);
        }
        Type_mangle(base, self->out);
    }
    while ((i < type.is_ptr))
    {
        Buf_add(self->out, "*");
        i = (i + 1);
    }
}

void Transpiler_type(Transpiler* self, Type type)
{
    Maybe_Type resolved = Eval_resolve((&self->eval), type);
    if ((resolved.kind == MaybeKind_None))
    {
        Buf_add_str(self->out, type.name);
        return;
    }
    Transpiler_ctype(self, resolved.value);
}

void Transpiler_declare(Transpiler* self, Type type)
{
    Buf name = (Buf){ 0 };
    Type_mangle(type, (&name));
    if (has_name(self->typedefs, self->typedefs_len, Buf_text(name)))
    {
        return;
    }
    Mem_Push_String((&self->typedefs), (&self->typedefs_len), Buf_text(name));
    Mem_Push_Type((&self->pending), (&self->pending_len), type);
    Buf_add((&self->types), "typedef struct ");
    Buf_add_str((&self->types), Buf_text(name));
    Buf_add((&self->types), " ");
    Buf_add_str((&self->types), Buf_text(name));
    Buf_add((&self->types), ";\n");
}

void Transpiler_ensure(Transpiler* self, Type type)
{
    Buf name = (Buf){ 0 };
    Buf body = (Buf){ 0 };
    Buf* out = self->out;
    int index = Eval_find((&self->eval), DeclKind_Struct, type.name);
    int i = 0;
    Type_mangle(type, (&name));
    if (((index < 0) || Transpiler_is_done(self, Buf_text(name))))
    {
        return;
    }
    Transpiler_declare(self, type);
    Mem_Push_String((&self->done), (&self->done_len), Buf_text(name));
    Decl* decl = (&self->eval.decls.data[index]);
    self->out = (&body);
    Buf_add((&body), "struct ");
    Buf_add_str((&body), Buf_text(name));
    Buf_add((&body), "\n{\n");
    while ((i < decl->fields_len))
    {
        Field field = decl->fields.data[i];
        Maybe_Type field_type = Type_subst(field.type, decl->generics, decl->generics_len, type.args, type.args_len);
        Buf_add((&body), "    ");
        Transpiler_ctype(self, field_type.value);
        Buf_add((&body), " ");
        Buf_add_str((&body), field.name);
        Buf_add((&body), ";\n");
        i = (i + 1);
    }
    Buf_add((&body), "};\n\n");
    self->out = out;
    Buf_add_str((&self->structs), Buf_text(body));
}

void Transpiler_enum_decl(Transpiler* self, Decl* decl)
{
    Buf* out = (&self->types);
    int i = 0;
    Buf_add(out, "typedef enum\n{\n");
    while ((i < decl->names_len))
    {
        Buf_add(out, "    ");
        Buf_add_str(out, decl->name);
        Buf_add(out, "_");
        Buf_add_str(out, decl->names.data[i]);
        Buf_add(out, ",\n");
        i = (i + 1);
    }
    Buf_add(out, "} ");
    Buf_add_str(out, decl->name);
    Buf_add(out, ";\n\n");
}

void Transpiler_func(Transpiler* self, Decl* decl, Ptr_Type args, int args_len)
{
    Eval* eval = (&self->eval);
    int i = 0;
    eval->current = decl;
    eval->args = args;
    eval->args_len = args_len;
    eval->vars_len = 0;
    self->out = (&self->protos);
    Transpiler_signature(self, decl);
    Buf_add(self->out, ";\n");
    self->out = (&self->bodies);
    Transpiler_signature(self, decl);
    Buf_add(self->out, "\n");
    while ((i < decl->fields_len))
    {
        Maybe_Type type = Eval_resolve(eval, decl->fields.data[i].type);
        Eval_push_var(eval, type, decl->fields.data[i].name, decl->fields.data[i].line);
        i = (i + 1);
    }
    if ((decl->body.data->kind == ExprKind_Inline))
    {
        Buf_add(self->out, "{");
        Transpiler_raw(self, decl->body.data->text);
        Buf_add(self->out, "}");
    }
    else
    {
        Transpiler_block(self, decl->body.data);
    }
    Buf_add(self->out, "\n\n");
}

static void Transpiler_signature(Transpiler* self, Decl* decl)
{
    int i = 0;
    if (decl->is_static)
    {
        Buf_add(self->out, "static ");
    }
    if ((decl->type.data == 0))
    {
        Buf_add(self->out, "void");
    }
    else
    {
        Transpiler_type(self, decl->type.data[0]);
    }
    Buf_add(self->out, " ");
    Transpiler_func_name(self->out, decl, self->eval.args, self->eval.args_len);
    Buf_add(self->out, "(");
    if ((decl->fields_len == 0))
    {
        Buf_add(self->out, "void");
    }
    while ((i < decl->fields_len))
    {
        if ((i > 0))
        {
            Buf_add(self->out, ", ");
        }
        Transpiler_type(self, decl->fields.data[i].type);
        Buf_add(self->out, " ");
        Buf_add_str(self->out, decl->fields.data[i].name);
        i = (i + 1);
    }
    Buf_add(self->out, ")");
}

void Transpiler_request(Transpiler* self, Decl* decl, Ptr_Type args, int args_len)
{
    Buf name = (Buf){ 0 };
    Transpiler_func_name((&name), decl, args, args_len);
    if (Transpiler_is_done(self, Buf_text(name)))
    {
        return;
    }
    Inst inst = (Inst){ .decl = decl, .args = args, .args_len = args_len, };
    Mem_Push_String((&self->done), (&self->done_len), Buf_text(name));
    Mem_Push_Inst((&self->insts), (&self->insts_len), inst);
}

void Transpiler_raw(Transpiler* self, String code)
{
    int i = 0;
    while ((i < code.len))
    {
        int start = i;
        if ((!is_alpha(code.data[i])))
        {
            Buf_add_char(self->out, code.data[i]);
            i = (i + 1);
            continue;
        }
        while (((i < code.len) && (is_alpha(code.data[i]) || is_digit(code.data[i]))))
        {
            i = (i + 1);
        }
        String word = (String){ .data = (code.data + start), .len = (i - start), };
        Transpiler_word(self, word);
    }
}

static void Transpiler_word(Transpiler* self, String word)
{
    Decl* func = self->eval.current;
    int i = 0;
    while (((i < func->generics_len) && (i < self->eval.args_len)))
    {
        if (String_eq(func->generics.data[i], word))
        {
            Transpiler_ctype(self, self->eval.args.data[i]);
            return;
        }
        i = (i + 1);
    }
    Buf_add_str(self->out, word);
}

void Transpiler_stat(Transpiler* self, Stat* stat)
{
    Transpiler_newline(self);
    if ((stat->kind == StatKind_Expr))
    {
        Transpiler_expr_stat(self, stat->expr.data);
    }
    else if ((stat->kind == StatKind_Decl))
    {
        Transpiler_var(self, stat->decl.data);
    }
    else if ((stat->kind == StatKind_If))
    {
        Transpiler_if_stat(self, stat);
    }
    else if ((stat->kind == StatKind_While))
    {
        Buf_add(self->out, "while (");
        Transpiler_expr(self, stat->expr.data);
        Buf_add(self->out, ")");
        Transpiler_newline(self);
        Transpiler_block(self, stat->body.data);
    }
    else if ((stat->kind == StatKind_Return))
    {
        Transpiler_ret(self, stat);
    }
    else if ((stat->kind == StatKind_Yield))
    {
        Transpiler_expr(self, stat->expr.data);
        Buf_add(self->out, ";");
    }
    else if ((stat->kind == StatKind_Break))
    {
        Buf_add(self->out, "break;");
    }
    else if ((stat->kind == StatKind_Continue))
    {
        Buf_add(self->out, "continue;");
    }
}

static void Transpiler_expr_stat(Transpiler* self, Expr* expr)
{
    if ((expr->kind == ExprKind_Block))
    {
        Transpiler_block(self, expr);
    }
    else if ((expr->kind == ExprKind_Inline))
    {
        Buf_add(self->out, "{");
        Transpiler_raw(self, expr->text);
        Buf_add(self->out, "}");
    }
    else
    {
        Transpiler_expr(self, expr);
        Buf_add(self->out, ";");
    }
}

static void Transpiler_ret(Transpiler* self, Stat* stat)
{
    Buf_add(self->out, "return");
    if ((stat->expr.data != 0))
    {
        Buf_add(self->out, " ");
        Transpiler_expr(self, stat->expr.data);
    }
    Buf_add(self->out, ";");
}

static void Transpiler_newline(Transpiler* self)
{
    int i = 0;
    Buf_add(self->out, "\n");
    while ((i < self->indent))
    {
        Buf_add(self->out, "    ");
        i = (i + 1);
    }
}

void Transpiler_block(Transpiler* self, Expr* expr)
{
    int vars_len = self->eval.vars_len;
    int i = 0;
    Buf_add(self->out, "{");
    self->indent = (self->indent + 1);
    while ((i < expr->stats_len))
    {
        Transpiler_stat(self, (&expr->stats.data[i]));
        i = (i + 1);
    }
    self->indent = (self->indent - 1);
    Transpiler_newline(self);
    Buf_add(self->out, "}");
    self->eval.vars_len = vars_len;
}

static void Transpiler_var(Transpiler* self, Decl* decl)
{
    Transpiler_type(self, decl->type.data[0]);
    Buf_add(self->out, " ");
    Buf_add_str(self->out, decl->name);
    if ((decl->body.data != 0))
    {
        Buf_add(self->out, " = ");
        Transpiler_expr(self, decl->body.data);
    }
    Buf_add(self->out, ";");
    Eval_var((&self->eval), decl);
}

static void Transpiler_if_stat(Transpiler* self, Stat* stat)
{
    Buf_add(self->out, "if (");
    Transpiler_expr(self, stat->expr.data);
    Buf_add(self->out, ")");
    Transpiler_newline(self);
    Transpiler_block(self, stat->body.data);
    if ((stat->other.data == 0))
    {
        return;
    }
    Transpiler_newline(self);
    Buf_add(self->out, "else");
    if ((stat->other.data->kind == StatKind_If))
    {
        Buf_add(self->out, " ");
        Transpiler_if_stat(self, stat->other.data);
    }
    else
    {
        Transpiler_newline(self);
        Transpiler_block(self, stat->other.data->expr.data);
    }
}

void Transpiler_expr(Transpiler* self, Expr* expr)
{
    if (((((expr->kind == ExprKind_IntLit) || (expr->kind == ExprKind_FloatLit)) || (expr->kind == ExprKind_CharLit)) || (expr->kind == ExprKind_StringLit)))
    {
        Buf_add_str(self->out, expr->text);
    }
    else if ((expr->kind == ExprKind_BoolLit))
    {
        Transpiler_bool_lit(self, expr);
    }
    else if ((expr->kind == ExprKind_Path))
    {
        Transpiler_path(self, expr);
    }
    else if ((expr->kind == ExprKind_Unary))
    {
        Buf_add(self->out, "(");
        Buf_add_str(self->out, expr->text);
        Transpiler_expr(self, expr->lhs.data);
        Buf_add(self->out, ")");
    }
    else if ((expr->kind == ExprKind_Binary))
    {
        Transpiler_binary(self, expr);
    }
    else if ((expr->kind == ExprKind_Assign))
    {
        Transpiler_expr(self, expr->lhs.data);
        Buf_add(self->out, " = ");
        Transpiler_expr(self, expr->rhs.data);
    }
    else if ((expr->kind == ExprKind_Call))
    {
        Transpiler_call(self, expr);
    }
    else if ((expr->kind == ExprKind_Index))
    {
        Transpiler_expr(self, expr->lhs.data);
        Buf_add(self->out, "[");
        Transpiler_expr(self, expr->rhs.data);
        Buf_add(self->out, "]");
    }
    else if ((expr->kind == ExprKind_Member))
    {
        Transpiler_member(self, expr);
    }
    else if ((expr->kind == ExprKind_StructLit))
    {
        Transpiler_struct_lit(self, expr);
    }
    else if ((expr->kind == ExprKind_Block))
    {
        Buf_add(self->out, "(");
        Transpiler_block(self, expr);
        Buf_add(self->out, ")");
    }
    else if ((expr->kind == ExprKind_Inline))
    {
        Buf_add(self->out, "({");
        Transpiler_raw(self, expr->text);
        Buf_add(self->out, "})");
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

static void Transpiler_binary(Transpiler* self, Expr* expr)
{
    Buf_add(self->out, "(");
    Transpiler_expr(self, expr->lhs.data);
    Buf_add(self->out, " ");
    Buf_add_str(self->out, expr->text);
    Buf_add(self->out, " ");
    Transpiler_expr(self, expr->rhs.data);
    Buf_add(self->out, ")");
}

static void Transpiler_call(Transpiler* self, Expr* expr)
{
    int i = 0;
    Transpiler_expr(self, expr->lhs.data);
    Buf_add(self->out, "(");
    while ((i < expr->args_len))
    {
        if ((i > 0))
        {
            Buf_add(self->out, ", ");
        }
        Transpiler_expr(self, (&expr->args.data[i]));
        i = (i + 1);
    }
    Buf_add(self->out, ")");
}

void Transpiler_path(Transpiler* self, Expr* expr)
{
    String last = expr->path.data[(expr->path_len - 1)];
    int index = Eval_find_func((&self->eval), expr->path, expr->path_len);
    if (((expr->path_len == 1) && (Eval_find_var((&self->eval), last) >= 0)))
    {
        Buf_add_str(self->out, last);
    }
    else if (((expr->path_len == 2) && Eval_is_enum_member((&self->eval), expr->path.data[0], last)))
    {
        Buf_add_str(self->out, expr->path.data[0]);
        Buf_add(self->out, "_");
        Buf_add_str(self->out, last);
    }
    else if ((index >= 0))
    {
        Transpiler_func_ref(self, expr, (&self->eval.decls.data[index]));
    }
    else
    {
        Buf_add_str(self->out, last);
    }
}

static void Transpiler_func_ref(Transpiler* self, Expr* expr, Decl* decl)
{
    Ptr_Type args = (Ptr_Type){ 0 };
    int args_len = 0;
    int i = 0;
    while ((i < expr->types_len))
    {
        Maybe_Type arg = Eval_resolve((&self->eval), expr->types.data[i]);
        Mem_Push_Type((&args), (&args_len), arg.value);
        i = (i + 1);
    }
    if ((decl->generics_len > 0))
    {
        Transpiler_request(self, decl, args, args_len);
    }
    Transpiler_func_name(self->out, decl, args, args_len);
}

void Transpiler_member(Transpiler* self, Expr* expr)
{
    Maybe_Type owner = Eval_expr((&self->eval), expr->lhs.data);
    Transpiler_expr(self, expr->lhs.data);
    if (((owner.kind == MaybeKind_Some) && (owner.value.is_ptr > 0)))
    {
        Buf_add(self->out, "->");
    }
    else
    {
        Buf_add(self->out, ".");
    }
    Buf_add_str(self->out, expr->text);
}

void Transpiler_struct_lit(Transpiler* self, Expr* expr)
{
    int i = 0;
    Buf_add(self->out, "(");
    Transpiler_type(self, expr->types.data[0]);
    Buf_add(self->out, "){ ");
    if ((expr->fields_len == 0))
    {
        Buf_add(self->out, "0 ");
    }
    while ((i < expr->fields_len))
    {
        Buf_add(self->out, ".");
        Buf_add_str(self->out, expr->fields.data[i].name);
        Buf_add(self->out, " = ");
        Transpiler_expr(self, expr->fields.data[i].value.data);
        Buf_add(self->out, ", ");
        i = (i + 1);
    }
    Buf_add(self->out, "}");
}

static void Transpiler_include(Transpiler* self, Decl* decl)
{
    if (Transpiler_is_done(self, decl->name))
    {
        return;
    }
    Mem_Push_String((&self->done), (&self->done_len), decl->name);
    Buf_add((&self->includes), "#include ");
    Buf_add_str((&self->includes), decl->name);
    Buf_add((&self->includes), "\n");
}

static void Transpiler_decl(Transpiler* self, Decl* decl)
{
    if (decl->is_c)
    {
        return;
    }
    if ((((decl->kind == DeclKind_Include) && (decl->path_len == 0)) && String_starts(decl->name, "<")))
    {
        Transpiler_include(self, decl);
    }
    else if ((decl->kind == DeclKind_Enum))
    {
        Transpiler_enum_decl(self, decl);
    }
    else if (((decl->kind == DeclKind_Struct) && (decl->generics_len == 0)))
    {
        Type type = (Type){ .name = decl->name, };
        Transpiler_ensure(self, type);
    }
    else if (((decl->kind == DeclKind_Func) && (decl->generics_len == 0)))
    {
        Transpiler_func(self, decl, (Ptr_Type){ 0 }, 0);
    }
    else if ((decl->kind == DeclKind_Inline))
    {
        Buf_add_str((&self->types), decl->code);
        Buf_add((&self->types), "\n");
    }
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

void Mem_Push_CToken(Ptr_CToken* list, int* len, CToken value)
{
    list->data = realloc(list->data, sizeof(CToken) * (*len + 1));
    list->data[(*len)++] = value;
}

void Mem_Push_Inst(Ptr_Inst* list, int* len, Inst value)
{
    list->data = realloc(list->data, sizeof(Inst) * (*len + 1));
    list->data[(*len)++] = value;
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

