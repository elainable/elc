#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <dirent.h>
#include <ctype.h>

typedef struct Server Server;
#ifndef ELC_TYPEDEF_Dynarr_Doc
#define ELC_TYPEDEF_Dynarr_Doc
typedef struct Dynarr_Doc Dynarr_Doc;
#endif
typedef struct Doc Doc;
typedef struct String String;
typedef enum
{
    MaybeKind_Just,
    MaybeKind_Nothing,
} MaybeKind;

typedef struct Buf Buf;
typedef struct Use Use;
typedef struct Unit Unit;
#ifndef ELC_TYPEDEF_Dynarr_Decl
#define ELC_TYPEDEF_Dynarr_Decl
typedef struct Dynarr_Decl Dynarr_Decl;
#endif
typedef struct Decl Decl;
typedef struct Names Names;
#ifndef ELC_TYPEDEF_Ptr_int
#define ELC_TYPEDEF_Ptr_int
typedef struct Ptr_int Ptr_int;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
typedef struct Diag Diag;
#ifndef ELC_TYPEDEF_Dynarr_charp
#define ELC_TYPEDEF_Dynarr_charp
typedef struct Dynarr_charp Dynarr_charp;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Use
#define ELC_TYPEDEF_Dynarr_Use
typedef struct Dynarr_Use Dynarr_Use;
#endif
typedef struct Eval Eval;
#ifndef ELC_TYPEDEF_Dynarr_Var
#define ELC_TYPEDEF_Dynarr_Var
typedef struct Dynarr_Var Dynarr_Var;
#endif
typedef struct Var Var;
#ifndef ELC_TYPEDEF_Dynarr_Type
#define ELC_TYPEDEF_Dynarr_Type
typedef struct Dynarr_Type Dynarr_Type;
#endif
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
    DeclKind_Alias,
    DeclKind_Macro,
} DeclKind;

typedef struct Attr Attr;
#ifndef ELC_TYPEDEF_Dynarr_String
#define ELC_TYPEDEF_Dynarr_String
typedef struct Dynarr_String Dynarr_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Expr
#define ELC_TYPEDEF_Dynarr_Expr
typedef struct Dynarr_Expr Dynarr_Expr;
#endif
typedef struct Expr Expr;
typedef struct Field Field;
#ifndef ELC_TYPEDEF_Dynarr_Attr
#define ELC_TYPEDEF_Dynarr_Attr
typedef struct Dynarr_Attr Dynarr_Attr;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Field
#define ELC_TYPEDEF_Dynarr_Field
typedef struct Dynarr_Field Dynarr_Field;
#endif
#ifndef ELC_TYPEDEF_Ptr_Type
#define ELC_TYPEDEF_Ptr_Type
typedef struct Ptr_Type Ptr_Type;
#endif
#ifndef ELC_TYPEDEF_Ptr_Expr
#define ELC_TYPEDEF_Ptr_Expr
typedef struct Ptr_Expr Ptr_Expr;
#endif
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
    ExprKind_Cond,
    ExprKind_Postfix,
} ExprKind;

typedef struct FieldInit FieldInit;
#ifndef ELC_TYPEDEF_Dynarr_FieldInit
#define ELC_TYPEDEF_Dynarr_FieldInit
typedef struct Dynarr_FieldInit Dynarr_FieldInit;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Stat
#define ELC_TYPEDEF_Dynarr_Stat
typedef struct Dynarr_Stat Dynarr_Stat;
#endif
typedef struct Stat Stat;
typedef enum
{
    StatKind_Expr,
    StatKind_Decl,
    StatKind_If,
    StatKind_While,
    StatKind_Break,
    StatKind_Continue,
    StatKind_Return,
    StatKind_For,
    StatKind_Switch,
    StatKind_Case,
    StatKind_Default,
} StatKind;

#ifndef ELC_TYPEDEF_Ptr_Decl
#define ELC_TYPEDEF_Ptr_Decl
typedef struct Ptr_Decl Ptr_Decl;
#endif
#ifndef ELC_TYPEDEF_Ptr_Stat
#define ELC_TYPEDEF_Ptr_Stat
typedef struct Ptr_Stat Ptr_Stat;
#endif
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

#ifndef ELC_TYPEDEF_Maybe_Type
#define ELC_TYPEDEF_Maybe_Type
typedef struct Maybe_Type Maybe_Type;
#endif
#ifndef ELC_TYPEDEF_Maybe_String
#define ELC_TYPEDEF_Maybe_String
typedef struct Maybe_String Maybe_String;
#endif
#ifndef ELC_TYPEDEF_Maybe_Unit
#define ELC_TYPEDEF_Maybe_Unit
typedef struct Maybe_Unit Maybe_Unit;
#endif
typedef struct Spot Spot;

#ifndef ELC_STRUCT_Dynarr_Doc
#define ELC_STRUCT_Dynarr_Doc
struct Dynarr_Doc
{
    Doc* data;
    int length;
    int capacity;
};
#endif

struct Server
{
    Dynarr_Doc docs;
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

struct Use
{
    char* from;
    char* to;
};

#ifndef ELC_STRUCT_Dynarr_Decl
#define ELC_STRUCT_Dynarr_Decl
struct Dynarr_Decl
{
    Decl* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Ptr_int
#define ELC_STRUCT_Ptr_int
struct Ptr_int
{
    int* data;
};
#endif

struct Names
{
    Ptr_int heads;
    Ptr_int next;
    int size;
};

#ifndef ELC_STRUCT_Dynarr_Diag
#define ELC_STRUCT_Dynarr_Diag
struct Dynarr_Diag
{
    Diag* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Dynarr_charp
#define ELC_STRUCT_Dynarr_charp
struct Dynarr_charp
{
    char** data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Use
#define ELC_STRUCT_Dynarr_Use
struct Dynarr_Use
{
    Use* data;
    int length;
    int capacity;
};
#endif

struct Unit
{
    Dynarr_Decl decls;
    Names names;
    int main_len;
    Dynarr_Diag diags;
    Dynarr_charp seen;
    Dynarr_charp texts;
    Dynarr_charp units;
    char* unit;
    Dynarr_Use uses;
    char* lib;
    int parsed;
};

#ifndef ELC_STRUCT_Dynarr_Var
#define ELC_STRUCT_Dynarr_Var
struct Dynarr_Var
{
    Var* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Type
#define ELC_STRUCT_Dynarr_Type
struct Dynarr_Type
{
    Type* data;
    int length;
    int capacity;
};
#endif

struct Eval
{
    Dynarr_Decl decls;
    Names names;
    int has_c;
    Dynarr_Var vars;
    Decl* current;
    char* file;
    Dynarr_Type args;
    int check_len;
    Dynarr_Diag diags;
    int stop_line;
    Dynarr_Var seen;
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
    Dynarr_Diag diags;
    Dynarr_Decl inner;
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

struct Type
{
    String name;
    Dynarr_Type args;
    int is_ptr;
};

#ifndef ELC_STRUCT_Dynarr_String
#define ELC_STRUCT_Dynarr_String
struct Dynarr_String
{
    String* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Expr
#define ELC_STRUCT_Dynarr_Expr
struct Dynarr_Expr
{
    Expr* data;
    int length;
    int capacity;
};
#endif

struct Attr
{
    Dynarr_String path;
    Dynarr_Expr args;
};

struct Field
{
    Type type;
    String name;
    int line;
    int is_anon;
};

#ifndef ELC_STRUCT_Dynarr_Attr
#define ELC_STRUCT_Dynarr_Attr
struct Dynarr_Attr
{
    Attr* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Field
#define ELC_STRUCT_Dynarr_Field
struct Dynarr_Field
{
    Field* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Ptr_Type
#define ELC_STRUCT_Ptr_Type
struct Ptr_Type
{
    Type* data;
};
#endif

#ifndef ELC_STRUCT_Ptr_Expr
#define ELC_STRUCT_Ptr_Expr
struct Ptr_Expr
{
    Expr* data;
};
#endif

struct Decl
{
    DeclKind kind;
    int line;
    char* file;
    char* unit;
    int is_static;
    Dynarr_Attr attrs;
    String name;
    String code;
    int is_union;
    int has_params;
    int is_variadic;
    Dynarr_String path;
    Dynarr_String names;
    Dynarr_String generics;
    Dynarr_Field fields;
    Ptr_Type type;
    Ptr_Expr body;
};

struct FieldInit
{
    String name;
    Ptr_Expr value;
};

#ifndef ELC_STRUCT_Dynarr_FieldInit
#define ELC_STRUCT_Dynarr_FieldInit
struct Dynarr_FieldInit
{
    FieldInit* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Stat
#define ELC_STRUCT_Dynarr_Stat
struct Dynarr_Stat
{
    Stat* data;
    int length;
    int capacity;
};
#endif

struct Expr
{
    ExprKind kind;
    int line;
    String span;
    String text;
    Ptr_Expr lhs;
    Ptr_Expr rhs;
    Ptr_Expr other;
    Dynarr_String path;
    Dynarr_Type types;
    Dynarr_Expr args;
    Dynarr_FieldInit fields;
    Dynarr_Stat stats;
};

#ifndef ELC_STRUCT_Ptr_Decl
#define ELC_STRUCT_Ptr_Decl
struct Ptr_Decl
{
    Decl* data;
};
#endif

#ifndef ELC_STRUCT_Ptr_Stat
#define ELC_STRUCT_Ptr_Stat
struct Ptr_Stat
{
    Stat* data;
};
#endif

struct Stat
{
    StatKind kind;
    int line;
    Ptr_Expr expr;
    Ptr_Decl decl;
    Ptr_Expr body;
    Ptr_Stat init;
    Ptr_Expr step;
    Ptr_Stat other;
};

#ifndef ELC_STRUCT_Maybe_Type
#define ELC_STRUCT_Maybe_Type
struct Maybe_Type
{
    MaybeKind kind;
    Type value;
};
#endif

struct Var
{
    Maybe_Type type;
    String name;
    int line;
};

#ifndef ELC_STRUCT_Maybe_String
#define ELC_STRUCT_Maybe_String
struct Maybe_String
{
    MaybeKind kind;
    String value;
};
#endif

#ifndef ELC_STRUCT_Maybe_Unit
#define ELC_STRUCT_Maybe_Unit
struct Maybe_Unit
{
    MaybeKind kind;
    Unit value;
};
#endif

struct Doc
{
    String uri;
    char* path;
    char* text;
    Maybe_Unit unit;
};

struct Spot
{
    char* file;
    int line;
    int is_var;
};

int main(void);
String String_from_c_string(char* text);
int String_is(String self, char* text);
int String_eq(String self, String other);
String String_head(String self, int n);
int String_starts(String self, String head);
int String_ends(String self, char* tail);
int String_has(String self, char c);
void Buf_add_char(Buf* self, char c);
void Buf_add_str(Buf* self, String text);
void Buf_add(Buf* self, char* text);
void Buf_add_int(Buf* self, int value);
String Buf_text(Buf self);
void Buf_add_json(Buf* self, String text);
char* File_read(char* path);
int File_write(char* path, String text);
char* Path_dir(char* path);
char* Path_base(char* path);
char* Path_join(char* dir, String name);
char* Path_real(char* path);
int Path_same(char* path, char* other);
char* Path_from_uri(char* uri);
char* Path_entry(char* dir, char* ext, int index);
char* Unit_text(Unit* self, char* path);
Unit Unit_check(char* path, char* text);
Parser Parser_new(char* src);
void Parser_file(Parser* self, Dynarr_Decl* decls);
String Diag_message(Diag self);
int Diag_where(char* text, char* at, int* line, int* column);
int Diag_column(Diag self, char* text);
Lexer Lexer_new(char* src);
void Lexer_stop(Lexer* self);
void Lexer_fail(Lexer* self, char* msg);
String Lexer_raw(Lexer* self);
String Lexer_rest(Lexer* self, Token after);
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
void Parser_names(Parser* self, Dynarr_String* list);
Expr Parser_expr(Parser* self);
Expr Parser_inline_c(Parser* self);
Stat Parser_stat(Parser* self);
Expr Parser_block(Parser* self);
Decl Parser_decl(Parser* self);
Eval Eval_new(Dynarr_Decl decls, int check_len, Names names);
int Eval_run(Eval* self);
void Eval_error(Eval* self, int line, String span, char* msg, String name);
void Eval_mismatch(Eval* self, int line, String span, Type want, Type got);
void Eval_check(Eval* self, int line, String span, Maybe_Type want, Maybe_Type got);
Type Type_named(char* name);
int Type_is_number(Type self);
int Type_is_void_ptr(Type self);
int Type_same(Type self, Type other);
void Type_add_text(Type self, Buf* out);
String Type_text(Type self);
Maybe_Type Type_subst(Type self, Dynarr_String names, Dynarr_Type args);
Maybe_Type Type_erase(Type self, Dynarr_String names);
Maybe_Type Eval_resolve(Eval* self, Type type);
void Eval_type_ok(Eval* self, Type type, int line);
Type Eval_unalias(Eval* self, Type type);
Maybe_Type Eval_unalias_maybe(Eval* self, Maybe_Type type);
Names Names_new(Dynarr_Decl decls);
int Names_first(Names self, String name);
int Names_after(Names self, int index);
int Eval_find(Eval* self, DeclKind kind, String name);
int Eval_find_func(Eval* self, Dynarr_String path);
int Eval_is_enum_member(Eval* self, String name, String member);
String Inline_value(String code);
void Eval_inline_value(Eval* self, Expr* expr);
void Eval_push_var(Eval* self, Maybe_Type type, String name, int line);
int Eval_find_var(Eval* self, String name);
void Eval_snapshot(Eval* self, int line);
Maybe_Type Eval_expr(Eval* self, Expr* expr);
Maybe_Type Eval_field_type(Eval* self, Type owner, String name, int line);
int Eval_anon_of(Eval* self, Decl* decl, String name);
Maybe_Type Eval_block(Eval* self, Expr* expr);
Maybe_Type Eval_stat(Eval* self, Stat* stat);
void Eval_struct_decl(Eval* self, Decl* decl);
void Eval_func(Eval* self, Decl* decl);
char* Unit_lower(String name);
void Unit_load(Unit* self, char* path, char* text, int is_main);
int Unit_open(Unit* self, char* path);
Dynarr_charp Unit_names(Unit* self);
Dynarr_charp Unit_deps(Unit* self, char* unit);
char* Io_read(void);
void Io_send(Buf* body);
Maybe_String Json_get(char* json, char* key);
char* Json_text(String raw);
void Publish_diags(Doc* doc, Dynarr_Diag diags);
String Text_line(char* text, int line);
int Text_int(String raw);
int Text_is_word(char c);
String Text_drop_word(String self);
int Text_word_start(String self, int column);
int Text_word_end(String self, int column);
String Text_chain(String self);
String Text_part(String self, int index);
Doc* Server_doc(Server* self, String uri);
Eval Look_eval(Doc* doc, int line);
int Look_var(Eval* eval, String name);
Maybe_Type Look_chain(Eval* eval, String chain);
Decl* Look_struct_of(Eval* eval, String chain);
Buf Complete_run(Doc* doc, int line, int column);
void Complete_files(Doc* doc, char* prefix, Buf* out);
void Complete_headers(Doc* doc, char* prefix, Buf* out);
char* Complete_lib_name(char* file);
void Complete_libs(Doc* doc, char* open, char* close, Buf* out);
void Complete_decls(Buf* out);
int Spot_same(Spot self, Spot other);
void Define_location(Buf* out, char* path, int line, int start, int end);
String Define_name(Doc* doc, int line, int column);
int Define_spot(Doc* doc, int line, int column, Spot* spot);
Buf Define_run(Doc* doc, int line, int column);
int Define_member(Eval* eval, String chain, String name, Spot* spot);
int Define_scoped(Eval* eval, String scope, String name, Spot* spot);
int Define_word(Eval* eval, Doc* doc, String name, Spot* spot);
Buf Hover_run(Doc* doc, int line, int column);
Buf Refs_run(Doc* doc, int line, int column);
Buf Symbols_run(Doc* doc);
Buf Signature_run(Doc* doc, int line, int column);
void Server_handle(Server* self, char* body);
static void Buf_grow(Buf* self, int n);
static char* Unit_lib(char* path);
static int is_alpha(char c);
static int is_digit(char c);
static int is_two(char* s);
static void Lexer_skip(Lexer* self);
static void Lexer_skip_quoted(Lexer* self);
static int Parser_is_number_word(String word);
static Expr Parser_ternary(Parser* self);
static int Parser_is_assign(Parser* self);
static int precedence(String op);
static Expr Parser_binary(Parser* self, int min);
static Expr Parser_unary(Parser* self);
static Expr Parser_postfix(Parser* self);
static Expr Parser_primary(Parser* self);
static Expr Parser_path(Parser* self);
static int Parser_is_struct_lit(Parser self);
static Expr Parser_struct_lit(Parser* self);
static void Parser_end(Parser* self);
static void Parser_cond(Parser* self, Stat* stat);
static Stat Parser_if_stat(Parser* self, Stat stat);
static Stat Parser_for_stat(Parser* self, Stat stat);
static int Parser_is_var(Parser self);
static Stat Parser_var(Parser* self, Stat stat);
static Field Parser_field(Parser* self);
static Decl Parser_struct_decl(Parser* self, Decl decl);
static int Parser_is_inner(Parser self);
static Field Parser_inner(Parser* self, Decl* owner);
static Decl Parser_typedef_decl(Parser* self, Decl decl);
static Decl Parser_enum_decl(Parser* self, Decl decl);
static Attr Parser_attr(Parser* self);
static Decl Parser_directive(Parser* self, Decl decl);
static Decl Parser_include(Parser* self, Decl decl);
static Decl Parser_define(Parser* self, Decl decl);
static Decl Parser_func(Parser* self, Decl decl);
static void Eval_unique(Eval* self, Decl* decl, int index);
static int Eval_is_known(Eval* self, Type type);
static int is_number(String name);
static int Names_hash(String name, int size);
static String Names_key(Decl* decl);
static int has_name(Dynarr_String names, String name);
static int same_path(Dynarr_String path, Dynarr_String other);
static int Inline_has_statements(String code);
static void Eval_var(Eval* self, Decl* decl);
static int is_compare(String op);
static Maybe_Type Eval_unary(Eval* self, Expr* expr);
static Maybe_Type Eval_binary(Eval* self, Expr* expr);
static Maybe_Type Eval_cond(Eval* self, Expr* expr);
static Maybe_Type Eval_assign(Eval* self, Expr* expr);
static Maybe_Type Eval_path(Eval* self, Expr* expr);
static void Eval_args(Eval* self, Expr* expr, Decl* func);
static Maybe_Type Eval_macro_call(Eval* self, Expr* expr, Decl* macro);
static Maybe_Type Eval_call(Eval* self, Expr* expr);
static int Eval_has_field(Decl* decl, String name);
static Maybe_Type Eval_member(Eval* self, Expr* expr);
static Maybe_Type Eval_struct_lit(Eval* self, Expr* expr);
static Maybe_Type Eval_index(Eval* self, Expr* expr);
static void Eval_for_stat(Eval* self, Stat* stat);
static void Eval_ret(Eval* self, Stat* stat);
static char* Unit_header_name(Unit* self, String name);
static void Unit_open_or_tell(Unit* self, char* from, Decl* decl, char* path);
static void Unit_include(Unit* self, char* from, Decl* decl);
static char* Unit_module(Unit* self, char* from, Decl* decl);
static int Unit_has(Dynarr_charp list, char* name);
static char* Json_find(char* json, char* key, int* len);
static void Publish_position(Buf* out, int line, int column);
static void Publish_range(Buf* out, Diag diag, char* text);
static void Publish_diag(Buf* out, Diag diag, char* text);
static void Complete_open(Buf* out, String label, int kind);
static void Complete_item(Buf* out, String label, int kind);
static int Complete_directive(Doc* doc, String before, Buf* out);
static void Complete_items(Doc* doc, int line, String before, Buf* out);
static void Complete_members(Eval* eval, String chain, Buf* out);
static void Complete_fields(Decl* decl, Buf* out);
static void Complete_scoped(Eval* eval, String name, Buf* out);
static void Complete_list(Buf* out, char* words, int kind);
static void Complete_words(Eval* eval, Buf* out);
static void Complete_some_files(Doc* doc, char* prefix, char* suffix, int headers, Buf* out);
static void Complete_snippet(Buf* out, char* label, char* text);
static String Define_quoted(String text);
static int Define_directive(Doc* doc, int line, int column, Buf* out);
static int Define_find_type(Eval* eval, String name);
static int Define_find_space(Eval* eval, String name);
static char* Hover_source(Doc* doc, char* file);
static String Hover_trim(String self);
static void Hover_comments(char* text, int line, Buf* out);
static void Hover_code(char* text, int line, Buf* out);
static int Refs_comment(String text);
static int Refs_is_at(String text, int column, String name);
static void Refs_line(Doc* doc, int line, String name, Spot target, Buf* out);
static int Symbols_kind(Decl* decl);
static String Symbols_name(Decl* decl);
static void Symbols_item(Buf* out, Decl* decl, int kind);
static int Signature_open(String before, int* active);
static Dynarr_String Signature_path(String callee);
static void Signature_label(Decl* decl, Buf* label, Buf* params);
static void Server_respond(String id, char* result);
static void Server_changed(Server* self, char* body);
static Doc* Server_at(Server* self, char* body, int* line, int* column);
static void Server_complete(Server* self, char* body, String id);
static void Server_define(Server* self, char* body, String id);
static void Server_hover(Server* self, char* body, String id);
static void Server_refs(Server* self, char* body, String id);
static void Server_signature(Server* self, char* body, String id);
static void Server_symbols(Server* self, char* body, String id);
static void Dynarr_push_Decl(Dynarr_Decl* self, Decl value);
static void Dynarr_push_Diag(Dynarr_Diag* self, Diag value);
static void Dynarr_push_Type(Dynarr_Type* self, Type value);
static void Dynarr_push_String(Dynarr_String* self, String value);
static Ptr_Expr Mem_Box_Expr(Expr value);
static void Dynarr_push_Expr(Dynarr_Expr* self, Expr value);
static void Dynarr_push_FieldInit(Dynarr_FieldInit* self, FieldInit value);
static void Dynarr_push_Stat(Dynarr_Stat* self, Stat value);
static Ptr_Stat Mem_Box_Stat(Stat value);
static Ptr_Type Mem_Box_Type(Type value);
static Ptr_Decl Mem_Box_Decl(Decl value);
static void Dynarr_push_Attr(Dynarr_Attr* self, Attr value);
static void Dynarr_push_Field(Dynarr_Field* self, Field value);
static Maybe_Type Maybe_nothing_Type(void);
static Maybe_Type Maybe_just_Type(Type value);
static Ptr_int Mem_Alloc_int(int count);
static void Dynarr_push_Var(Dynarr_Var* self, Var value);
static void Dynarr_push_charp(Dynarr_charp* self, char* value);
static void Dynarr_push_Use(Dynarr_Use* self, Use value);
static Maybe_String Maybe_nothing_String(void);
static Maybe_String Maybe_just_String(String value);
static Maybe_Unit Maybe_nothing_Unit(void);
static void Dynarr_push_Doc(Dynarr_Doc* self, Doc value);
static Maybe_Unit Maybe_just_Unit(Unit value);
static Ptr_Expr Mem_Alloc_Expr(int count);
static Ptr_Stat Mem_Alloc_Stat(int count);
static Ptr_Type Mem_Alloc_Type(int count);
static Ptr_Decl Mem_Alloc_Decl(int count);

int main(void)
{
    Server server = (Server){ 0 };
    for (;;)
    {
        char* body = Io_read();
        if ((body == 0))
        {
            return 0;
        }
        Server_handle((&server), body);
    }
}

String String_from_c_string(char* text)
{
    return (String){ .data = text, .len = (strlen(text)), };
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

int String_starts(String self, String head)
{
    if ((self.len < head.len))
    {
        return 0;
    }
    return String_eq(String_head(self, head.len), head);
}

int String_ends(String self, char* tail)
{
    String end = String_from_c_string(tail);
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
    Buf_add_str(self, String_from_c_string(text));
}

void Buf_add_int(Buf* self, int value)
{
    char digits[32];

    snprintf(digits, sizeof(digits), "%d", value);
    Buf_add(self, digits);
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
    if (String_starts(name, String_from_c_string("./")))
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

static char* Unit_lib(char* path)
{
    char* env = (getenv("ELCL_PATH"));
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
    for (int i = 0; (i < self->seen.length); (i++))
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
    Unit unit = (Unit){ .lib = Unit_lib(path), };
    Unit_load((&unit), path, text, 1);
    unit.names = Names_new(unit.decls);
    if ((unit.diags.length > 0))
    {
        return unit;
    }
    Eval eval = Eval_new(unit.decls, unit.decls.length, unit.names);
    Eval_run((&eval));
    unit.diags = eval.diags;
    unit.diags.length = eval.diags.length;
    return unit;
}

Parser Parser_new(char* src)
{
    Parser parser = (Parser){ .lexer = Lexer_new(src), };
    parser.token = Lexer_next((&parser.lexer));
    return parser;
}

void Parser_file(Parser* self, Dynarr_Decl* decls)
{
    while ((self->token.kind != TokenKind_End))
    {
        Dynarr_push_Decl(decls, Parser_decl(self));
        for (int i = 0; (i < self->inner.length); (i++))
        {
            Dynarr_push_Decl(decls, self->inner.data[i]);
        }
        self->inner.length = 0;
    }
    if ((self->lexer.error != 0))
    {
        self->diags.length = 0;
        Diag diag = (Diag){ .line = self->lexer.error_line, .span = (String){ .data = self->lexer.error_at, .len = 1, }, .msg = self->lexer.error, };
        Dynarr_push_Diag((&self->diags), diag);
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
    const char *ops[] = { "::", "->", "==", "!=", "<=", ">=", "&&", "||",
                          "++", "--", "+=", "-=", "*=", "/=", "%=" };
    for (int i = 0; i < 15; i++)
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
    for (;;)
    {
        char* s = (self->src + self->pos);
        if ((s[0] == '\n'))
        {
            (self->line++);
        }
        if (((((s[0] == ' ') || (s[0] == '\t')) || (s[0] == '\r')) || (s[0] == '\n')))
        {
            (self->pos++);
        }
        else if (((s[0] == '/') && (s[1] == '/')))
        {
            while (((self->src[self->pos] != '\n') && (self->src[self->pos] != 0)))
            {
                (self->pos++);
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
            return String_from_c_string("");
        }
        if (((c == '"') || (c == '\'')))
        {
            Lexer_skip_quoted(self);
            continue;
        }
        if ((c == '{'))
        {
            (depth++);
        }
        if ((c == '}'))
        {
            (depth--);
        }
        if ((c == '\n'))
        {
            (self->line++);
        }
        (self->pos++);
    }
    return (String){ .data = (self->src + start), .len = ((self->pos - 1) - start), };
}

static void Lexer_skip_quoted(Lexer* self)
{
    char quote = self->src[self->pos];
    (self->pos++);
    while (((self->src[self->pos] != quote) && (self->src[self->pos] != 0)))
    {
        if ((self->src[self->pos] == '\\'))
        {
            (self->pos++);
        }
        (self->pos++);
    }
    if ((self->src[self->pos] == quote))
    {
        (self->pos++);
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
            (len++);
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
            (len++);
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
                (len++);
            }
            (len++);
        }
        (len++);
    }
    else if (is_two(s))
    {
        len = 2;
    }
    self->pos += len;
    return (Token){ .kind = kind, .text = (String){ .data = s, .len = len, }, .line = self->line, };
}

void Parser_fail(Parser* self, char* expected)
{
    if ((self->diags.length == 0))
    {
        Diag diag = (Diag){ .line = self->token.line, .span = self->token.text, .msg = "expected", .name = String_from_c_string(expected), .join = "but found", .other = self->token.text, };
        Dynarr_push_Diag((&self->diags), diag);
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

static int Parser_is_number_word(String word)
{
    return (((((((String_is(word, "unsigned") || String_is(word, "signed")) || String_is(word, "short")) || String_is(word, "long")) || String_is(word, "int")) || String_is(word, "char")) || String_is(word, "float")) || String_is(word, "double"));
}

Type Parser_type(Parser* self)
{
    char* start = self->token.text.data;
    Type type = (Type){ .name = Parser_ident(self), };
    if (((String_is(type.name, "struct") || String_is(type.name, "union")) || String_is(type.name, "enum")))
    {
        Parser_ident(self);
        type.name = Parser_span(self, start);
    }
    int numeric = Parser_is_number_word(type.name);
    while (((numeric && (self->token.kind == TokenKind_Ident)) && Parser_is_number_word(self->token.text)))
    {
        Parser_advance(self);
        type.name = Parser_span(self, start);
    }
    if (Parser_eat(self, "<"))
    {
        while (Parser_until(self, ">"))
        {
            Dynarr_push_Type((&type.args), Parser_type(self));
            Parser_eat(self, ",");
        }
    }
    while (Parser_eat(self, "*"))
    {
        (type.is_ptr++);
    }
    return type;
}

void Parser_names(Parser* self, Dynarr_String* list)
{
    if ((!Parser_eat(self, "<")))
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
    if ((!Parser_is(self, "?")))
    {
        return cond;
    }
    int line = Parser_advance(self).line;
    Expr expr = (Expr){ .kind = ExprKind_Cond, .line = line, .lhs = Mem_Box_Expr(cond), .rhs = Mem_Box_Expr(Parser_expr(self)), };
    Parser_expect(self, ":");
    expr.other = Mem_Box_Expr(Parser_ternary(self));
    expr.span = Parser_span(self, cond.span.data);
    return expr;
}

static int Parser_is_assign(Parser* self)
{
    return (((((Parser_is(self, "=") || Parser_is(self, "+=")) || Parser_is(self, "-=")) || Parser_is(self, "*=")) || Parser_is(self, "/=")) || Parser_is(self, "%="));
}

Expr Parser_expr(Parser* self)
{
    Expr lhs = Parser_ternary(self);
    if ((!Parser_is_assign(self)))
    {
        return lhs;
    }
    Token op = Parser_advance(self);
    Expr expr = (Expr){ .kind = ExprKind_Assign, .line = op.line, .text = op.text, .lhs = Mem_Box_Expr(lhs), .rhs = Mem_Box_Expr(Parser_expr(self)), };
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
    if (((((((!Parser_is(self, "-")) && (!Parser_is(self, "!"))) && (!Parser_is(self, "*"))) && (!Parser_is(self, "&"))) && (!Parser_is(self, "++"))) && (!Parser_is(self, "--"))))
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
    for (;;)
    {
        Expr next = (Expr){ .line = self->token.line, .lhs = Mem_Box_Expr(expr), };
        if (Parser_eat(self, "("))
        {
            next.kind = ExprKind_Call;
            while (Parser_until(self, ")"))
            {
                Dynarr_push_Expr((&next.args), Parser_expr(self));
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
        else if ((Parser_is(self, "++") || Parser_is(self, "--")))
        {
            next.kind = ExprKind_Postfix;
            next.text = Parser_advance(self).text;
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
    Dynarr_push_String((&expr.path), Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        if ((!Parser_eat(self, "<")))
        {
            Dynarr_push_String((&expr.path), Parser_ident(self));
            continue;
        }
        while (Parser_until(self, ">"))
        {
            Dynarr_push_Type((&expr.types), Parser_type(self));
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
            (depth++);
        }
        if (Parser_is((&self), ">"))
        {
            (depth--);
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
    Dynarr_push_Type((&expr.types), Parser_type(self));
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Parser_expect(self, ".");
        FieldInit field = (FieldInit){ .name = Parser_ident(self), };
        Parser_expect(self, "=");
        field.value = Mem_Box_Expr(Parser_expr(self));
        Dynarr_push_FieldInit((&expr.fields), field);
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
        Parser_cond(self, (&stat));
        return stat;
    }
    if (Parser_eat(self, "case"))
    {
        stat.kind = StatKind_Case;
        stat.expr = Mem_Box_Expr(Parser_expr(self));
        Parser_expect(self, ":");
        return stat;
    }
    if (Parser_eat(self, "default"))
    {
        stat.kind = StatKind_Default;
        Parser_expect(self, ":");
        return stat;
    }
    if (Parser_eat(self, "while"))
    {
        stat.kind = StatKind_While;
        Parser_cond(self, (&stat));
        return stat;
    }
    if (Parser_is(self, "{"))
    {
        stat.expr = Mem_Box_Expr(Parser_block(self));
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
        if ((stat.expr.data->kind == ExprKind_Inline))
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
    if ((self->diags.length == 0))
    {
        Diag diag = (Diag){ .line = self->last.line, .span = self->last.text, .msg = "expected", .name = String_from_c_string(";"), .join = "after", .other = self->last.text, };
        Dynarr_push_Diag((&self->diags), diag);
    }
    Parser_fail(self, ";");
}

Expr Parser_block(Parser* self)
{
    Expr expr = (Expr){ .kind = ExprKind_Block, .line = self->token.line, };
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Dynarr_push_Stat((&expr.stats), Parser_stat(self));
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

static Stat Parser_for_stat(Parser* self, Stat stat)
{
    stat.kind = StatKind_For;
    Parser_expect(self, "(");
    if ((!Parser_is(self, ";")))
    {
        Stat init = (Stat){ .kind = StatKind_Expr, .line = self->token.line, };
        if (Parser_is_var((*self)))
        {
            init = Parser_var(self, init);
        }
        else
        {
            init.expr = Mem_Box_Expr(Parser_expr(self));
        }
        stat.init = Mem_Box_Stat(init);
    }
    Parser_expect(self, ";");
    if ((!Parser_is(self, ";")))
    {
        stat.expr = Mem_Box_Expr(Parser_expr(self));
    }
    Parser_expect(self, ";");
    if ((!Parser_is(self, ")")))
    {
        stat.step = Mem_Box_Expr(Parser_expr(self));
    }
    Parser_expect(self, ")");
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
            (depth++);
        }
        if (Parser_is((&self), ">"))
        {
            (depth--);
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
        Dynarr_push_Attr((&decl.attrs), Parser_attr(self));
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
    if (Parser_eat(self, "func"))
    {
        return Parser_func(self, decl);
    }
    if (Parser_eat(self, "typedef"))
    {
        return Parser_typedef_decl(self, decl);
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
    Parser_names(self, (&decl.generics));
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        if (Parser_is_inner((*self)))
        {
            Dynarr_push_Field((&decl.fields), Parser_inner(self, (&decl)));
        }
        else
        {
            Dynarr_push_Field((&decl.fields), Parser_field(self));
        }
        Parser_expect(self, ";");
    }
    return decl;
}

static int Parser_is_inner(Parser self)
{
    if (((!Parser_is((&self), "union")) && (!Parser_is((&self), "struct"))))
    {
        return 0;
    }
    Parser_advance((&self));
    return Parser_is((&self), "{");
}

static Field Parser_inner(Parser* self, Decl* owner)
{
    Decl inner = (Decl){ .kind = DeclKind_Struct, .line = self->token.line, .is_union = Parser_is(self, "union"), .generics = owner->generics, };
    Buf name = (Buf){ 0 };
    Parser_advance(self);
    Parser_expect(self, "{");
    while (Parser_until(self, "}"))
    {
        Dynarr_push_Field((&inner.fields), Parser_field(self));
        Parser_expect(self, ";");
    }
    Field field = (Field){ .line = self->token.line, };
    if (Parser_is(self, ";"))
    {
        Buf anon = (Buf){ 0 };
        Buf_add((&anon), "anon_");
        Buf_add_int((&anon), owner->fields.length);
        field.name = Buf_text(anon);
        field.is_anon = 1;
    }
    else
    {
        field.name = Parser_ident(self);
    }
    Buf_add_str((&name), owner->name);
    Buf_add((&name), "_");
    Buf_add_str((&name), field.name);
    inner.name = Buf_text(name);
    field.type = (Type){ .name = inner.name, };
    for (int i = 0; (i < owner->generics.length); (i++))
    {
        Type arg = (Type){ .name = owner->generics.data[i], };
        Dynarr_push_Type((&field.type.args), arg);
    }
    Dynarr_push_Decl((&self->inner), inner);
    return field;
}

static Decl Parser_typedef_decl(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Alias;
    decl.type = Mem_Box_Type(Parser_type(self));
    decl.name = Parser_ident(self);
    Parser_names(self, (&decl.generics));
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
        Dynarr_push_String((&decl.names), Parser_ident(self));
        Parser_eat(self, ",");
    }
    return decl;
}

static Attr Parser_attr(Parser* self)
{
    Attr attr = (Attr){ 0 };
    Parser_expect(self, "[");
    Parser_expect(self, "[");
    Dynarr_push_String((&attr.path), Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        Dynarr_push_String((&attr.path), Parser_ident(self));
    }
    if (Parser_eat(self, "("))
    {
        while (Parser_until(self, ")"))
        {
            Dynarr_push_Expr((&attr.args), Parser_expr(self));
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
        if ((self->token.kind == TokenKind_StringLit))
        {
            decl.name = Parser_advance(self).text;
        }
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
    else if (Parser_eat(self, "define"))
    {
        decl = Parser_define(self, decl);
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
    Dynarr_push_String((&decl.path), Parser_ident(self));
    while (Parser_eat(self, "::"))
    {
        if ((!Parser_eat(self, "{")))
        {
            Dynarr_push_String((&decl.path), Parser_ident(self));
            continue;
        }
        while (Parser_until(self, "}"))
        {
            Dynarr_push_String((&decl.names), Parser_ident(self));
            Parser_eat(self, ",");
        }
    }
    return decl;
}

static Decl Parser_define(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Macro;
    decl.name = Parser_ident(self);
    if ((Parser_is(self, "(") && (self->token.text.data == (decl.name.data + decl.name.len))))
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
                Dynarr_push_String((&decl.names), Parser_ident(self));
            }
            Parser_eat(self, ",");
        }
    }
    decl.code = Lexer_rest((&self->lexer), self->last);
    self->token = Lexer_next((&self->lexer));
    return decl;
}

static Decl Parser_func(Parser* self, Decl decl)
{
    decl.kind = DeclKind_Func;
    Dynarr_push_String((&decl.path), Parser_ident(self));
    Parser_names(self, (&decl.generics));
    while (Parser_eat(self, "::"))
    {
        Dynarr_push_String((&decl.path), Parser_ident(self));
        Parser_names(self, (&decl.generics));
    }
    Parser_expect(self, "(");
    while (Parser_until(self, ")"))
    {
        Dynarr_push_Field((&decl.fields), Parser_field(self));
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

Eval Eval_new(Dynarr_Decl decls, int check_len, Names names)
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

static void Eval_unique(Eval* self, Decl* decl, int index)
{
    int first = (-1);
    String name = decl->name;
    if ((decl->kind == DeclKind_Func))
    {
        first = Eval_find_func(self, decl->path);
        name = decl->path.data[(decl->path.length - 1)];
    }
    else if ((((decl->kind == DeclKind_Struct) || (decl->kind == DeclKind_Enum)) || (decl->kind == DeclKind_Alias)))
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
        self->file = decl->file;
        Eval_unique(self, decl, i);
        if ((decl->kind == DeclKind_Struct))
        {
            Eval_struct_decl(self, decl);
        }
        else if ((decl->kind == DeclKind_Func))
        {
            Eval_func(self, decl);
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
    return (((is_number(type.name) || String_is(type.name, "void")) || (Eval_find(self, DeclKind_Struct, type.name) >= 0)) || (Eval_find(self, DeclKind_Enum, type.name) >= 0));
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
        if ((!Type_same(self.args.data[i], other.args.data[i])))
        {
            return 0;
        }
    }
    return 1;
}

void Type_add_text(Type self, Buf* out)
{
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
    Type out = (Type){ .name = self.name, .is_ptr = self.is_ptr, };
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
    if (((((((!self->has_c) && (!is_number(type.name))) && (!String_is(type.name, "void"))) && (Eval_find(self, DeclKind_Struct, type.name) < 0)) && (Eval_find(self, DeclKind_Enum, type.name) < 0)) && (alias < 0)))
    {
        Eval_error(self, line, type.name, "unknown type", type.name);
    }
    for (int i = 0; (i < type.args.length); (i++))
    {
        Eval_type_ok(self, type.args.data[i], line);
    }
}

Type Eval_unalias(Eval* self, Type type)
{
    int index = Eval_find(self, DeclKind_Alias, type.name);
    int depth = 0;
    Dynarr_Type args = (Dynarr_Type){ 0 };
    while (((index >= 0) && (depth < 16)))
    {
        Decl* alias = (&self->decls.data[index]);
        Maybe_Type target = Type_subst(alias->type.data[0], alias->generics, type.args);
        if ((target.kind == MaybeKind_Nothing))
        {
            break;
        }
        target.value.is_ptr += type.is_ptr;
        type = target.value;
        index = Eval_find(self, DeclKind_Alias, type.name);
        (depth++);
    }
    for (int i = 0; (i < type.args.length); (i++))
    {
        Dynarr_push_Type((&args), Eval_unalias(self, type.args.data[i]));
    }
    type.args = args;
    type.args.length = args.length;
    return type;
}

Maybe_Type Eval_unalias_maybe(Eval* self, Maybe_Type type)
{
    if ((type.kind == MaybeKind_Just))
    {
        type.value = Eval_unalias(self, type.value);
    }
    return type;
}

static int Names_hash(String name, int size)
{
    unsigned h = 2166136261u;

    for (int i = 0; i < name.len; i++)
    {
        h = (h ^ (unsigned char)name.data[i]) * 16777619u;
    }

    return h & (size - 1);
}

static String Names_key(Decl* decl)
{
    if ((decl->kind == DeclKind_Func))
    {
        return decl->path.data[(decl->path.length - 1)];
    }
    return decl->name;
}

Names Names_new(Dynarr_Decl decls)
{
    Names names = (Names){ .size = 1, };
    int i = 0;
    while ((names.size < (decls.length * 2)))
    {
        names.size *= 2;
    }
    names.heads = Mem_Alloc_int(names.size);
    names.next = Mem_Alloc_int((decls.length + 1));
    while ((i < names.size))
    {
        names.heads.data[i] = (-1);
        (i++);
    }
    i = (decls.length - 1);
    while ((i >= 0))
    {
        int h = Names_hash(Names_key((&decls.data[i])), names.size);
        names.next.data[i] = names.heads.data[h];
        names.heads.data[h] = i;
        (i--);
    }
    return names;
}

int Names_first(Names self, String name)
{
    return self.heads.data[Names_hash(name, self.size)];
}

int Names_after(Names self, int index)
{
    return self.next.data[index];
}

int Eval_find(Eval* self, DeclKind kind, String name)
{
    int i = Names_first(self->names, name);
    while ((i >= 0))
    {
        if (((self->decls.data[i].kind == kind) && String_eq(self->decls.data[i].name, name)))
        {
            return i;
        }
        i = Names_after(self->names, i);
    }
    return (-1);
}

int Eval_find_func(Eval* self, Dynarr_String path)
{
    int i = Names_first(self->names, path.data[(path.length - 1)]);
    while ((i >= 0))
    {
        Decl* decl = (&self->decls.data[i]);
        if (((decl->kind == DeclKind_Func) && same_path(decl->path, path)))
        {
            return i;
        }
        i = Names_after(self->names, i);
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
        case ExprKind_Inline:
        Eval_inline_value(self, expr);
        break;
        default:
        break;
    }
    return Maybe_nothing_Type();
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
    if ((((((lhs.kind == MaybeKind_Just) && (rhs.kind == MaybeKind_Just)) && (lhs.value.is_ptr > 0)) && Type_is_number(rhs.value)) && (String_is(expr->text, "+") || String_is(expr->text, "-"))))
    {
        return lhs;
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

static Maybe_Type Eval_assign(Eval* self, Expr* expr)
{
    Maybe_Type lhs = Eval_expr(self, expr->lhs.data);
    Maybe_Type rhs = Eval_expr(self, expr->rhs.data);
    Maybe_Type open = Eval_unalias_maybe(self, lhs);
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
    if (((Eval_find_func(self, expr->path) < 0) && (!(self->has_c && (expr->path.length == 1)))))
    {
        Eval_error(self, expr->line, expr->span, "unknown name", last);
    }
    return Maybe_nothing_Type();
}

static void Eval_args(Eval* self, Expr* expr, Decl* func)
{
    for (int i = 0; (i < expr->args.length); (i++))
    {
        Maybe_Type got = Eval_expr(self, (&expr->args.data[i]));
        if (((func != 0) && (i < func->fields.length)))
        {
            Field param = func->fields.data[i];
            Maybe_Type want = Type_erase(param.type, func->generics);
            Eval_check(self, expr->line, expr->args.data[i].span, want, got);
        }
    }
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

static Maybe_Type Eval_call(Eval* self, Expr* expr)
{
    Expr* callee = expr->lhs.data;
    if ((callee->kind != ExprKind_Path))
    {
        Eval_expr(self, callee);
        Eval_args(self, expr, 0);
        return Maybe_nothing_Type();
    }
    String name = callee->path.data[(callee->path.length - 1)];
    int index = Eval_find_func(self, callee->path);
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
    Eval_args(self, expr, func);
    if ((func->type.data == 0))
    {
        return Maybe_just_Type(Type_named("void"));
    }
    return Type_erase(func->type.data[0], func->generics);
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
        Eval_error(self, expr->line, expr->lhs.data->span, "cannot index", type.value.name);
        return Maybe_nothing_Type();
    }
    (type.value.is_ptr--);
    return type;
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
        Eval_for_stat(self, stat);
    }
    else if ((stat->kind == StatKind_Case))
    {
        Eval_expr(self, stat->expr.data);
    }
    else if ((((stat->kind == StatKind_If) || (stat->kind == StatKind_While)) || (stat->kind == StatKind_Switch)))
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

static void Eval_ret(Eval* self, Stat* stat)
{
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
    if ((decl->body.data->kind == ExprKind_Block))
    {
        Eval_block(self, decl->body.data);
    }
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
    int at = self->seen.length;
    Dynarr_push_charp((&self->seen), Path_real(path));
    Dynarr_push_charp((&self->texts), text);
    Dynarr_push_charp((&self->units), outer);
    Parser_file((&parser), (&decls));
    while ((i < decls.length))
    {
        Decl* decl = (&decls.data[i]);
        if ((decl->kind == DeclKind_Header))
        {
            self->unit = Unit_header_name(self, decl->name);
            self->units.data[at] = self->unit;
        }
        else if (((decl->kind == DeclKind_Module) && (decl->name.len > 0)))
        {
            self->unit = Unit_module(self, path, decl);
            self->units.data[at] = self->unit;
        }
        (i++);
    }
    i = 0;
    while ((i < decls.length))
    {
        decls.data[i].file = path;
        decls.data[i].unit = self->unit;
        (i++);
    }
    i = 0;
    while ((i < parser.diags.length))
    {
        parser.diags.data[i].file = path;
        Dynarr_push_Diag((&self->diags), parser.diags.data[i]);
        (i++);
    }
    i = 0;
    if (is_main)
    {
        self->parsed = (parser.diags.length == 0);
    }
    else if ((parser.diags.length > 0))
    {
        self->unit = outer;
        return;
    }
    while ((i < decls.length))
    {
        Dynarr_push_Decl((&self->decls), decls.data[i]);
        (i++);
    }
    if (is_main)
    {
        self->main_len = self->decls.length;
    }
    i = 0;
    while ((i < decls.length))
    {
        if ((decls.data[i].kind == DeclKind_Include))
        {
            Unit_include(self, path, (&decls.data[i]));
        }
        (i++);
    }
    self->unit = outer;
}

static char* Unit_header_name(Unit* self, String name)
{
    (name.data++);
    name.len -= 2;
    for (int i = 0; (i < self->units.length); (i++))
    {
        char* unit = self->units.data[i];
        if (((unit != 0) && String_is(name, unit)))
        {
            return unit;
        }
    }
    Buf out = (Buf){ 0 };
    Buf_add_str((&out), name);
    return out.data;
}

int Unit_open(Unit* self, char* path)
{
    char* real = Path_real(path);
    int i = 0;
    while (((i < self->seen.length) && (!Path_same(self->seen.data[i], real))))
    {
        (i++);
    }
    if ((i == self->seen.length))
    {
        char* text = File_read(path);
        if ((text == 0))
        {
            return (-1);
        }
        Unit_load(self, path, text, 0);
    }
    Use use = (Use){ .from = self->unit, .to = self->units.data[i], };
    Dynarr_push_Use((&self->uses), use);
    return i;
}

static void Unit_open_or_tell(Unit* self, char* from, Decl* decl, char* path)
{
    if ((Unit_open(self, path) >= 0))
    {
        return;
    }
    Diag diag = (Diag){ .file = from, .line = decl->line, .msg = "no such file", .name = String_from_c_string(path), };
    Dynarr_push_Diag((&self->diags), diag);
}

static void Unit_include(Unit* self, char* from, Decl* decl)
{
    if (((decl->path.length == 0) && String_starts(decl->name, String_from_c_string("<"))))
    {
        return;
    }
    if ((decl->path.length == 0))
    {
        String name = (String){ .data = (decl->name.data + 1), .len = (decl->name.len - 2), };
        Unit_open_or_tell(self, from, decl, Path_join(Path_dir(from), name));
        return;
    }
    for (int i = 0; (i < decl->names.length); (i++))
    {
        Buf path = (Buf){ 0 };
        Buf_add((&path), self->lib);
        Buf_add((&path), "/");
        Buf_add_str((&path), decl->path.data[0]);
        Buf_add((&path), "_");
        Buf_add((&path), Unit_lower(decl->names.data[i]));
        Buf_add((&path), ".elc");
        Unit_open_or_tell(self, from, decl, path.data);
    }
}

static char* Unit_module(Unit* self, char* from, Decl* decl)
{
    String name = (String){ .data = (decl->name.data + 1), .len = (decl->name.len - 2), };
    int at = Unit_open(self, Path_join(Path_dir(from), name));
    char* unit = 0;
    if ((at >= 0))
    {
        unit = self->units.data[at];
    }
    if ((unit == 0))
    {
        Diag diag = (Diag){ .file = from, .line = decl->line, .msg = "#module needs a #header file, not", .name = name, };
        Dynarr_push_Diag((&self->diags), diag);
    }
    return unit;
}

static int Unit_has(Dynarr_charp list, char* name)
{
    for (int i = 0; (i < list.length); (i++))
    {
        if ((list.data[i] == name))
        {
            return 1;
        }
    }
    return 0;
}

Dynarr_charp Unit_names(Unit* self)
{
    Dynarr_charp names = (Dynarr_charp){ 0 };
    for (int i = 0; (i < self->units.length); (i++))
    {
        char* name = self->units.data[i];
        if (((name != 0) && (!Unit_has(names, name))))
        {
            Dynarr_push_charp((&names), name);
        }
    }
    return names;
}

Dynarr_charp Unit_deps(Unit* self, char* unit)
{
    Dynarr_charp deps = (Dynarr_charp){ 0 };
    for (int i = 0; (i < self->uses.length); (i++))
    {
        Use use = self->uses.data[i];
        if (((((use.from == unit) && (use.to != 0)) && (use.to != unit)) && (!Unit_has(deps, use.to))))
        {
            Dynarr_push_charp((&deps), use.to);
        }
    }
    return deps;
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
        return Maybe_nothing_String();
    }
    String raw = (String){ .data = value, .len = len, };
    return Maybe_just_String(raw);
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

static void Publish_position(Buf* out, int line, int column)
{
    Buf_add(out, "{\"line\":");
    Buf_add_int(out, (line - 1));
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, (column - 1));
    Buf_add(out, "}");
}

static void Publish_range(Buf* out, Diag diag, char* text)
{
    int line = diag.line;
    int start = 1;
    int end_line = diag.line;
    int end = 1001;
    if ((Diag_column(diag, text) > 0))
    {
        Diag_where(text, diag.span.data, (&line), (&start));
        Diag_where(text, (diag.span.data + diag.span.len), (&end_line), (&end));
    }
    Buf_add(out, "{\"start\":");
    Publish_position(out, line, start);
    Buf_add(out, ",\"end\":");
    Publish_position(out, end_line, end);
    Buf_add(out, "}");
}

static void Publish_diag(Buf* out, Diag diag, char* text)
{
    Buf_add(out, "{\"range\":");
    Publish_range(out, diag, text);
    Buf_add(out, ",\"severity\":1,\"source\":\"elc\",\"message\":");
    Buf_add_json(out, Diag_message(diag));
    Buf_add(out, "}");
}

void Publish_diags(Doc* doc, Dynarr_Diag diags)
{
    Buf out = (Buf){ 0 };
    char* path = Path_real(doc->path);
    int sent = 0;
    int i = 0;
    Buf_add((&out), "{\"jsonrpc\":\"2.0\",\"method\":\"textDocument/publishDiagnostics\",");
    Buf_add((&out), "\"params\":{\"uri\":");
    Buf_add_str((&out), doc->uri);
    Buf_add((&out), ",\"diagnostics\":[");
    while ((i < diags.length))
    {
        if (Path_same(Path_real(diags.data[i].file), path))
        {
            if ((sent > 0))
            {
                Buf_add((&out), ",");
            }
            Publish_diag((&out), diags.data[i], doc->text);
            sent = (sent + 1);
        }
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
    while ((i < self->docs.length))
    {
        if (String_eq(self->docs.data[i].uri, uri))
        {
            return (&self->docs.data[i]);
        }
        i = (i + 1);
    }
    Doc doc = (Doc){ .uri = uri, .path = Path_from_uri(Json_text(uri)), .unit = Maybe_nothing_Unit(), };
    Dynarr_push_Doc((&self->docs), doc);
    return (&self->docs.data[(self->docs.length - 1)]);
}

Eval Look_eval(Doc* doc, int line)
{
    Unit unit = doc->unit.value;
    Eval eval = Eval_new(unit.decls, unit.main_len, unit.names);
    eval.stop_line = (line + 1);
    Eval_run((&eval));
    return eval;
}

int Look_var(Eval* eval, String name)
{
    int i = (eval->seen.length - 1);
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
        return Maybe_nothing_Type();
    }
    Maybe_Type type = eval->seen.data[index].type;
    while (((type.kind == MaybeKind_Just) && (Text_part(chain, i).len > 0)))
    {
        type = Eval_field_type(eval, type.value, Text_part(chain, i), 0);
        i = (i + 1);
    }
    return type;
}

Decl* Look_struct_of(Eval* eval, String chain)
{
    Maybe_Type type = Look_chain(eval, chain);
    if ((type.kind == MaybeKind_Nothing))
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
    if ((!String_starts(before, String_from_c_string("#"))))
    {
        return 0;
    }
    if ((before.len == 1))
    {
        Complete_list(out, "header module include inline define ", 14);
    }
    else if (String_is(before, "#include "))
    {
        Complete_snippet(out, "elcl::{}", "elcl::{$1}");
        Complete_some_files(doc, "\"./", "\"", 0, out);
    }
    else if (String_is(before, "#module "))
    {
        Complete_some_files(doc, "\"./", "\"", 1, out);
    }
    else if ((String_starts(before, String_from_c_string("#include")) && String_ends(before, "::")))
    {
        Complete_libs(doc, "{", "}", out);
    }
    else if ((String_starts(before, String_from_c_string("#include")) && String_ends(before, "\"./")))
    {
        Complete_files(doc, "", out);
    }
    else if ((String_starts(before, String_from_c_string("#include")) && String_ends(before, "\"")))
    {
        Complete_files(doc, "./", out);
    }
    else if ((String_starts(before, String_from_c_string("#module")) && String_ends(before, "\"./")))
    {
        Complete_headers(doc, "", out);
    }
    else if ((String_starts(before, String_from_c_string("#module")) && String_ends(before, "\"")))
    {
        Complete_headers(doc, "./", out);
    }
    else if ((String_starts(before, String_from_c_string("#include")) && String_has(before, '{')))
    {
        Complete_libs(doc, "", "", out);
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
    if ((doc->unit.kind == MaybeKind_Nothing))
    {
        return;
    }
    Eval eval = Look_eval(doc, line);
    if (String_ends(before, "."))
    {
        before.len = (before.len - 1);
        Complete_members((&eval), Text_chain(before), out);
    }
    else if (String_ends(before, "::"))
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
    String before = Text_drop_word(String_head(Text_line(doc->text, line), column));
    Buf_add((&out), "[");
    Complete_items(doc, line, before, (&out));
    Buf_add((&out), "]");
    return out;
}

static void Complete_members(Eval* eval, String chain, Buf* out)
{
    Decl* decl = Look_struct_of(eval, chain);
    int i = 0;
    while (((decl != 0) && (i < decl->fields.length)))
    {
        Field field = decl->fields.data[i];
        int inner = Eval_find(eval, DeclKind_Struct, field.type.name);
        if ((field.is_anon && (inner >= 0)))
        {
            Complete_fields((&eval->decls.data[inner]), out);
        }
        else
        {
            Complete_item(out, field.name, 5);
        }
        i = (i + 1);
    }
}

static void Complete_fields(Decl* decl, Buf* out)
{
    int i = 0;
    while ((i < decl->fields.length))
    {
        Complete_item(out, decl->fields.data[i].name, 5);
        i = (i + 1);
    }
}

static void Complete_scoped(Eval* eval, String name, Buf* out)
{
    int index = Eval_find(eval, DeclKind_Enum, name);
    int i = 0;
    while (((index >= 0) && (i < eval->decls.data[index].names.length)))
    {
        Complete_item(out, eval->decls.data[index].names.data[i], 20);
        i = (i + 1);
    }
    i = 0;
    while ((i < eval->decls.length))
    {
        Decl* decl = (&eval->decls.data[i]);
        if ((((decl->kind == DeclKind_Func) && (decl->path.length > 1)) && String_eq(decl->path.data[0], name)))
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
    Dynarr_String spaces = (Dynarr_String){ 0 };
    int i = 0;
    Complete_list(out, "func struct union enum typedef static return if else while for switch case default break continue inline ", 14);
    Complete_list(out, "int char long float double void ", 22);
    while ((i < eval->decls.length))
    {
        Decl* decl = (&eval->decls.data[i]);
        if (((decl->kind == DeclKind_Struct) || (decl->kind == DeclKind_Alias)))
        {
            Complete_item(out, decl->name, 22);
        }
        else if ((decl->kind == DeclKind_Enum))
        {
            Complete_item(out, decl->name, 13);
        }
        else if (((decl->kind == DeclKind_Func) && (decl->path.length == 1)))
        {
            Complete_item(out, decl->path.data[0], 3);
        }
        else if ((((decl->kind == DeclKind_Func) && (!has_name(spaces, decl->path.data[0]))) && (Eval_find(eval, DeclKind_Struct, decl->path.data[0]) < 0)))
        {
            Dynarr_push_String((&spaces), decl->path.data[0]);
            Complete_item(out, decl->path.data[0], 9);
        }
        i = (i + 1);
    }
    i = 0;
    while ((i < eval->seen.length))
    {
        Complete_item(out, eval->seen.data[i].name, 6);
        i = (i + 1);
    }
}

void Complete_files(Doc* doc, char* prefix, Buf* out)
{
    Complete_some_files(doc, prefix, "", 0, out);
}

void Complete_headers(Doc* doc, char* prefix, Buf* out)
{
    Complete_some_files(doc, prefix, "", 1, out);
}

static void Complete_some_files(Doc* doc, char* prefix, char* suffix, int headers, Buf* out)
{
    char* dir = Path_dir(doc->path);
    char* self_name = Path_base(doc->path);
    int i = 0;
    for (;;)
    {
        char* entry = Path_entry(dir, ".elc", i);
        if ((entry == 0))
        {
            return;
        }
        char* name = Path_base(entry);
        Buf label = (Buf){ 0 };
        Buf_add((&label), prefix);
        Buf_add((&label), name);
        Buf_add((&label), suffix);
        char* text = 0;
        if (headers)
        {
            text = File_read(entry);
        }
        if (((!Path_same(name, self_name)) && ((!headers) || ((text != 0) && String_starts(String_from_c_string(text), String_from_c_string("#header"))))))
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

void Complete_libs(Doc* doc, char* open, char* close, Buf* out)
{
    char* lib = Unit_lib(doc->path);
    int i = 0;
    for (;;)
    {
        char* entry = Path_entry(lib, ".elc", i);
        if ((entry == 0))
        {
            return;
        }
        char* name = Complete_lib_name(Path_base(entry));
        if ((name != 0))
        {
            Buf label = (Buf){ 0 };
            Buf_add((&label), open);
            Buf_add((&label), name);
            Buf_add((&label), close);
            Complete_item(out, Buf_text(label), 9);
        }
        i = (i + 1);
    }
}

static void Complete_snippet(Buf* out, char* label, char* text)
{
    Complete_open(out, String_from_c_string(label), 15);
    Buf_add(out, ",\"insertTextFormat\":2,\"insertText\":");
    Buf_add_json(out, String_from_c_string(text));
    Buf_add(out, "}");
}

void Complete_decls(Buf* out)
{
    Complete_snippet(out, "struct", "struct ${1:Name}\n{\n    ${2:int} ${3:field};\n}");
    Complete_snippet(out, "union", "union ${1:Name}\n{\n    ${2:int} ${3:field};\n}");
    Complete_snippet(out, "enum", "enum ${1:Name}\n{\n    ${2:Member},\n}");
    Complete_snippet(out, "func", "func ${1:Name}::${2:name}(${3}) -> ${4:int}\n{\n    $0\n}");
    Complete_list(out, "static ", 14);
}

int Spot_same(Spot self, Spot other)
{
    return (((self.line == other.line) && (self.is_var == other.is_var)) && Path_same(Path_real(self.file), Path_real(other.file)));
}

void Define_location(Buf* out, char* path, int line, int start, int end)
{
    Buf uri = (Buf){ 0 };
    Buf_add((&uri), "file://");
    Buf_add((&uri), Path_real(path));
    Buf_add(out, "{\"uri\":");
    Buf_add_json(out, Buf_text(uri));
    Buf_add(out, ",\"range\":{\"start\":{\"line\":");
    Buf_add_int(out, (line - 1));
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, start);
    Buf_add(out, "},\"end\":{\"line\":");
    Buf_add_int(out, (line - 1));
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, end);
    Buf_add(out, "}}}");
}

String Define_name(Doc* doc, int line, int column)
{
    String text = Text_line(doc->text, line);
    int start = Text_word_start(text, column);
    return (String){ .data = (text.data + start), .len = (Text_word_end(text, column) - start), };
}

int Define_spot(Doc* doc, int line, int column, Spot* spot)
{
    String text = Text_line(doc->text, line);
    String name = Define_name(doc, line, column);
    String before = String_head(text, Text_word_start(text, column));
    if (((doc->unit.kind == MaybeKind_Nothing) || (name.len == 0)))
    {
        return 0;
    }
    Eval eval = Look_eval(doc, line);
    if (String_ends(before, "."))
    {
        before.len = (before.len - 1);
        return Define_member((&eval), Text_chain(before), name, spot);
    }
    if (String_ends(before, "::"))
    {
        before.len = (before.len - 2);
        return Define_scoped((&eval), Text_chain(before), name, spot);
    }
    return Define_word((&eval), doc, name, spot);
}

static String Define_quoted(String text)
{
    int start = 0;
    int end = 0;
    while (((start < text.len) && (text.data[start] != '"')))
    {
        start = (start + 1);
    }
    end = (start + 1);
    while (((end < text.len) && (text.data[end] != '"')))
    {
        end = (end + 1);
    }
    if ((end >= text.len))
    {
        return String_from_c_string("");
    }
    return (String){ .data = ((text.data + start) + 1), .len = ((end - start) - 1), };
}

static int Define_directive(Doc* doc, int line, int column, Buf* out)
{
    String text = Text_line(doc->text, line);
    String quoted = Define_quoted(text);
    Buf path = (Buf){ 0 };
    if (((!String_starts(text, String_from_c_string("#include"))) && (!String_starts(text, String_from_c_string("#module")))))
    {
        return 0;
    }
    if ((quoted.len > 0))
    {
        Define_location(out, Path_join(Path_dir(doc->path), quoted), 1, 0, 0);
        return 1;
    }
    String name = Define_name(doc, line, column);
    if ((((!String_has(text, '{')) || (name.len == 0)) || String_is(name, "elcl")))
    {
        return 0;
    }
    Buf_add((&path), Unit_lib(doc->path));
    Buf_add((&path), "/elcl_");
    Buf_add((&path), Unit_lower(name));
    Buf_add((&path), ".elc");
    Define_location(out, path.data, 1, 0, 0);
    return 1;
}

Buf Define_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    Spot spot = (Spot){ 0 };
    if (Define_directive(doc, line, column, (&out)))
    {
        return out;
    }
    if (Define_spot(doc, line, column, (&spot)))
    {
        Define_location((&out), spot.file, spot.line, 0, 0);
    }
    else
    {
        Buf_add((&out), "null");
    }
    return out;
}

int Define_member(Eval* eval, String chain, String name, Spot* spot)
{
    Decl* decl = Look_struct_of(eval, chain);
    int i = 0;
    if (((decl != 0) && (Eval_anon_of(eval, decl, name) >= 0)))
    {
        int inner = Eval_find(eval, DeclKind_Struct, decl->fields.data[Eval_anon_of(eval, decl, name)].type.name);
        decl = (&eval->decls.data[inner]);
    }
    while (((decl != 0) && (i < decl->fields.length)))
    {
        if (String_eq(decl->fields.data[i].name, name))
        {
            spot->file = decl->file;
            spot->line = decl->fields.data[i].line;
            return 1;
        }
        i = (i + 1);
    }
    return 0;
}

int Define_scoped(Eval* eval, String scope, String name, Spot* spot)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String((&path), scope);
    Dynarr_push_String((&path), name);
    int index = Eval_find_func(eval, path);
    if (((index < 0) && Eval_is_enum_member(eval, scope, name)))
    {
        index = Eval_find(eval, DeclKind_Enum, scope);
    }
    if ((index < 0))
    {
        return 0;
    }
    spot->file = eval->decls.data[index].file;
    spot->line = eval->decls.data[index].line;
    return 1;
}

int Define_word(Eval* eval, Doc* doc, String name, Spot* spot)
{
    int i = Look_var(eval, name);
    if ((i >= 0))
    {
        spot->file = doc->path;
        spot->line = eval->seen.data[i].line;
        spot->is_var = 1;
        return 1;
    }
    i = Define_find_type(eval, name);
    if ((i < 0))
    {
        i = Define_find_space(eval, name);
    }
    if ((i < 0))
    {
        i = Eval_find(eval, DeclKind_Macro, name);
    }
    if ((i < 0))
    {
        return 0;
    }
    spot->file = eval->decls.data[i].file;
    spot->line = eval->decls.data[i].line;
    return 1;
}

static int Define_find_type(Eval* eval, String name)
{
    int index = Eval_find(eval, DeclKind_Struct, name);
    if ((index < 0))
    {
        index = Eval_find(eval, DeclKind_Enum, name);
    }
    if ((index < 0))
    {
        index = Eval_find(eval, DeclKind_Alias, name);
    }
    return index;
}

static int Define_find_space(Eval* eval, String name)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    int i = 0;
    Dynarr_push_String((&path), name);
    int index = Eval_find_func(eval, path);
    while (((index < 0) && (i < eval->decls.length)))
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

static char* Hover_source(Doc* doc, char* file)
{
    if (Path_same(Path_real(doc->path), Path_real(file)))
    {
        return doc->text;
    }
    return File_read(file);
}

static String Hover_trim(String self)
{
    while (((self.len > 0) && ((self.data[0] == ' ') || (self.data[0] == '\t'))))
    {
        self.data = (self.data + 1);
        self.len = (self.len - 1);
    }
    return self;
}

static void Hover_comments(char* text, int line, Buf* out)
{
    int start = line;
    while (((start > 0) && String_starts(Hover_trim(Text_line(text, (start - 1))), String_from_c_string("//"))))
    {
        start = (start - 1);
    }
    while ((start < line))
    {
        String comment = Hover_trim(Text_line(text, start));
        comment.data = (comment.data + 2);
        comment.len = (comment.len - 2);
        Buf_add_str(out, Hover_trim(comment));
        Buf_add(out, "\n");
        start = (start + 1);
    }
}

static void Hover_code(char* text, int line, Buf* out)
{
    String first = Text_line(text, line);
    Buf_add_str(out, Hover_trim(first));
    Buf_add(out, "\n");
    if ((((!String_starts(first, String_from_c_string("struct"))) && (!String_starts(first, String_from_c_string("union")))) && (!String_starts(first, String_from_c_string("enum")))))
    {
        return;
    }
    for (;;)
    {
        line = (line + 1);
        String next = Text_line(text, line);
        Buf_add_str(out, next);
        Buf_add(out, "\n");
        if (((next.len == 0) || String_starts(next, String_from_c_string("}"))))
        {
            return;
        }
    }
}

Buf Hover_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    Buf value = (Buf){ 0 };
    Spot spot = (Spot){ 0 };
    if ((!Define_spot(doc, line, column, (&spot))))
    {
        Buf_add((&out), "null");
        return out;
    }
    char* text = Hover_source(doc, spot.file);
    if ((text == 0))
    {
        Buf_add((&out), "null");
        return out;
    }
    Buf_add((&value), "```elc\n");
    Hover_code(text, (spot.line - 1), (&value));
    Buf_add((&value), "```\n");
    Hover_comments(text, (spot.line - 1), (&value));
    Buf_add((&out), "{\"contents\":{\"kind\":\"markdown\",\"value\":");
    Buf_add_json((&out), Buf_text(value));
    Buf_add((&out), "}}");
    return out;
}

static int Refs_comment(String text)
{
    int i = 0;
    while ((((i + 1) < text.len) && (!((text.data[i] == '/') && (text.data[(i + 1)] == '/')))))
    {
        i = (i + 1);
    }
    if (((i + 1) >= text.len))
    {
        return text.len;
    }
    return i;
}

static int Refs_is_at(String text, int column, String name)
{
    String word = (String){ .data = (text.data + column), .len = name.len, };
    if ((((column + name.len) > text.len) || (!String_eq(word, name))))
    {
        return 0;
    }
    return (((column == 0) || (!Text_is_word(text.data[(column - 1)]))) && (((column + name.len) == text.len) || (!Text_is_word(text.data[(column + name.len)]))));
}

static void Refs_line(Doc* doc, int line, String name, Spot target, Buf* out)
{
    String text = Text_line(doc->text, line);
    int end = Refs_comment(text);
    int column = 0;
    while ((column < end))
    {
        Spot spot = (Spot){ 0 };
        if (((Refs_is_at(text, column, name) && Define_spot(doc, line, column, (&spot))) && Spot_same(spot, target)))
        {
            if ((out->len > 1))
            {
                Buf_add(out, ",");
            }
            Define_location(out, doc->path, (line + 1), column, (column + name.len));
        }
        column = (column + 1);
    }
}

Buf Refs_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    Spot target = (Spot){ 0 };
    String name = Define_name(doc, line, column);
    int lines = 1;
    int i = 0;
    Buf_add((&out), "[");
    if ((!Define_spot(doc, line, column, (&target))))
    {
        Buf_add((&out), "]");
        return out;
    }
    while ((doc->text[i] != 0))
    {
        if ((doc->text[i] == '\n'))
        {
            lines = (lines + 1);
        }
        i = (i + 1);
    }
    i = 0;
    while ((i < lines))
    {
        Refs_line(doc, i, name, target, (&out));
        i = (i + 1);
    }
    Buf_add((&out), "]");
    return out;
}

static int Symbols_kind(Decl* decl)
{
    if ((decl->kind == DeclKind_Func))
    {
        return 12;
    }
    if ((decl->kind == DeclKind_Enum))
    {
        return 10;
    }
    if ((decl->kind == DeclKind_Var))
    {
        return 13;
    }
    if ((decl->kind == DeclKind_Struct))
    {
        return 23;
    }
    if ((decl->kind == DeclKind_Alias))
    {
        return 5;
    }
    if ((decl->kind == DeclKind_Macro))
    {
        return 14;
    }
    return 0;
}

static String Symbols_name(Decl* decl)
{
    Buf name = (Buf){ 0 };
    int i = 0;
    if ((decl->kind != DeclKind_Func))
    {
        return decl->name;
    }
    while ((i < decl->path.length))
    {
        if ((i > 0))
        {
            Buf_add((&name), "::");
        }
        Buf_add_str((&name), decl->path.data[i]);
        i = (i + 1);
    }
    return Buf_text(name);
}

static void Symbols_item(Buf* out, Decl* decl, int kind)
{
    if ((out->len > 1))
    {
        Buf_add(out, ",");
    }
    Buf_add(out, "{\"name\":");
    Buf_add_json(out, Symbols_name(decl));
    Buf_add(out, ",\"kind\":");
    Buf_add_int(out, kind);
    Buf_add(out, ",\"location\":");
    Define_location(out, decl->file, decl->line, 0, 0);
    Buf_add(out, "}");
}

Buf Symbols_run(Doc* doc)
{
    Buf out = (Buf){ 0 };
    int i = 0;
    Buf_add((&out), "[");
    while (((doc->unit.kind == MaybeKind_Just) && (i < doc->unit.value.main_len)))
    {
        Decl* decl = (&doc->unit.value.decls.data[i]);
        int kind = Symbols_kind(decl);
        if ((kind > 0))
        {
            Symbols_item((&out), decl, kind);
        }
        i = (i + 1);
    }
    Buf_add((&out), "]");
    return out;
}

static int Signature_open(String before, int* active)
{
    int i = (before.len - 1);
    int depth = 0;
    active[0] = 0;
    while ((i >= 0))
    {
        char c = before.data[i];
        if (((c == ')') || (c == ']')))
        {
            depth = (depth + 1);
        }
        else if ((((c == '(') || (c == '[')) && (depth > 0)))
        {
            depth = (depth - 1);
        }
        else if ((c == '('))
        {
            return i;
        }
        else if (((c == ',') && (depth == 0)))
        {
            active[0] = (active[0] + 1);
        }
        i = (i - 1);
    }
    return (-1);
}

static Dynarr_String Signature_path(String callee)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    if (String_ends(callee, ">"))
    {
        while (((callee.len > 0) && (callee.data[(callee.len - 1)] != '<')))
        {
            callee.len = (callee.len - 1);
        }
        callee.len = (callee.len - 3);
    }
    while ((callee.len > 0))
    {
        String rest = Text_drop_word(callee);
        String part = (String){ .data = (callee.data + rest.len), .len = (callee.len - rest.len), };
        Dynarr_push_String((&path), part);
        callee = rest;
        if ((!String_ends(callee, "::")))
        {
            break;
        }
        callee.len = (callee.len - 2);
    }
    int i = 0;
    while ((i < (path.length / 2)))
    {
        String part = path.data[i];
        path.data[i] = path.data[((path.length - 1) - i)];
        path.data[((path.length - 1) - i)] = part;
        i = (i + 1);
    }
    return path;
}

static void Signature_label(Decl* decl, Buf* label, Buf* params)
{
    int i = 0;
    while ((i < decl->path.length))
    {
        if ((i > 0))
        {
            Buf_add(label, "::");
        }
        Buf_add_str(label, decl->path.data[i]);
        i = (i + 1);
    }
    i = 0;
    while ((i < decl->generics.length))
    {
        if ((i == 0))
        {
            Buf_add(label, "<");
        }
        else
        {
            Buf_add(label, ", ");
        }
        Buf_add_str(label, decl->generics.data[i]);
        i = (i + 1);
    }
    if ((decl->generics.length > 0))
    {
        Buf_add(label, ">");
    }
    Buf_add(label, "(");
    i = 0;
    while ((i < decl->fields.length))
    {
        if ((i > 0))
        {
            Buf_add(label, ", ");
            Buf_add(params, ",");
        }
        Buf_add(params, "{\"label\":[");
        Buf_add_int(params, label->len);
        Type_add_text(decl->fields.data[i].type, label);
        Buf_add(label, " ");
        Buf_add_str(label, decl->fields.data[i].name);
        Buf_add(params, ",");
        Buf_add_int(params, label->len);
        Buf_add(params, "]}");
        i = (i + 1);
    }
    Buf_add(label, ")");
    if ((decl->type.data != 0))
    {
        Buf_add(label, " -> ");
        Type_add_text(decl->type.data[0], label);
    }
}

Buf Signature_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    Buf label = (Buf){ 0 };
    Buf params = (Buf){ 0 };
    String before = String_head(Text_line(doc->text, line), column);
    int active = 0;
    int open = Signature_open(before, (&active));
    int index = (-1);
    if (((open >= 0) && (doc->unit.kind == MaybeKind_Just)))
    {
        Unit unit = doc->unit.value;
        Eval eval = Eval_new(unit.decls, 0, unit.names);
        Dynarr_String path = Signature_path(String_head(before, open));
        index = Eval_find_func((&eval), path);
    }
    if ((index < 0))
    {
        Buf_add((&out), "null");
        return out;
    }
    Signature_label((&doc->unit.value.decls.data[index]), (&label), (&params));
    Buf_add((&out), "{\"signatures\":[{\"label\":");
    Buf_add_json((&out), Buf_text(label));
    Buf_add((&out), ",\"parameters\":[");
    Buf_add_str((&out), Buf_text(params));
    Buf_add((&out), "]}],\"activeSignature\":0,\"activeParameter\":");
    Buf_add_int((&out), active);
    Buf_add((&out), "}");
    return out;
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
    if ((method.kind == MaybeKind_Nothing))
    {
        return;
    }
    if (String_is(method.value, "\"initialize\""))
    {
        Buf result = (Buf){ 0 };
        Buf_add((&result), "{\"capabilities\":{\"textDocumentSync\":1,\"definitionProvider\":true,");
        Buf_add((&result), "\"hoverProvider\":true,\"referencesProvider\":true,\"documentSymbolProvider\":true,");
        Buf_add((&result), "\"signatureHelpProvider\":{\"triggerCharacters\":[\"(\",\",\"]},");
        Buf_add((&result), "\"completionProvider\":{\"triggerCharacters\":[\".\",\":\",\"#\",\"\\\"\",\"/\",\"{\"]}}}");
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
    else if (String_is(method.value, "\"textDocument/hover\""))
    {
        Server_hover(self, body, id.value);
    }
    else if (String_is(method.value, "\"textDocument/references\""))
    {
        Server_refs(self, body, id.value);
    }
    else if (String_is(method.value, "\"textDocument/documentSymbol\""))
    {
        Server_symbols(self, body, id.value);
    }
    else if (String_is(method.value, "\"textDocument/signatureHelp\""))
    {
        Server_signature(self, body, id.value);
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
    else if ((id.kind == MaybeKind_Just))
    {
        Server_respond(id.value, "null");
    }
}

static void Server_changed(Server* self, char* body)
{
    Maybe_String uri = Json_get(body, "uri");
    Maybe_String text = Json_get(body, "text");
    if (((uri.kind == MaybeKind_Nothing) || (text.kind == MaybeKind_Nothing)))
    {
        return;
    }
    Doc* doc = Server_doc(self, uri.value);
    doc->text = Json_text(text.value);
    Unit unit = Unit_check(doc->path, doc->text);
    if (unit.parsed)
    {
        doc->unit = Maybe_just_Unit(unit);
    }
    Publish_diags(doc, unit.diags);
}

static Doc* Server_at(Server* self, char* body, int* line, int* column)
{
    Maybe_String uri = Json_get(body, "uri");
    Maybe_String at_line = Json_get(body, "line");
    Maybe_String at_column = Json_get(body, "character");
    if ((((uri.kind == MaybeKind_Nothing) || (at_line.kind == MaybeKind_Nothing)) || (at_column.kind == MaybeKind_Nothing)))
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

static void Server_hover(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, (&line), (&column));
    if ((doc == 0))
    {
        Server_respond(id, "null");
        return;
    }
    Server_respond(id, Hover_run(doc, line, column).data);
}

static void Server_refs(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, (&line), (&column));
    if ((doc == 0))
    {
        Server_respond(id, "[]");
        return;
    }
    Server_respond(id, Refs_run(doc, line, column).data);
}

static void Server_signature(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, (&line), (&column));
    if ((doc == 0))
    {
        Server_respond(id, "null");
        return;
    }
    Server_respond(id, Signature_run(doc, line, column).data);
}

static void Server_symbols(Server* self, char* body, String id)
{
    Maybe_String uri = Json_get(body, "uri");
    if ((uri.kind == MaybeKind_Nothing))
    {
        Server_respond(id, "[]");
        return;
    }
    Server_respond(id, Symbols_run(Server_doc(self, uri.value)).data);
}

static void Dynarr_push_Decl(Dynarr_Decl* self, Decl value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Decl) * self->capacity);
    }

    self->data[self->length++] = value;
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

static void Dynarr_push_Type(Dynarr_Type* self, Type value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Type) * self->capacity);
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

static Ptr_Expr Mem_Box_Expr(Expr value)
{
    Ptr_Expr ptr = Mem_Alloc_Expr(1);
    ptr.data[0] = value;
    return ptr;
}

static void Dynarr_push_Expr(Dynarr_Expr* self, Expr value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Expr) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_push_FieldInit(Dynarr_FieldInit* self, FieldInit value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(FieldInit) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_push_Stat(Dynarr_Stat* self, Stat value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Stat) * self->capacity);
    }

    self->data[self->length++] = value;
}

static Ptr_Stat Mem_Box_Stat(Stat value)
{
    Ptr_Stat ptr = Mem_Alloc_Stat(1);
    ptr.data[0] = value;
    return ptr;
}

static Ptr_Type Mem_Box_Type(Type value)
{
    Ptr_Type ptr = Mem_Alloc_Type(1);
    ptr.data[0] = value;
    return ptr;
}

static Ptr_Decl Mem_Box_Decl(Decl value)
{
    Ptr_Decl ptr = Mem_Alloc_Decl(1);
    ptr.data[0] = value;
    return ptr;
}

static void Dynarr_push_Attr(Dynarr_Attr* self, Attr value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Attr) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_push_Field(Dynarr_Field* self, Field value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Field) * self->capacity);
    }

    self->data[self->length++] = value;
}

static Maybe_Type Maybe_nothing_Type(void)
{
    return (Maybe_Type){ .kind = MaybeKind_Nothing, };
}

static Maybe_Type Maybe_just_Type(Type value)
{
    return (Maybe_Type){ .kind = MaybeKind_Just, .value = value, };
}

static Ptr_int Mem_Alloc_int(int count)
{
    return (Ptr_int){ .data = (malloc(sizeof(int) * count)), };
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

static void Dynarr_push_charp(Dynarr_charp* self, char* value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(char*) * self->capacity);
    }

    self->data[self->length++] = value;
}

static void Dynarr_push_Use(Dynarr_Use* self, Use value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Use) * self->capacity);
    }

    self->data[self->length++] = value;
}

static Maybe_String Maybe_nothing_String(void)
{
    return (Maybe_String){ .kind = MaybeKind_Nothing, };
}

static Maybe_String Maybe_just_String(String value)
{
    return (Maybe_String){ .kind = MaybeKind_Just, .value = value, };
}

static Maybe_Unit Maybe_nothing_Unit(void)
{
    return (Maybe_Unit){ .kind = MaybeKind_Nothing, };
}

static void Dynarr_push_Doc(Dynarr_Doc* self, Doc value)
{
    if (self->length == self->capacity)
    {
        self->capacity = self->capacity > 0 ? self->capacity * 2 : 4;
        self->data = realloc(self->data, sizeof(Doc) * self->capacity);
    }

    self->data[self->length++] = value;
}

static Maybe_Unit Maybe_just_Unit(Unit value)
{
    return (Maybe_Unit){ .kind = MaybeKind_Just, .value = value, };
}

static Ptr_Expr Mem_Alloc_Expr(int count)
{
    return (Ptr_Expr){ .data = (malloc(sizeof(Expr) * count)), };
}

static Ptr_Stat Mem_Alloc_Stat(int count)
{
    return (Ptr_Stat){ .data = (malloc(sizeof(Stat) * count)), };
}

static Ptr_Type Mem_Alloc_Type(int count)
{
    return (Ptr_Type){ .data = (malloc(sizeof(Type) * count)), };
}

static Ptr_Decl Mem_Alloc_Decl(int count)
{
    return (Ptr_Decl){ .data = (malloc(sizeof(Decl) * count)), };
}

