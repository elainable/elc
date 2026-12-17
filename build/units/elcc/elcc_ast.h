#ifndef ELC_ELCC_AST_H
#define ELC_ELCC_AST_H

#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_mem.h"
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_dynarr.h"

typedef struct Type Type;
#ifndef ELC_TYPEDEF_Dynarr_Type
#define ELC_TYPEDEF_Dynarr_Type
typedef struct Dynarr_Type Dynarr_Type;
#endif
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
    DeclKind_Trait,
    DeclKind_Link,
    DeclKind_Pkg,
} DeclKind;

typedef struct Bound Bound;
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
typedef struct Decl Decl;
#ifndef ELC_TYPEDEF_Dynarr_Attr
#define ELC_TYPEDEF_Dynarr_Attr
typedef struct Dynarr_Attr Dynarr_Attr;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Bound
#define ELC_TYPEDEF_Dynarr_Bound
typedef struct Dynarr_Bound Dynarr_Bound;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Field
#define ELC_TYPEDEF_Dynarr_Field
typedef struct Dynarr_Field Dynarr_Field;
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
    ExprKind_Cast,
    ExprKind_Sizeof,
    ExprKind_ArrayLit,
    ExprKind_Type,
    ExprKind_Try,
    ExprKind_Do,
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
    StatKind_Defer,
    StatKind_Yield,
    StatKind_Directive,
} StatKind;


#ifndef ELC_STRUCT_Dynarr_Type
#define ELC_STRUCT_Dynarr_Type
struct Dynarr_Type
{
    Type* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Type
{
    String name;
    Dynarr_Type args;
    int is_ptr;
    int is_const;
};

struct Bound
{
    String name;
    String trait;
};

#ifndef ELC_STRUCT_Dynarr_String
#define ELC_STRUCT_Dynarr_String
struct Dynarr_String
{
    String* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Expr
#define ELC_STRUCT_Dynarr_Expr
struct Dynarr_Expr
{
    Expr* data;
    int len;
    int cap;
    Alloc alloc;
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
    Dynarr_Expr sizes;
    int is_anon;
};

#ifndef ELC_STRUCT_Dynarr_Attr
#define ELC_STRUCT_Dynarr_Attr
struct Dynarr_Attr
{
    Attr* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Bound
#define ELC_STRUCT_Dynarr_Bound
struct Dynarr_Bound
{
    Bound* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Field
#define ELC_STRUCT_Dynarr_Field
struct Dynarr_Field
{
    Field* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Decl
{
    DeclKind kind;
    int line;
    char* file;
    char* unit;
    String ns;
    String import;
    int is_alias;
    String alias_ns;
    char* alias_file;
    int is_c;
    int is_static;
    Dynarr_Attr attrs;
    String name;
    String code;
    int is_union;
    int has_params;
    int is_variadic;
    int is_elc;
    int is_lambda;
    int is_macro;
    Dynarr_String path;
    Dynarr_String names;
    Dynarr_String generics;
    Dynarr_Bound bounds;
    String trait;
    Dynarr_Field fields;
    Type* type;
    Dynarr_Expr sizes;
    Expr* body;
};

struct FieldInit
{
    String name;
    Expr* value;
};

#ifndef ELC_STRUCT_Dynarr_FieldInit
#define ELC_STRUCT_Dynarr_FieldInit
struct Dynarr_FieldInit
{
    FieldInit* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Stat
#define ELC_STRUCT_Dynarr_Stat
struct Dynarr_Stat
{
    Stat* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Expr
{
    ExprKind kind;
    int line;
    String span;
    String text;
    Expr* lhs;
    Expr* rhs;
    Expr* other;
    Dynarr_String path;
    Dynarr_Type types;
    Dynarr_Expr args;
    Dynarr_FieldInit fields;
    Dynarr_Stat stats;
};

struct Stat
{
    StatKind kind;
    int line;
    Expr* expr;
    Decl* decl;
    String text;
    Expr* body;
    Stat* init;
    Expr* step;
    Stat* other;
};

int Decl_is_c_header(Decl* self);

#endif
