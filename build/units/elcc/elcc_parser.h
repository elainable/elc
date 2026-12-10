#ifndef ELC_ELCC_PARSER_H
#define ELC_ELCC_PARSER_H

#include <string.h>
#include <ctype.h>
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_mem.h"
#include "elcl_dynarr.h"
#include "elcc_ast.h"
#include "elcc_diag.h"

typedef struct Parser Parser;
typedef struct Lexer Lexer;
typedef struct Token Token;
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Decl
#define ELC_TYPEDEF_Dynarr_Decl
typedef struct Dynarr_Decl Dynarr_Decl;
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

#ifndef ELC_TYPEDEF_Dynarr_Type
#define ELC_TYPEDEF_Dynarr_Type
typedef struct Dynarr_Type Dynarr_Type;
#endif
#ifndef ELC_TYPEDEF_Dynarr_String
#define ELC_TYPEDEF_Dynarr_String
typedef struct Dynarr_String Dynarr_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Expr
#define ELC_TYPEDEF_Dynarr_Expr
typedef struct Dynarr_Expr Dynarr_Expr;
#endif
#ifndef ELC_TYPEDEF_Ptr_Expr
#define ELC_TYPEDEF_Ptr_Expr
typedef struct Ptr_Expr Ptr_Expr;
#endif
#ifndef ELC_TYPEDEF_Dynarr_FieldInit
#define ELC_TYPEDEF_Dynarr_FieldInit
typedef struct Dynarr_FieldInit Dynarr_FieldInit;
#endif
#ifndef ELC_TYPEDEF_Ptr_Stat
#define ELC_TYPEDEF_Ptr_Stat
typedef struct Ptr_Stat Ptr_Stat;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Stat
#define ELC_TYPEDEF_Dynarr_Stat
typedef struct Dynarr_Stat Dynarr_Stat;
#endif
#ifndef ELC_TYPEDEF_Ptr_Type
#define ELC_TYPEDEF_Ptr_Type
typedef struct Ptr_Type Ptr_Type;
#endif
#ifndef ELC_TYPEDEF_Ptr_Decl
#define ELC_TYPEDEF_Ptr_Decl
typedef struct Ptr_Decl Ptr_Decl;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Attr
#define ELC_TYPEDEF_Dynarr_Attr
typedef struct Dynarr_Attr Dynarr_Attr;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Field
#define ELC_TYPEDEF_Dynarr_Field
typedef struct Dynarr_Field Dynarr_Field;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Bound
#define ELC_TYPEDEF_Dynarr_Bound
typedef struct Dynarr_Bound Dynarr_Bound;
#endif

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

#ifndef ELC_STRUCT_Dynarr_Diag
#define ELC_STRUCT_Dynarr_Diag
struct Dynarr_Diag
{
    Diag* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Decl
#define ELC_STRUCT_Dynarr_Decl
struct Dynarr_Decl
{
    Decl* data;
    int length;
    int capacity;
};
#endif

struct Parser
{
    Lexer lexer;
    Token token;
    Token last;
    Dynarr_Diag diags;
    Dynarr_Decl inner;
};

#ifndef ELC_STRUCT_Dynarr_Type
#define ELC_STRUCT_Dynarr_Type
struct Dynarr_Type
{
    Type* data;
    int length;
    int capacity;
};
#endif

#ifndef ELC_STRUCT_Ptr_Expr
#define ELC_STRUCT_Ptr_Expr
struct Ptr_Expr
{
    Expr* data;
};
#endif

#ifndef ELC_STRUCT_Ptr_Stat
#define ELC_STRUCT_Ptr_Stat
struct Ptr_Stat
{
    Stat* data;
};
#endif

#ifndef ELC_STRUCT_Ptr_Type
#define ELC_STRUCT_Ptr_Type
struct Ptr_Type
{
    Type* data;
};
#endif

#ifndef ELC_STRUCT_Ptr_Decl
#define ELC_STRUCT_Ptr_Decl
struct Ptr_Decl
{
    Decl* data;
};
#endif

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

#ifndef ELC_STRUCT_Dynarr_Bound
#define ELC_STRUCT_Dynarr_Bound
struct Dynarr_Bound
{
    Bound* data;
    int length;
    int capacity;
};
#endif

Parser Parser_new(char* src);
void Parser_file(Parser* self, Dynarr_Decl* decls);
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
void Parser_sizes(Parser* self, Dynarr_Expr* sizes, Type* type);
Decl Parser_decl(Parser* self);

#endif
