#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include <dirent.h>
#include <sys/stat.h>
#include <ctype.h>
#include <glob.h>
#include <unistd.h>
#include <strings.h>

typedef struct Server Server;
#ifndef ELC_TYPEDEF_Dynarr_Doc
#define ELC_TYPEDEF_Dynarr_Doc
typedef struct Dynarr_Doc Dynarr_Doc;
#endif
typedef struct Doc Doc;
typedef struct Alloc Alloc;
#ifndef ELC_TYPEDEF_func_voidp_voidp_voidp_long_long
#define ELC_TYPEDEF_func_voidp_voidp_voidp_long_long
typedef void* (*func_voidp_voidp_voidp_long_long)(void*, void*, long, long);
#endif
#ifndef ELC_TYPEDEF_Dynarr_charp
#define ELC_TYPEDEF_Dynarr_charp
typedef struct Dynarr_charp Dynarr_charp;
#endif
typedef enum
{
    MaybeKind_Just,
    MaybeKind_Nothing,
} MaybeKind;

typedef enum
{
    ResultKind_Success,
    ResultKind_Fail,
} ResultKind;

typedef struct String String;
#ifndef ELC_TYPEDEF_Maybe_long
#define ELC_TYPEDEF_Maybe_long
typedef struct Maybe_long Maybe_long;
#endif
#ifndef ELC_TYPEDEF_Maybe_double
#define ELC_TYPEDEF_Maybe_double
typedef struct Maybe_double Maybe_double;
#endif
typedef struct Buf Buf;
typedef struct Use Use;
typedef struct Unit Unit;
#ifndef ELC_TYPEDEF_Dynarr_Decl
#define ELC_TYPEDEF_Dynarr_Decl
typedef struct Dynarr_Decl Dynarr_Decl;
#endif
typedef struct Decl Decl;
#ifndef ELC_TYPEDEF_HashMap_String_Dynarr_int
#define ELC_TYPEDEF_HashMap_String_Dynarr_int
typedef struct HashMap_String_Dynarr_int HashMap_String_Dynarr_int;
#endif
#ifndef ELC_TYPEDEF_Dynarr_String
#define ELC_TYPEDEF_Dynarr_String
typedef struct Dynarr_String Dynarr_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Dynarr_int
#define ELC_TYPEDEF_Dynarr_Dynarr_int
typedef struct Dynarr_Dynarr_int Dynarr_Dynarr_int;
#endif
#ifndef ELC_TYPEDEF_Dynarr_int
#define ELC_TYPEDEF_Dynarr_int
typedef struct Dynarr_int Dynarr_int;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
typedef struct Diag Diag;
#ifndef ELC_TYPEDEF_Dynarr_NsAlias
#define ELC_TYPEDEF_Dynarr_NsAlias
typedef struct Dynarr_NsAlias Dynarr_NsAlias;
#endif
typedef struct NsAlias NsAlias;
#ifndef ELC_TYPEDEF_Dynarr_Use
#define ELC_TYPEDEF_Dynarr_Use
typedef struct Dynarr_Use Dynarr_Use;
#endif
#ifndef ELC_TYPEDEF_HashSet_String
#define ELC_TYPEDEF_HashSet_String
typedef struct HashSet_String HashSet_String;
#endif
#ifndef ELC_TYPEDEF_HashMap_String_char
#define ELC_TYPEDEF_HashMap_String_char
typedef struct HashMap_String_char HashMap_String_char;
#endif
#ifndef ELC_TYPEDEF_Dynarr_char
#define ELC_TYPEDEF_Dynarr_char
typedef struct Dynarr_char Dynarr_char;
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
#ifndef ELC_TYPEDEF_Maybe_Type
#define ELC_TYPEDEF_Maybe_Type
typedef struct Maybe_Type Maybe_Type;
#endif
typedef struct Expr Expr;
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
    DeclKind_Trait,
    DeclKind_Link,
    DeclKind_Pkg,
} DeclKind;

typedef struct Bound Bound;
typedef struct Attr Attr;
#ifndef ELC_TYPEDEF_Dynarr_Expr
#define ELC_TYPEDEF_Dynarr_Expr
typedef struct Dynarr_Expr Dynarr_Expr;
#endif
typedef struct Field Field;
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

typedef struct CName CName;
#ifndef ELC_TYPEDEF_Dynarr_CName
#define ELC_TYPEDEF_Dynarr_CName
typedef struct Dynarr_CName Dynarr_CName;
#endif
typedef struct Clash Clash;
#ifndef ELC_TYPEDEF_HashMap_String_String
#define ELC_TYPEDEF_HashMap_String_String
typedef struct HashMap_String_String HashMap_String_String;
#endif
#ifndef ELC_TYPEDEF_HashMap_String_int
#define ELC_TYPEDEF_HashMap_String_int
typedef struct HashMap_String_int HashMap_String_int;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Clash
#define ELC_TYPEDEF_Dynarr_Clash
typedef struct Dynarr_Clash Dynarr_Clash;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Maybe_Type
#define ELC_TYPEDEF_Dynarr_Maybe_Type
typedef struct Dynarr_Maybe_Type Dynarr_Maybe_Type;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Statp
#define ELC_TYPEDEF_Dynarr_Statp
typedef struct Dynarr_Statp Dynarr_Statp;
#endif
typedef struct CReader CReader;
#ifndef ELC_TYPEDEF_Dynarr_CToken
#define ELC_TYPEDEF_Dynarr_CToken
typedef struct Dynarr_CToken Dynarr_CToken;
#endif
typedef struct CToken CToken;
typedef struct NsNames NsNames;
typedef struct NsPass NsPass;
#ifndef ELC_TYPEDEF_Dynarr_NsNames
#define ELC_TYPEDEF_Dynarr_NsNames
typedef struct Dynarr_NsNames Dynarr_NsNames;
#endif
#ifndef ELC_TYPEDEF_Maybe_String
#define ELC_TYPEDEF_Maybe_String
typedef struct Maybe_String Maybe_String;
#endif
#ifndef ELC_TYPEDEF_HashMap_String_charp
#define ELC_TYPEDEF_HashMap_String_charp
typedef struct HashMap_String_charp HashMap_String_charp;
#endif
#ifndef ELC_TYPEDEF_Maybe_charp
#define ELC_TYPEDEF_Maybe_charp
typedef struct Maybe_charp Maybe_charp;
#endif
#ifndef ELC_TYPEDEF_HashMap_String_CReader
#define ELC_TYPEDEF_HashMap_String_CReader
typedef struct HashMap_String_CReader HashMap_String_CReader;
#endif
#ifndef ELC_TYPEDEF_Dynarr_CReader
#define ELC_TYPEDEF_Dynarr_CReader
typedef struct Dynarr_CReader Dynarr_CReader;
#endif
#ifndef ELC_TYPEDEF_Maybe_CReader
#define ELC_TYPEDEF_Maybe_CReader
typedef struct Maybe_CReader Maybe_CReader;
#endif
typedef struct Pre Pre;
#ifndef ELC_TYPEDEF_Dynarr_Macro
#define ELC_TYPEDEF_Dynarr_Macro
typedef struct Dynarr_Macro Dynarr_Macro;
#endif
typedef struct Macro Macro;
#ifndef ELC_TYPEDEF_Dynarr_CFile
#define ELC_TYPEDEF_Dynarr_CFile
typedef struct Dynarr_CFile Dynarr_CFile;
#endif
typedef struct CFile CFile;
typedef enum
{
    PKind_Ident,
    PKind_Number,
    PKind_Str,
    PKind_Char,
    PKind_Punct,
    PKind_Newline,
} PKind;

typedef struct PTok PTok;
#ifndef ELC_TYPEDEF_Dynarr_PTok
#define ELC_TYPEDEF_Dynarr_PTok
typedef struct Dynarr_PTok Dynarr_PTok;
#endif
typedef enum
{
    Cond_Off,
    Cond_On,
    Cond_Done,
    Cond_Waiting,
} Cond;

#ifndef ELC_TYPEDEF_Dynarr_Cond
#define ELC_TYPEDEF_Dynarr_Cond
typedef struct Dynarr_Cond Dynarr_Cond;
#endif
#ifndef ELC_TYPEDEF_Maybe_int
#define ELC_TYPEDEF_Maybe_int
typedef struct Maybe_int Maybe_int;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Dynarr_PTok
#define ELC_TYPEDEF_Dynarr_Dynarr_PTok
typedef struct Dynarr_Dynarr_PTok Dynarr_Dynarr_PTok;
#endif
#ifndef ELC_TYPEDEF_Dynarr_CDeclarator
#define ELC_TYPEDEF_Dynarr_CDeclarator
typedef struct Dynarr_CDeclarator Dynarr_CDeclarator;
#endif
typedef struct CDeclarator CDeclarator;
typedef struct Inst Inst;
typedef struct Transpiler Transpiler;
#ifndef ELC_TYPEDEF_Dynarr_Inst
#define ELC_TYPEDEF_Dynarr_Inst
typedef struct Dynarr_Inst Dynarr_Inst;
#endif
#ifndef ELC_TYPEDEF_Maybe_Unit
#define ELC_TYPEDEF_Maybe_Unit
typedef struct Maybe_Unit Maybe_Unit;
#endif
typedef struct Spot Spot;
typedef struct Place Place;
#ifndef ELC_TYPEDEF_Dynarr_Place
#define ELC_TYPEDEF_Dynarr_Place
typedef struct Dynarr_Place Dynarr_Place;
#endif
#ifndef ELC_TYPEDEF_Slice_String
#define ELC_TYPEDEF_Slice_String
typedef struct Slice_String Slice_String;
#endif
#ifndef ELC_TYPEDEF_Maybe_PTok
#define ELC_TYPEDEF_Maybe_PTok
typedef struct Maybe_PTok Maybe_PTok;
#endif
#ifndef ELC_TYPEDEF_Slice_PTok
#define ELC_TYPEDEF_Slice_PTok
typedef struct Slice_PTok Slice_PTok;
#endif
#ifndef ELC_TYPEDEF_Slice_charp
#define ELC_TYPEDEF_Slice_charp
typedef struct Slice_charp Slice_charp;
#endif
#ifndef ELC_TYPEDEF_Slice_Var
#define ELC_TYPEDEF_Slice_Var
typedef struct Slice_Var Slice_Var;
#endif

struct Alloc
{
    func_voidp_voidp_voidp_long_long resize;
    void* ctx;
};

#ifndef ELC_STRUCT_Dynarr_Doc
#define ELC_STRUCT_Dynarr_Doc
struct Dynarr_Doc
{
    Doc* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_charp
#define ELC_STRUCT_Dynarr_charp
struct Dynarr_charp
{
    char** data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Server
{
    Dynarr_Doc docs;
    Dynarr_charp roots;
};

struct String
{
    char* data;
    int len;
};

#ifndef ELC_STRUCT_Maybe_long
#define ELC_STRUCT_Maybe_long
struct Maybe_long
{
    MaybeKind kind;
    long value;
};
#endif

#ifndef ELC_STRUCT_Maybe_double
#define ELC_STRUCT_Maybe_double
struct Maybe_double
{
    MaybeKind kind;
    double value;
};
#endif

struct Buf
{
    char* data;
    int len;
    int cap;
    Alloc alloc;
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
    int len;
    int cap;
    Alloc alloc;
};
#endif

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

#ifndef ELC_STRUCT_Dynarr_Dynarr_int
#define ELC_STRUCT_Dynarr_Dynarr_int
struct Dynarr_Dynarr_int
{
    Dynarr_int* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_int
#define ELC_STRUCT_Dynarr_int
struct Dynarr_int
{
    int* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_HashMap_String_Dynarr_int
#define ELC_STRUCT_HashMap_String_Dynarr_int
struct HashMap_String_Dynarr_int
{
    Dynarr_String keys;
    Dynarr_Dynarr_int values;
    Dynarr_int next;
    Dynarr_int heads;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Diag
#define ELC_STRUCT_Dynarr_Diag
struct Dynarr_Diag
{
    Diag* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_NsAlias
#define ELC_STRUCT_Dynarr_NsAlias
struct Dynarr_NsAlias
{
    NsAlias* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Use
#define ELC_STRUCT_Dynarr_Use
struct Dynarr_Use
{
    Use* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Unit
{
    Dynarr_Decl decls;
    HashMap_String_Dynarr_int names;
    int main_len;
    Dynarr_Diag diags;
    Dynarr_charp seen;
    Dynarr_charp texts;
    Dynarr_charp units;
    char* unit;
    Dynarr_String spaces;
    String ns;
    String from_ns;
    Dynarr_NsAlias aliases;
    Dynarr_Use uses;
    char* lib;
    char* prelude;
    int parsed;
};

#ifndef ELC_STRUCT_Dynarr_char
#define ELC_STRUCT_Dynarr_char
struct Dynarr_char
{
    char* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_HashMap_String_char
#define ELC_STRUCT_HashMap_String_char
struct HashMap_String_char
{
    Dynarr_String keys;
    Dynarr_char values;
    Dynarr_int next;
    Dynarr_int heads;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_HashSet_String
#define ELC_STRUCT_HashSet_String
struct HashSet_String
{
    HashMap_String_char map;
};
#endif

struct NsAlias
{
    String name;
    String target;
    char* file;
    HashSet_String names;
};

#ifndef ELC_STRUCT_Dynarr_Var
#define ELC_STRUCT_Dynarr_Var
struct Dynarr_Var
{
    Var* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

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

#ifndef ELC_STRUCT_Maybe_Type
#define ELC_STRUCT_Maybe_Type
struct Maybe_Type
{
    MaybeKind kind;
    Type value;
};
#endif

struct Eval
{
    Dynarr_Decl decls;
    HashMap_String_Dynarr_int names;
    int has_c;
    Dynarr_Var vars;
    Decl* current;
    char* file;
    Dynarr_Type args;
    int check_len;
    Dynarr_Diag diags;
    int stop_line;
    Dynarr_Var seen;
    int in_defer;
    int jump_out;
    int scope;
    int body_scope;
    int cond_depth;
    int try_ok;
    int in_for_init;
    int in_do;
    Maybe_Type do_type;
    int do_jump;
    Expr* do_here;
    int macro_depth;
    Type want;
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
    Dynarr_String owner;
    int lambdas;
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

struct Bound
{
    String name;
    String trait;
};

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

struct CName
{
    int index;
    String name;
    String c_name;
};

struct Clash
{
    CName at;
    CName other;
};

#ifndef ELC_STRUCT_HashMap_String_String
#define ELC_STRUCT_HashMap_String_String
struct HashMap_String_String
{
    Dynarr_String keys;
    Dynarr_String values;
    Dynarr_int next;
    Dynarr_int heads;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_CName
#define ELC_STRUCT_Dynarr_CName
struct Dynarr_CName
{
    CName* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_HashMap_String_int
#define ELC_STRUCT_HashMap_String_int
struct HashMap_String_int
{
    Dynarr_String keys;
    Dynarr_int values;
    Dynarr_int next;
    Dynarr_int heads;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Clash
#define ELC_STRUCT_Dynarr_Clash
struct Dynarr_Clash
{
    Clash* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Maybe_Type
#define ELC_STRUCT_Dynarr_Maybe_Type
struct Dynarr_Maybe_Type
{
    Maybe_Type* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Var
{
    Maybe_Type type;
    String name;
    int line;
    int in_cond;
};

#ifndef ELC_STRUCT_Dynarr_Statp
#define ELC_STRUCT_Dynarr_Statp
struct Dynarr_Statp
{
    Stat** data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_CToken
#define ELC_STRUCT_Dynarr_CToken
struct Dynarr_CToken
{
    CToken* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct CReader
{
    Dynarr_CToken tokens;
    Dynarr_Decl decls;
    int found;
};

struct NsNames
{
    String ns;
    HashSet_String types;
    HashSet_String values;
    int is_c;
};

#ifndef ELC_STRUCT_Dynarr_NsNames
#define ELC_STRUCT_Dynarr_NsNames
struct Dynarr_NsNames
{
    NsNames* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct NsPass
{
    HashSet_String imports;
    HashMap_String_String uses;
    Dynarr_NsAlias aliases;
    Dynarr_NsNames spaces;
    HashSet_String c_types;
    HashMap_String_String c_first;
    Decl* decl;
    NsNames* own;
    HashSet_String locals;
};

#ifndef ELC_STRUCT_Maybe_String
#define ELC_STRUCT_Maybe_String
struct Maybe_String
{
    MaybeKind kind;
    String value;
};
#endif

#ifndef ELC_STRUCT_HashMap_String_charp
#define ELC_STRUCT_HashMap_String_charp
struct HashMap_String_charp
{
    Dynarr_String keys;
    Dynarr_charp values;
    Dynarr_int next;
    Dynarr_int heads;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Maybe_charp
#define ELC_STRUCT_Maybe_charp
struct Maybe_charp
{
    MaybeKind kind;
    char* value;
};
#endif

struct CToken
{
    Token token;
    char* file;
    int line;
};

#ifndef ELC_STRUCT_Dynarr_CReader
#define ELC_STRUCT_Dynarr_CReader
struct Dynarr_CReader
{
    CReader* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_HashMap_String_CReader
#define ELC_STRUCT_HashMap_String_CReader
struct HashMap_String_CReader
{
    Dynarr_String keys;
    Dynarr_CReader values;
    Dynarr_int next;
    Dynarr_int heads;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Maybe_CReader
#define ELC_STRUCT_Maybe_CReader
struct Maybe_CReader
{
    MaybeKind kind;
    CReader value;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Macro
#define ELC_STRUCT_Dynarr_Macro
struct Dynarr_Macro
{
    Macro* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_CFile
#define ELC_STRUCT_Dynarr_CFile
struct Dynarr_CFile
{
    CFile* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Pre
{
    Dynarr_charp dirs;
    Dynarr_Macro macros;
    HashMap_String_int names;
    Dynarr_CFile files;
    Dynarr_CToken out;
    int depth;
};

struct PTok
{
    PKind kind;
    String text;
    int line;
    int painted;
};

#ifndef ELC_STRUCT_Dynarr_PTok
#define ELC_STRUCT_Dynarr_PTok
struct Dynarr_PTok
{
    PTok* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct CFile
{
    char* path;
    int dir;
    Dynarr_PTok toks;
    String guard;
    int once;
};

#ifndef ELC_STRUCT_Dynarr_Cond
#define ELC_STRUCT_Dynarr_Cond
struct Dynarr_Cond
{
    Cond* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Macro
{
    String name;
    Dynarr_String params;
    int has_params;
    int is_variadic;
    Dynarr_PTok body;
    char* file;
    int line;
    int gone;
};

#ifndef ELC_STRUCT_Maybe_int
#define ELC_STRUCT_Maybe_int
struct Maybe_int
{
    MaybeKind kind;
    int value;
};
#endif

#ifndef ELC_STRUCT_Dynarr_Dynarr_PTok
#define ELC_STRUCT_Dynarr_Dynarr_PTok
struct Dynarr_Dynarr_PTok
{
    Dynarr_PTok* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Dynarr_CDeclarator
#define ELC_STRUCT_Dynarr_CDeclarator
struct Dynarr_CDeclarator
{
    CDeclarator* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct CDeclarator
{
    int at;
    Type type;
};

struct Inst
{
    Decl* decl;
    Dynarr_Type args;
};

#ifndef ELC_STRUCT_Dynarr_Inst
#define ELC_STRUCT_Dynarr_Inst
struct Dynarr_Inst
{
    Inst* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

struct Transpiler
{
    Eval eval;
    char* unit;
    Dynarr_charp deps;
    Buf includes;
    Buf types;
    Buf structs;
    Buf protos;
    Buf locals;
    Buf globals;
    Buf bodies;
    Buf* out;
    Dynarr_String done;
    Dynarr_String typedefs;
    Dynarr_Type pending;
    Dynarr_Inst insts;
    int indent;
    int lines;
    Dynarr_Stat defers;
    int break_at;
    int continue_at;
    Expr* call;
    int bare;
    int tries;
    String do_name;
    Type do_type;
    HashMap_String_String decl_names;
    HashMap_String_String made;
    Dynarr_String clashes;
    Dynarr_Diag diags;
    char* at_file;
    int at_line;
};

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
    String type;
};

struct Place
{
    char* path;
    int line;
    int start;
    int end;
};

#ifndef ELC_STRUCT_Dynarr_Place
#define ELC_STRUCT_Dynarr_Place
struct Dynarr_Place
{
    Place* data;
    int len;
    int cap;
    Alloc alloc;
};
#endif

#ifndef ELC_STRUCT_Slice_String
#define ELC_STRUCT_Slice_String
struct Slice_String
{
    String* data;
    int len;
};
#endif

#ifndef ELC_STRUCT_Maybe_PTok
#define ELC_STRUCT_Maybe_PTok
struct Maybe_PTok
{
    MaybeKind kind;
    PTok value;
};
#endif

#ifndef ELC_STRUCT_Slice_PTok
#define ELC_STRUCT_Slice_PTok
struct Slice_PTok
{
    PTok* data;
    int len;
};
#endif

#ifndef ELC_STRUCT_Slice_charp
#define ELC_STRUCT_Slice_charp
struct Slice_charp
{
    char** data;
    int len;
};
#endif

#ifndef ELC_STRUCT_Slice_Var
#define ELC_STRUCT_Slice_Var
struct Slice_Var
{
    Var* data;
    int len;
};
#endif

int main(void);
String String_from_c(char* text);
int String_is(String self, char* text);
int String_eq(String self, String other);
int String_cmp(String self, String other);
int String_hash(String self);
String String_head(String self, int n);
int String_starts(String self, String head);
int String_ends(String self, char* tail);
int String_has(String self, char c);
int int_hash(int self);
int long_hash(long self);
int char_hash(char self);
int int_eq(int self, int other);
int long_eq(long self, long other);
int char_eq(char self, char other);
int double_eq(double self, double other);
int int_cmp(int self, int other);
int long_cmp(long self, long other);
int char_cmp(char self, char other);
int double_cmp(double self, double other);
int String_find(String self, String part);
String String_sub(String self, int start, int end);
String String_trim(String self);
String String_cut(String* rest, char sep);
int String_is_any(String self, char* words);
String String_dup(String self);
char* String_to_c(String self);
Maybe_long String_to_long(String self);
Maybe_double String_to_double(String self);
String String_format(char* format, ...);
void* Alloc_resize(Alloc self, void* old, long old_size, long size);
void Mem_free(void* at);
void Buf_add_char(Buf* self, char c);
void Buf_add_str(Buf* self, String text);
void Buf_add(Buf* self, char* text);
void Buf_add_int(Buf* self, int value);
void Buf_addf(Buf* self, char* format, ...);
String Buf_text(Buf self);
void Buf_clear(Buf* self);
void Buf_free(Buf* self);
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
int Decl_is_c_header(Decl* self);
String Diag_message(Diag self);
int Diag_where(char* text, char* at, int* line, int* column);
int Diag_column(Diag self, char* text);
Lexer Lexer_new(char* src);
void Lexer_stop(Lexer* self);
void Lexer_fail(Lexer* self, char* msg);
int Lexer_is_float(String text);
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
String Ns_name(String ns, String name);
void Parser_names(Parser* self, Dynarr_String* list);
Expr Parser_expr(Parser* self);
Expr Parser_inline_c(Parser* self);
Stat Parser_stat(Parser* self);
Expr Parser_block(Parser* self);
void Parser_sizes(Parser* self, Dynarr_Expr* sizes, Type* type);
Decl Parser_decl(Parser* self);
Eval Eval_new(Dynarr_Decl decls, int check_len, HashMap_String_Dynarr_int names);
int Eval_run(Eval* self);
void Eval_error(Eval* self, int line, String span, char* msg, String name);
char* Eval_count_text(int n);
char* Eval_at_least_text(int n);
void Eval_expected(Eval* self, int line, String span, char* msg, String want, String got);
void Eval_count(Eval* self, int line, String span, char* msg, String name, char* want, int got);
void Eval_mismatch(Eval* self, int line, String span, Type want, Type got);
void Eval_check(Eval* self, int line, String span, Maybe_Type want, Maybe_Type got);
Type Type_named(char* name);
int Type_is_number(Type self);
int Type_rank(Type self);
Type Type_promote(Type self);
int Type_is_void_ptr(Type self);
int Type_same(Type self, Type other);
int Type_is_func(Type self);
void Type_add_text(Type self, Buf* out);
String Type_text(Type self);
Maybe_Type Type_subst(Type self, Dynarr_String names, Dynarr_Type args);
Maybe_Type Type_erase(Type self, Dynarr_String names);
Maybe_Type Eval_resolve(Eval* self, Type type);
void Eval_type_ok(Eval* self, Type type, int line);
void Eval_not_bound(Eval* self, int line, String span, Type type, String trait);
Type Eval_unalias(Eval* self, Type type);
Type Eval_expand(Eval* self, Type type);
Maybe_Type Eval_unalias_maybe(Eval* self, Maybe_Type type);
HashMap_String_Dynarr_int Names_new(Dynarr_Decl decls);
Dynarr_int Names_of(HashMap_String_Dynarr_int* names, String name);
int Eval_find(Eval* self, DeclKind kind, String name);
int Eval_find_func(Eval* self, Dynarr_String path);
int Eval_find_macro(Eval* self, Dynarr_String path);
int Eval_is_enum_member(Eval* self, String name, String member);
String Ns_c_name(String name, int keep);
String Eval_c_name(Eval* self, String name);
String Eval_decl_c_name(Decl* decl, String name);
void Eval_unknown(Eval* self, int line, String span, char* msg, Dynarr_String path);
void Eval_unknown_type(Eval* self, int line, String name);
HashMap_String_String Eval_c_name_map(Eval* self);
void Eval_unique(Eval* self);
int Eval_find_call(Eval* self, Dynarr_String path);
int Eval_has_impl(Eval* self, String trait, Type type);
void Eval_bounds_ok(Eval* self, Expr* callee, Decl* func, Dynarr_Type args);
void Eval_impl_func(Eval* self, Decl* decl, int index);
Maybe_Type Eval_trait_self(Eval* self, Expr* call, Decl* member);
int Eval_trait_impl(Eval* self, Expr* call, Decl* member);
Dynarr_Type Eval_type_args(Eval* self, Expr* callee, Decl* func, Dynarr_Maybe_Type got);
void Eval_want_args(Eval* self, Expr* callee, Decl* func, Dynarr_Type* args, Type want);
void Eval_generic_args_ok(Eval* self, Expr* expr, Decl* func, Dynarr_Maybe_Type got, Dynarr_Type args);
Maybe_Type Eval_ret_type(Eval* self, Decl* func, Dynarr_Type args);
void Eval_infer_ok(Eval* self, Expr* callee, Decl* func, Dynarr_Type args);
String Inline_value(String code);
void Eval_inline_value(Eval* self, Expr* expr);
void Eval_push_var(Eval* self, Maybe_Type type, String name, int line);
int Eval_find_var(Eval* self, String name);
void Eval_declare_ok(Eval* self, String name, int line);
void Eval_snapshot(Eval* self, int line);
Maybe_Type Eval_expr_to(Eval* self, Expr* expr, Type want);
Maybe_Type Eval_expr(Eval* self, Expr* expr);
int Eval_type_path(Eval* self, Expr* expr);
void Eval_writable(Eval* self, Expr* target, Maybe_Type type);
Type Eval_func_type(Decl* decl);
void Eval_format_ok(Eval* self, Expr* expr, Decl* func, String name, Dynarr_Maybe_Type types);
Maybe_Type Eval_field_type(Eval* self, Type owner, String name, int line);
int Eval_anon_of(Eval* self, Decl* decl, String name);
int Eval_index_func(Eval* self, Type type);
Maybe_Type Eval_block(Eval* self, Expr* expr);
void Eval_directives_ok(Eval* self, Expr* block);
int Eval_try_kind(Type type);
Maybe_Type Eval_try_expr(Eval* self, Expr* expr);
Maybe_Type Eval_stat(Eval* self, Stat* stat);
Expr* Eval_do_place(Eval* self, Stat* stat);
Maybe_Type Eval_do_expr(Eval* self, Expr* expr, Type want);
Type Eval_gives(Eval* self);
void Eval_struct_decl(Eval* self, Decl* decl);
void Eval_func(Eval* self, Decl* decl);
char* Unit_lower(String name);
void Unit_load(Unit* self, char* path, char* text, int is_main);
int Unit_open(Unit* self, char* path);
void Unit_name_spaces(Unit* self);
Dynarr_charp Unit_module_dirs(void);
char* Unit_module_path(char* lib, String name);
Dynarr_charp Unit_names(Unit* self);
Dynarr_charp Unit_deps(Unit* self, char* unit);
void Unit_name_rest(Unit* self, char* name);
Dynarr_charp Unit_link_flags(void);
CReader CReader_header(String name);
void CReader_add(CReader* self, Decl decl);
int CReader_find(CReader* self, DeclKind kind, String name);
Dynarr_PTok CLex_all(char* text);
PTok CLex_make(String text, int line);
void Pre_add_dir(char* dir);
Dynarr_charp Pre_dirs(void);
int Pre_exists(char* path);
void Pre_flags(char* path);
Pre Pre_new(void);
int Pre_include_name(Pre* self, String name, char* from, int next);
int Pre_macro(Pre* self, String name);
void Pre_undef(Pre* self, String name);
void Pre_define(Pre* self, Dynarr_PTok line, char* file);
void Pre_add_define(char* def);
void Pre_clear_defines(void);
Dynarr_PTok Pre_expand(Pre* self, Dynarr_PTok toks, Dynarr_String active);
int Pre_eval(Pre* self, Dynarr_PTok line);
long If_cond(Dynarr_PTok toks, int* at);
String CReader_text(CReader* self, int i);
int CReader_is(CReader* self, int i, char* text);
int CReader_is_ident(CReader* self, int i);
int CReader_find_at(CReader* self, int start, int end, char* text);
int CReader_closing(CReader* self, int open);
void CReader_read(CReader* self);
String CReader_tag(CReader* self, int keyword);
Type CReader_type(CReader* self, int start, int end);
int CReader_name_at(CReader* self, int start, int end);
void CReader_decl(CReader* self, int start, int end);
int CReader_body(CReader* self, int start, int end);
void CReader_members(CReader* self, int open, int close);
void CReader_global(CReader* self, int name, Type type);
void CReader_fields(CReader* self, int start, int end, int index);
Dynarr_int CReader_commas(CReader* self, int start, int end);
Dynarr_CDeclarator CReader_names(CReader* self, int start, int end, Dynarr_int commas);
void CReader_func(CReader* self, int start, int paren);
Type CReader_param_type(CReader* self, int start, int end, int* name);
Maybe_Type CReader_func_ptr(CReader* self, int start, int end, int* name);
void CReader_alias(CReader* self, int name, Type type);
void CReader_typedef(CReader* self, int start, int end);
void CReader_macros(CReader* self, Pre* pre);
void CReader_macro_fields(CReader* self, Pre* pre);
Transpiler Transpiler_new(Unit* unit);
void Transpiler_write(Transpiler* self);
String Transpiler_run(Transpiler* self);
void Type_mangle(Type self, Buf* out);
void Transpiler_func_name(Buf* out, Decl* decl, Dynarr_Type args);
int Transpiler_is_done(Transpiler* self, String name);
void Transpiler_ctype(Transpiler* self, Type type);
void Transpiler_type(Transpiler* self, Type type);
void Transpiler_declare(Transpiler* self, Type type);
void Transpiler_ensure(Transpiler* self, Type type);
void Transpiler_enum_decl(Transpiler* self, Decl* decl);
void Transpiler_func(Transpiler* self, Decl* decl, Dynarr_Type args);
void Transpiler_request(Transpiler* self, Decl* decl, Dynarr_Type args);
void Transpiler_raw(Transpiler* self, String code);
void Transpiler_stat(Transpiler* self, Stat* stat);
void Transpiler_line(Transpiler* self, int line);
void Transpiler_line_alone(Transpiler* self, int line);
void Transpiler_block(Transpiler* self, Expr* expr);
void Transpiler_declarator(Transpiler* self, Type type, String name, Dynarr_Expr sizes);
void Transpiler_sizes(Transpiler* self, Dynarr_Expr sizes);
void Transpiler_run_defers(Transpiler* self, int from);
void Transpiler_tries(Transpiler* self, Expr* expr);
void Transpiler_try_value(Transpiler* self, Expr* expr);
Maybe_Type Transpiler_kept(Transpiler* self, Maybe_Type type);
int Transpiler_do_stat(Transpiler* self, Stat* stat);
void Transpiler_expr(Transpiler* self, Expr* expr);
void Transpiler_value(Transpiler* self, Expr* expr);
void Transpiler_path(Transpiler* self, Expr* expr);
void Transpiler_member(Transpiler* self, Expr* expr);
void Transpiler_struct_lit(Transpiler* self, Expr* expr);
String Transpiler_header(Transpiler* self, char* name);
String Transpiler_source(Transpiler* self, char* name);
void Transpiler_made(Transpiler* self, String c_name, String name);
void Transpiler_made_func(Transpiler* self, String c_name, Decl* decl, Dynarr_Type args);
void Transpiler_at(Transpiler* self, char* file, int line);
char* Io_read(void);
void Io_send(Buf* body);
Maybe_String Json_get(char* json, char* key);
char* Json_text(String raw);
void Publish_diags(Doc* doc, Dynarr_Diag diags);
String Text_line(char* text, int line);
int Text_units(String line, int bytes);
int Text_bytes(String line, int units);
int Text_int(String raw);
int Text_depth(char* text, int line);
int Text_is_word(char c);
String Text_drop_word(String self);
int Text_word_start(String self, int column);
int Text_word_end(String self, int column);
String Text_chain(String self);
String Text_part(String self, int index);
String Text_receiver(String self);
String Text_literal_type(char* text, char* at);
Doc* Server_doc(Server* self, String uri);
Doc Server_file(Server* self, char* path);
Eval Look_eval(Doc* doc, int line);
int Look_var(Eval* eval, String name);
Decl* Look_struct_of(Eval* eval, String text);
Decl* Look_literal(Eval* eval, Doc* doc, char* at);
int Look_impl_of(Eval* eval, int index, String after);
Buf Complete_run(Doc* doc, int line, int column);
void Complete_files(Doc* doc, char* prefix, Buf* out);
void Complete_headers(Doc* doc, char* prefix, Buf* out);
void Complete_decls(Buf* out);
Decl* Complete_alias(Eval* eval, String name);
String Complete_full_name(Eval* eval, String ns, String name);
String Complete_picked(Eval* eval, char* file, String name);
String Complete_seen_path(Eval* eval, char* file, String path);
void Complete_picks(Eval* eval, char* file, Buf* out);
int Spot_same(Spot self, Spot other);
void Define_location(Buf* out, char* path, int line, int start, int end);
String Define_name(Doc* doc, int line, int column);
int Define_spot(Doc* doc, int line, int column, Spot* spot);
Buf Define_run(Doc* doc, int line, int column);
int Define_member(Eval* eval, String receiver, String name, Spot* spot);
int Define_literal(Eval* eval, Doc* doc, char* at, String name, Spot* spot);
int Define_scoped(Eval* eval, String scope, String name, String after, Spot* spot);
int Define_declared(Eval* eval, Doc* doc, int line, String name, Spot* spot);
int Define_word(Eval* eval, Doc* doc, String name, Spot* spot);
Buf Hover_run(Doc* doc, int line, int column);
void Hover_comments(char* text, int line, Buf* out);
void Hover_add_docs(Doc* doc, Decl* decl, Buf* out);
Dynarr_Place Refs_places(Server* server, Doc* doc, int line, int column);
Buf Refs_run(Server* server, Doc* doc, int line, int column);
Buf Symbols_run(Doc* doc);
void Signature_label(Decl* decl, Buf* label, Buf* params);
Buf Signature_run(Doc* doc, int line, int column);
Buf Rename_run(Server* server, Doc* doc, int line, int column, String name);
Buf Semantic_run(Doc* doc);
void Server_handle(Server* self, char* body);
static int String_is_space(char c);
static void Buf_grow(Buf* self, int n);
static char* Unit_lib(char* path);
static char* Unit_prelude_dir(char* path);
static char* Unit_installed_prelude(void);
static char* Unit_installed(void);
static int Unit_is_dir(char* path);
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
static char* Json_find(char* json, char* key, int* len);
static void Publish_position(Buf* out, int line, int column);
static void Publish_range(Buf* out, Diag diag, char* text);
static void Publish_diag(Buf* out, Diag diag, char* text);
static int Text_open_of(String self, int close);
static Decl* Look_func_at(Eval* eval, char* file, int line);
static void Complete_open(Buf* out, String label, int kind);
static void Complete_item(Buf* out, String label, int kind);
static int Complete_directive(Doc* doc, int line, String before, Buf* out);
static void Complete_items(Doc* doc, int line, String before, Buf* out);
static void Complete_macros(Doc* doc, int line, Buf* out);
static void Complete_members(Eval* eval, Decl* decl, Buf* out);
static void Complete_fields(Decl* decl, Buf* out);
static void Complete_scoped(Doc* doc, Eval* eval, String name, Buf* out);
static void Complete_bound(Doc* doc, Eval* eval, String name, Buf* out);
static void Complete_func(Doc* doc, Decl* decl, Buf* out);
static void Complete_list(Buf* out, char* words, int kind);
static void Complete_words(Eval* eval, Buf* out);
static void Complete_some_files(Doc* doc, char* prefix, char* suffix, int headers, Buf* out);
static void Complete_snippet(Buf* out, char* label, char* text);
static String Complete_path_before(String self);
static int Complete_is_ns(Eval* eval, String name);
static void Complete_in_ns(Eval* eval, String ns, Buf* out);
static int Complete_in_file(Eval* eval, Decl* decl, Decl* alias);
static void Complete_c_headers(Doc* doc, String sub, Buf* out);
static char* Complete_c_entries(char* dir);
static String Complete_c_sub(String before);
static int Complete_is_import_name(String before);
static void Complete_lib_files(Doc* doc, Buf* out);
static String Define_tagged(String before, String name);
static String Define_quoted(String text);
static int Define_directive(Doc* doc, int line, int column, Buf* out);
static String Define_module_name(String text);
static String Define_header_name(String text);
static int Define_field(Eval* eval, Decl* decl, String name, Spot* spot);
static int Define_find_type(Eval* eval, String name);
static int Define_find_space(Eval* eval, String name);
static char* Hover_source(Doc* doc, char* file);
static String Hover_trim(String self);
static void Hover_c_code(char* text, int line, Buf* out);
static void Hover_code(char* text, int line, Buf* out);
static String Hover_drop(String text, int n);
static String Hover_comment_line(String text);
static int Hover_comment_start(char* text, int line);
static int Refs_comment(String text);
static int Refs_is_at(String text, int column, String name);
static void Refs_doc(Doc* doc, String name, Spot target, Dynarr_Place* places);
static void Refs_push_file(Dynarr_charp* files, char* path);
static void Refs_walk(Dynarr_charp* files, char* dir, int depth);
static Dynarr_charp Refs_files(Server* server, Doc* doc);
static int Refs_has(Dynarr_charp files, char* path);
static int Symbols_kind(Decl* decl);
static String Symbols_name(Decl* decl);
static void Symbols_item(Buf* out, Decl* decl, int kind);
static int Signature_open(String before, int* active);
static Dynarr_String Signature_path(String callee);
static void Rename_range(Buf* out, int line, int start, int end);
static void Rename_file(Buf* out, Dynarr_Place places, char* path, String name);
static int Semantic_is_keyword(String name);
static int Semantic_kind(Eval* eval, Token before, Token prev, Token tok, Token next);
static int Semantic_is_member(Eval* eval, String owner, String name);
static int Semantic_of(Eval* eval, String name, Token next);
static int Semantic_column(char* text, char* at);
static void Server_respond(String id, char* result);
static void Server_roots(Server* self, char* body);
static void Server_changed(Server* self, char* body);
static Dynarr_Diag Server_c_diags(Doc* doc);
static Doc* Server_at(Server* self, char* body, int* line, int* column);
static void Server_complete(Server* self, char* body, String id);
static void Server_define(Server* self, char* body, String id);
static void Server_hover(Server* self, char* body, String id);
static void Server_refs(Server* self, char* body, String id);
static void Server_signature(Server* self, char* body, String id);
static void Server_symbols(Server* self, char* body, String id);
static void Server_rename(Server* self, char* body, String id);
static void Server_semantic(Server* self, char* body, String id);
static Maybe_long Maybe_nothing_long(void);
static Maybe_long Maybe_just_long(long value);
static Maybe_double Maybe_nothing_double(void);
static Maybe_double Maybe_just_double(double value);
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
static Maybe_Type Maybe_just_Type(Type value);
static Maybe_Type Maybe_nothing_Type(void);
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
static void Dynarr_push_Maybe_Type(Dynarr_Maybe_Type* self, Maybe_Type value);
static void Dynarr_push_Var(Dynarr_Var* self, Var value);
static void Dynarr_push_Statp(Dynarr_Statp* self, Stat* value);
static void Dynarr_free_Statp(Dynarr_Statp* self);
static void Dynarr_free_int(Dynarr_int* self);
static void Dynarr_push_charp(Dynarr_charp* self, char* value);
static void Dynarr_push_Use(Dynarr_Use* self, Use value);
static void Dynarr_push_NsAlias(Dynarr_NsAlias* self, NsAlias value);
static void HashSet_add_String(HashSet_String* self, String key);
static int HashSet_has_String(HashSet_String* self, String key);
static Maybe_String HashMap_get_String_String(HashMap_String_String* self, String key);
static void Dynarr_push_NsNames(Dynarr_NsNames* self, NsNames value);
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
static void Dynarr_push_Dynarr_PTok(Dynarr_Dynarr_PTok* self, Dynarr_PTok value);
static Maybe_PTok Dynarr_pop_PTok(Dynarr_PTok* self);
static void Dynarr_extend_PTok(Dynarr_PTok* self, Slice_PTok values);
static Slice_PTok Dynarr_slice_PTok(Dynarr_PTok* self);
static void Dynarr_push_CDeclarator(Dynarr_CDeclarator* self, CDeclarator value);
static void Dynarr_push_Inst(Dynarr_Inst* self, Inst value);
static Maybe_String Maybe_nothing_String(void);
static Maybe_String Maybe_just_String(String value);
static Maybe_Unit Maybe_nothing_Unit(void);
static void Dynarr_push_Doc(Dynarr_Doc* self, Doc value);
static Dynarr_Var Dynarr_clone_Var(Dynarr_Var* self);
static void Dynarr_push_Place(Dynarr_Place* self, Place value);
static Maybe_Unit Maybe_just_Unit(Unit value);
static Expr* Mem_alloc_Expr(int count);
static Stat* Mem_alloc_Stat(int count);
static Decl* Mem_alloc_Decl(int count);
static Type* Mem_alloc_Type(int count);
static void HashMap_grow_String_Dynarr_int(HashMap_String_Dynarr_int* self);
static void Dynarr_push_Dynarr_int(Dynarr_Dynarr_int* self, Dynarr_int value);
static Slice_String Slice_of_String(String* data, int len);
static int Slice_find_String(Slice_String self, String value);
static int HashMap_find_String_String(HashMap_String_String* self, String key);
static void HashMap_grow_String_String(HashMap_String_String* self);
static void HashMap_grow_String_int(HashMap_String_int* self);
static void HashMap_set_String_char(HashMap_String_char* self, String key, char value);
static int HashMap_has_String_char(HashMap_String_char* self, String key);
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
static Maybe_int Maybe_nothing_int(void);
static Maybe_int Maybe_just_int(int value);
static Maybe_PTok Maybe_nothing_PTok(void);
static Maybe_PTok Maybe_just_PTok(PTok value);
static void Dynarr_reserve_PTok(Dynarr_PTok* self, int cap);
static Slice_PTok Slice_of_PTok(PTok* data, int len);
static void Dynarr_extend_Var(Dynarr_Var* self, Slice_Var values);
static Slice_Var Dynarr_slice_Var(Dynarr_Var* self);
static int HashMap_find_String_char(HashMap_String_char* self, String key);
static void HashMap_grow_String_char(HashMap_String_char* self);
static void Dynarr_push_char(Dynarr_char* self, char value);
static void Dynarr_reserve_charp(Dynarr_charp* self, int cap);
static Slice_charp Slice_of_charp(char** data, int len);
static void Dynarr_reserve_Var(Dynarr_Var* self, int cap);
static Slice_Var Slice_of_Var(Var* data, int len);

static Dynarr_charp link_flags;
static HashMap_String_charp pkg_outputs;
static HashMap_String_CReader readers;
static Dynarr_charp include_dirs;
static Buf command_defines;
int main(void)
{
    Server server = (Server){ 0 };
    for (;;)
    {
        char* body = Io_read();
        if (body == 0)
        {
            return 0;
        }
        Server_handle(&server, body);
    }
}

String String_from_c(char* text)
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

int String_cmp(String self, String other)
{
    int order = memcmp(self.data, other.data, self.len < other.len ? self.len : other.len);

    if (order != 0)
    {
        return order;
    }

    return (self.len > other.len) - (self.len < other.len);
}

int String_hash(String self)
{
    unsigned h = 2166136261u;

    for (int i = 0; i < self.len; i++)
    {
        h = (h ^ (unsigned char)self.data[i]) * 16777619u;
    }

    return (int)(h & 0x7fffffff);
}

String String_head(String self, int n)
{
    if (n < self.len)
    {
        self.len = n;
    }
    return self;
}

int String_starts(String self, String head)
{
    if (self.len < head.len)
    {
        return 0;
    }
    return String_eq(String_head(self, head.len), head);
}

int String_ends(String self, char* tail)
{
    String end = String_from_c(tail);
    if (self.len < end.len)
    {
        return 0;
    }
    String last = (String){ .data = self.data + self.len - end.len, .len = end.len, };
    return String_eq(last, end);
}

int String_has(String self, char c)
{
    int i = 0;
    while (i < self.len)
    {
        if (self.data[i] == c)
        {
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

int int_hash(int self)
{
    return self & 0x7fffffff;
}

int long_hash(long self)
{
    return (int)((self ^ (self >> 32)) & 0x7fffffff);
}

int char_hash(char self)
{
    return self & 0xff;
}

int int_eq(int self, int other)
{
    return self == other;
}

int long_eq(long self, long other)
{
    return self == other;
}

int char_eq(char self, char other)
{
    return self == other;
}

int double_eq(double self, double other)
{
    return self == other;
}

int int_cmp(int self, int other)
{
    return (self > other) - (self < other);
}

int long_cmp(long self, long other)
{
    return (self > other) - (self < other);
}

int char_cmp(char self, char other)
{
    return (self > other) - (self < other);
}

int double_cmp(double self, double other)
{
    return (self > other) - (self < other);
}

int String_find(String self, String part)
{
    for (int i = 0; i + part.len <= self.len; i++)
    {
        if (String_eq(String_sub(self, i, i + part.len), part))
        {
            return i;
        }
    }
    return -1;
}

String String_sub(String self, int start, int end)
{
    return (String){ .data = self.data + start, .len = end - start, };
}

String String_trim(String self)
{
    while (self.len > 0 && String_is_space(self.data[0]))
    {
        self.data++;
        self.len--;
    }
    while (self.len > 0 && String_is_space(self.data[self.len - 1]))
    {
        self.len--;
    }
    return self;
}

static int String_is_space(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

String String_cut(String* rest, char sep)
{
    int i = 0;
    while (i < rest->len && rest->data[i] != sep)
    {
        i++;
    }
    String part = String_sub(*rest, 0, i);
    if (i < rest->len)
    {
        i++;
    }
    rest->data += i;
    rest->len -= i;
    return part;
}

int String_is_any(String self, char* words)
{
    String rest = String_from_c(words);
    while (rest.len > 0)
    {
        if (String_eq(String_cut(&rest, ' '), self))
        {
            return 1;
        }
    }
    return 0;
}

String String_dup(String self)
{
    return (String){ .data = String_to_c(self), .len = self.len, };
}

char* String_to_c(String self)
{
    char *text = malloc(self.len + 1);

    memcpy(text, self.data, self.len);
    text[self.len] = 0;

    return text;
}

Maybe_long String_to_long(String self)
{
    char* text = String_to_c(self);
    char* end = 0;
    long value = strtol(text, &end, 0);
    int ok = self.len > 0 && *end == 0;
    free(text);
    if (!ok)
    {
        return Maybe_nothing_long();
    }
    return Maybe_just_long(value);
}

Maybe_double String_to_double(String self)
{
    char* text = String_to_c(self);
    char* end = 0;
    double value = strtod(text, &end);
    int ok = self.len > 0 && *end == 0;
    free(text);
    if (!ok)
    {
        return Maybe_nothing_double();
    }
    return Maybe_just_double(value);
}

String String_format(char* format, ...)
{
    va_list args;
    va_list again;

    va_start(args, format);
    va_copy(again, args);

    int     n = vsnprintf(0, 0, format, args);
    char    *data = malloc(n + 1);

    va_end(args);
    vsnprintf(data, n + 1, format, again);
    va_end(again);

    return (String){ .data = data, .len = n };
}

void* Alloc_resize(Alloc self, void* old, long old_size, long size)
{
    if (self.resize)
    {
        return self.resize(self.ctx, old, old_size, size);
    }

    if (size == 0)
    {
        free(old);

        return 0;
    }

    return realloc(old, size);
}

void Mem_free(void* at)
{
    free(at);
}

static void Buf_grow(Buf* self, int n)
{
    if (self->len + n + 1 > self->cap)
    {
        int cap = (self->len + n + 1) * 2;

        self->data = Alloc_resize(self->alloc, self->data, self->cap, cap);
        self->cap = cap;
    }
}

void Buf_add_char(Buf* self, char c)
{
    Buf_grow(self, 1);
    self->data[self->len] = c;
    self->len = self->len + 1;
    self->data[self->len] = 0;
}

void Buf_add_str(Buf* self, String text)
{
    int i = 0;
    while (i < text.len)
    {
        Buf_add_char(self, text.data[i]);
        i = i + 1;
    }
}

void Buf_add(Buf* self, char* text)
{
    Buf_add_str(self, String_from_c(text));
}

void Buf_add_int(Buf* self, int value)
{
    char digits[32];

    snprintf(digits, sizeof(digits), "%d", value);
    Buf_add(self, digits);
}

void Buf_addf(Buf* self, char* format, ...)
{
    va_list args;
    va_list again;

    va_start(args, format);
    va_copy(again, args);

    int n = vsnprintf(0, 0, format, args);

    va_end(args);
    Buf_grow(self, n);
    vsnprintf(self->data + self->len, n + 1, format, again);
    va_end(again);
    self->len += n;
}

String Buf_text(Buf self)
{
    return (String){ .data = self.data, .len = self.len, };
}

void Buf_clear(Buf* self)
{
    self->len = 0;
    if (self->cap > 0)
    {
        self->data[0] = 0;
    }
}

void Buf_free(Buf* self)
{
    Alloc_resize(self->alloc, self->data, self->cap, 0);
    self->data = 0;
    self->len = 0;
    self->cap = 0;
}

void Buf_add_json(Buf* self, String text)
{
    int i = 0;
    Buf_add_char(self, '"');
    while (i < text.len)
    {
        char c = text.data[i];
        if (c == '"' || c == '\\')
        {
            Buf_add_char(self, '\\');
            Buf_add_char(self, c);
        }
        else if (c == '\n')
        {
            Buf_add(self, "\\n");
        }
        else if (c == '\t')
        {
            Buf_add(self, "\\t");
        }
        else if (c >= 0 && c < 32)
        {
            Buf_add_char(self, ' ');
        }
        else
        {
            Buf_add_char(self, c);
        }
        i++;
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
    if (String_starts(name, String_from_c("./")))
    {
        name.data = name.data + 2;
        name.len = name.len - 2;
    }
    Buf_add(&path, dir);
    Buf_add(&path, "/");
    Buf_add_str(&path, name);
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

int Decl_is_c_header(Decl* self)
{
    return self->kind == DeclKind_Include && self->path.len == 0 && String_starts(self->name, String_from_c("<")) && !String_ends(self->name, ".elc>");
}

String Diag_message(Diag self)
{
    Buf msg = (Buf){ 0 };
    Buf_add(&msg, self.msg);
    if (self.name.len > 0)
    {
        Buf_add(&msg, " `");
        Buf_add_str(&msg, self.name);
        Buf_add(&msg, "`");
    }
    if (self.join != 0 && self.join[0] != ',')
    {
        Buf_add(&msg, " ");
    }
    if (self.join != 0 && self.other.len > 0)
    {
        Buf_add(&msg, self.join);
        Buf_add(&msg, " `");
        Buf_add_str(&msg, self.other);
        Buf_add(&msg, "`");
    }
    else if (self.join != 0)
    {
        Buf_add(&msg, self.join);
        Buf_add(&msg, " the end of the file");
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
    if (!Diag_where(text, self.span.data, &line, &column) || line != self.line)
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
    char* value = Json_find(json, key, &len);
    if (value == 0)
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
    Buf_add_int(out, line - 1);
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, column - 1);
    Buf_add(out, "}");
}

static void Publish_range(Buf* out, Diag diag, char* text)
{
    int line = diag.line;
    int start = 1;
    int end_line = diag.line;
    int end = 1001;
    if (Diag_column(diag, text) > 0)
    {
        Diag_where(text, diag.span.data, &line, &start);
        Diag_where(text, diag.span.data + diag.span.len, &end_line, &end);
        start = Text_units(Text_line(text, line - 1), start - 1) + 1;
        end = Text_units(Text_line(text, end_line - 1), end - 1) + 1;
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
    Buf_add(&out, "{\"jsonrpc\":\"2.0\",\"method\":\"textDocument/publishDiagnostics\",");
    Buf_add(&out, "\"params\":{\"uri\":");
    Buf_add_str(&out, doc->uri);
    Buf_add(&out, ",\"diagnostics\":[");
    while (i < diags.len)
    {
        if (Path_same(Path_real(diags.data[i].file), path))
        {
            if (sent > 0)
            {
                Buf_add(&out, ",");
            }
            Publish_diag(&out, diags.data[i], doc->text);
            sent = sent + 1;
        }
        i = i + 1;
    }
    Buf_add(&out, "]}}");
    Io_send(&out);
}

String Text_line(char* text, int line)
{
    while (line > 0 && *text)
    {
        line -= *text++ == '\n';
    }

    return (String){ .data = text, .len = strcspn(text, "\n") };
}

int Text_units(String line, int bytes)
{
    int units = 0;

    for (int i = 0; i < bytes && i < line.len; i++)
    {
        unsigned char c = (unsigned char)line.data[i];

        // a byte that starts a code point; 4-byte ones are 2 units
        units += (c & 0xC0) != 0x80;
        units += c >= 0xF0;
    }

    return units;
}

int Text_bytes(String line, int units)
{
    int i = 0;

    while (i < line.len && units > 0)
    {
        unsigned char c = (unsigned char)line.data[i];

        units -= c >= 0xF0 ? 2 : 1;
        i++;

        while (i < line.len && ((unsigned char)line.data[i] & 0xC0) == 0x80)
        {
            i++;
        }
    }

    return i;
}

int Text_int(String raw)
{
    return atoi(raw.data);
}

int Text_depth(char* text, int line)
{
    int depth = 0;

    for (char *c = text; *c && line > 0; c++)
    {
        if (*c == '\n')
        {
            line--;
        }
        else if (c[0] == '/' && c[1] == '/')
        {
            while (c[1] && c[1] != '\n')
            {
                c++;
            }
        }
        else if (*c == '"' || *c == '\'')
        {
            char quote = *c;

            while (c[1] && c[1] != quote && c[1] != '\n')
            {
                c += c[1] == '\\' && c[2] ? 2 : 1;
            }

            // on the closing quote; an open one ends with its line
            if (c[1] == quote)
            {
                c++;
            }
        }
        else
        {
            depth += (*c == '{') - (*c == '}');
        }
    }

    return depth;
}

int Text_is_word(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

String Text_drop_word(String self)
{
    while (self.len > 0 && Text_is_word(self.data[self.len - 1]))
    {
        self.len = self.len - 1;
    }
    return self;
}

int Text_word_start(String self, int column)
{
    if (column > self.len)
    {
        column = self.len;
    }
    while (column > 0 && Text_is_word(self.data[column - 1]))
    {
        column = column - 1;
    }
    return column;
}

int Text_word_end(String self, int column)
{
    if (column > self.len)
    {
        column = self.len;
    }
    while (column < self.len && Text_is_word(self.data[column]))
    {
        column = column + 1;
    }
    return column;
}

String Text_chain(String self)
{
    int start = self.len;
    while (start > 0 && (Text_is_word(self.data[start - 1]) || self.data[start - 1] == '.'))
    {
        start = start - 1;
    }
    return (String){ .data = self.data + start, .len = self.len - start, };
}

String Text_part(String self, int index)
{
    int start = 0;
    int end = 0;
    while (end <= self.len)
    {
        if (end == self.len || self.data[end] == '.')
        {
            if (index == 0)
            {
                return (String){ .data = self.data + start, .len = end - start, };
            }
            index = index - 1;
            start = end + 1;
        }
        end = end + 1;
    }
    return (String){ .data = self.data, .len = 0, };
}

String Text_receiver(String self)
{
    int start = self.len;
    while (start > 0)
    {
        char c = self.data[start - 1];
        if (Text_is_word(c) || c == '.')
        {
            start = start - 1;
        }
        else if (c == ':' && start >= 2 && self.data[start - 2] == ':')
        {
            start = start - 2;
        }
        else if ((c == ']' || c == ')') && start < self.len && Text_is_word(self.data[start]))
        {
            break;
        }
        else if (c == ']' || c == ')')
        {
            start = Text_open_of(self, start - 1);
            if (start < 0)
            {
                return (String){ .data = self.data, .len = 0, };
            }
        }
        else
        {
            break;
        }
    }
    return (String){ .data = self.data + start, .len = self.len - start, };
}

String Text_literal_type(char* text, char* at)
{
    int depth = 0;
    char* c = at;
    String none = (String){ .data = at, .len = 0, };
    while (c > text)
    {
        c = c - 1;
        if (c[0] == '"' || c[0] == '\'')
        {
            char quote = c[0];
            c = c - 1;
            while (c > text && !(c[0] == quote && c[-1] != '\\'))
            {
                c = c - 1;
            }
        }
        else if (c[0] == '}' || c[0] == ')' || c[0] == ']')
        {
            depth++;
        }
        else if ((c[0] == '(' || c[0] == '[' || c[0] == '{') && depth > 0)
        {
            depth--;
        }
        else if (c[0] == '{' && depth == 0)
        {
            break;
        }
        else if ((c[0] == '(' || c[0] == '[' || c[0] == ';') && depth == 0)
        {
            return none;
        }
    }
    if (c <= text)
    {
        return none;
    }
    while (c > text && (c[-1] == ' ' || c[-1] == '\t' || c[-1] == '\n' || c[-1] == '\r'))
    {
        c = c - 1;
    }
    int angle = 0;
    while ((c > text && c[-1] == '>') || (angle > 0 && c > text))
    {
        c = c - 1;
        angle += (c[0] == '>') - (c[0] == '<');
        if (angle == 0)
        {
            break;
        }
    }
    char* end = c;
    while (c > text && (Text_is_word(c[-1]) || c[-1] == ':'))
    {
        c = c - 1;
    }
    return (String){ .data = c, .len = end - c, };
}

static int Text_open_of(String self, int close)
{
    char closer = self.data[close];
    char opener = '(';
    int depth = 0;
    if (closer == ']')
    {
        opener = '[';
    }
    for (int i = close; i >= 0; i--)
    {
        if (self.data[i] == closer)
        {
            depth = depth + 1;
        }
        else if (self.data[i] == opener)
        {
            depth = depth - 1;
            if (depth == 0)
            {
                return i;
            }
        }
    }
    return -1;
}

Doc* Server_doc(Server* self, String uri)
{
    int i = 0;
    while (i < self->docs.len)
    {
        if (String_eq(self->docs.data[i].uri, uri))
        {
            return &self->docs.data[i];
        }
        i = i + 1;
    }
    Doc doc = (Doc){ .uri = uri, .path = Path_from_uri(Json_text(uri)), .unit = Maybe_nothing_Unit(), };
    Dynarr_push_Doc(&self->docs, doc);
    return &self->docs.data[self->docs.len - 1];
}

Doc Server_file(Server* self, char* path)
{
    for (int i = 0; i < self->docs.len; i++)
    {
        if (Path_same(Path_real(self->docs.data[i].path), path))
        {
            return self->docs.data[i];
        }
    }
    return (Doc){ .path = path, .text = File_read(path), .unit = Maybe_nothing_Unit(), };
}

Eval Look_eval(Doc* doc, int line)
{
    Unit unit = doc->unit.value;
    Eval eval = Eval_new(unit.decls, unit.main_len, unit.names);
    eval.stop_line = line + 1;
    Eval_run(&eval);
    eval.current = Look_func_at(&eval, doc->path, line + 1);
    eval.args.len = 0;
    if (eval.current == 0)
    {
        eval.current = Mem_box_Decl((Decl){ 0 });
    }
    eval.vars = Dynarr_clone_Var(&eval.seen);
    return eval;
}

static Decl* Look_func_at(Eval* eval, char* file, int line)
{
    Decl* found = 0;
    for (int i = 0; i < eval->check_len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->kind == DeclKind_Func && decl->line <= line && (found == 0 || decl->line >= found->line) && String_eq(String_from_c(decl->file), String_from_c(file)))
        {
            found = decl;
        }
    }
    return found;
}

int Look_var(Eval* eval, String name)
{
    int i = eval->seen.len - 1;
    while (i >= 0 && !String_eq(eval->seen.data[i].name, name))
    {
        i = i - 1;
    }
    return i;
}

Decl* Look_struct_of(Eval* eval, String text)
{
    if (text.len == 0)
    {
        return 0;
    }
    Parser parser = Parser_new(String_to_c(text));
    Expr expr = Parser_expr(&parser);
    if (parser.diags.len > 0 || parser.token.kind != TokenKind_End)
    {
        return 0;
    }
    int errors = eval->diags.len;
    Maybe_Type type = Eval_expr(eval, &expr);
    eval->diags.len = errors;
    if (type.kind == MaybeKind_Nothing)
    {
        return 0;
    }
    int index = Eval_find(eval, DeclKind_Struct, Eval_unalias(eval, type.value).name);
    if (index < 0)
    {
        return 0;
    }
    return &eval->decls.data[index];
}

Decl* Look_literal(Eval* eval, Doc* doc, char* at)
{
    String type = Complete_seen_path(eval, doc->path, Text_literal_type(doc->text, at));
    if (type.len == 0)
    {
        return 0;
    }
    int index = Eval_find(eval, DeclKind_Struct, type);
    if (index < 0)
    {
        index = Eval_find(eval, DeclKind_Alias, type);
        if (index < 0)
        {
            return 0;
        }
        index = Eval_find(eval, DeclKind_Struct, Eval_unalias(eval, eval->decls.data[index].type[0]).name);
    }
    if (index < 0)
    {
        return 0;
    }
    return &eval->decls.data[index];
}

int Look_impl_of(Eval* eval, int index, String after)
{
    Decl* member = &eval->decls.data[index];
    Buf text = (Buf){ 0 };
    int depth = 0;
    int end = -1;
    for (int i = 0; i < after.len && end < 0; i++)
    {
        depth += (after.data[i] == '(') - (after.data[i] == ')');
        if (depth == 0)
        {
            end = i;
        }
    }
    if (member->path.len != 2 || after.len == 0 || after.data[0] != '(' || end < 0)
    {
        return index;
    }
    Buf_addf(&text, "%.*s::%.*s", member->path.data[0].len, member->path.data[0].data, member->path.data[1].len, member->path.data[1].data);
    Buf_add_str(&text, String_head(after, end + 1));
    Parser parser = Parser_new(text.data);
    Expr expr = Parser_expr(&parser);
    if (parser.diags.len > 0 || expr.kind != ExprKind_Call)
    {
        return index;
    }
    int errors = eval->diags.len;
    int impl = Eval_trait_impl(eval, &expr, member);
    eval->diags.len = errors;
    return impl >= 0 ? impl : index;
}

static void Complete_open(Buf* out, String label, int kind)
{
    if (out->len > 1)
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

static int Complete_directive(Doc* doc, int line, String before, Buf* out)
{
    before = Hover_trim(before);
    if (!String_starts(before, String_from_c("#")))
    {
        return 0;
    }
    if (String_is_any(before, "#ifdef #ifndef #undef ") || String_ends(before, "defined(") || String_ends(before, "ifdef ") || String_ends(before, "ifndef ") || String_ends(before, "undef "))
    {
        Complete_macros(doc, line, out);
    }
    else if ((String_starts(before, String_from_c("#include")) || String_starts(before, String_from_c("#import"))) && String_has(before, '<') && !String_has(before, '>'))
    {
        Complete_c_headers(doc, Complete_c_sub(before), out);
    }
    else if (Complete_is_import_name(before))
    {
        Complete_snippet(out, "<header.h>", "<$1>");
        Complete_snippet(out, "\"./file.elc\"", "\"./$1\"");
    }
    else if (before.len == 1 && Text_depth(doc->text, line) > 0)
    {
        Complete_list(out, "if ifdef ifndef elif else endif define undef inline ", 14);
    }
    else if (before.len == 1)
    {
        Complete_list(out, "header module include import inline define link pkg ", 14);
    }
    else if (String_is(before, "#include "))
    {
        Complete_item(out, String_from_c("<elcl/"), 19);
        Complete_some_files(doc, "\"./", "\"", 0, out);
    }
    else if (String_is(before, "#module "))
    {
        Complete_some_files(doc, "\"./", "\"", 1, out);
    }
    else if (String_starts(before, String_from_c("#include")) && String_ends(before, "\"./"))
    {
        Complete_files(doc, "", out);
    }
    else if (String_starts(before, String_from_c("#include")) && String_ends(before, "\""))
    {
        Complete_files(doc, "./", out);
    }
    else if (String_starts(before, String_from_c("#module")) && String_ends(before, "\"./"))
    {
        Complete_headers(doc, "", out);
    }
    else if (String_starts(before, String_from_c("#module")) && String_ends(before, "\""))
    {
        Complete_headers(doc, "./", out);
    }
    else if (String_starts(before, String_from_c("#import")) && String_ends(before, "\"./"))
    {
        Complete_files(doc, "", out);
    }
    else if (String_starts(before, String_from_c("#import")) && String_ends(before, "\""))
    {
        Complete_files(doc, "./", out);
    }
    return 1;
}

static void Complete_items(Doc* doc, int line, String before, Buf* out)
{
    if (Complete_directive(doc, line, before, out))
    {
        return;
    }
    if (before.len == 0)
    {
        Complete_decls(out);
        return;
    }
    if (doc->unit.kind == MaybeKind_Nothing)
    {
        return;
    }
    Eval eval = Look_eval(doc, line);
    if (String_ends(before, "."))
    {
        String receiver = Text_receiver(String_head(before, before.len - 1));
        if (receiver.len == 0)
        {
            Complete_members(&eval, Look_literal(&eval, doc, before.data + before.len - 1), out);
        }
        else
        {
            Complete_members(&eval, Look_struct_of(&eval, receiver), out);
        }
    }
    else if (String_ends(before, "::"))
    {
        before.len = before.len - 2;
        String path = Complete_seen_path(&eval, doc->path, Complete_path_before(before));
        if (Complete_is_ns(&eval, path))
        {
            Complete_in_ns(&eval, path, out);
        }
        else if (String_find(path, String_from_c("::")) >= 0)
        {
            int at = String_find(path, String_from_c("::"));
            String head = String_head(path, at);
            if (Complete_is_ns(&eval, head))
            {
                path = Complete_full_name(&eval, head, String_sub(path, at + 2, path.len));
            }
            Complete_scoped(doc, &eval, path, out);
        }
        else
        {
            Complete_scoped(doc, &eval, Text_chain(before), out);
        }
    }
    else
    {
        Complete_words(&eval, out);
        Complete_picks(&eval, doc->path, out);
    }
}

Buf Complete_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    String typed = String_head(Text_line(doc->text, line), column);
    String before = Text_drop_word(typed);
    Buf_add(&out, "[");
    if (!String_ends(typed, "<") || String_starts(Hover_trim(typed), String_from_c("#")))
    {
        Complete_items(doc, line, before, &out);
    }
    Buf_add(&out, "]");
    return out;
}

static void Complete_macros(Doc* doc, int line, Buf* out)
{
    Eval eval = doc->unit.kind == MaybeKind_Just ? Look_eval(doc, line) : (Eval){ 0 };
    for (int i = 0; i < eval.decls.len; i++)
    {
        Decl* decl = &eval.decls.data[i];
        if ((decl->kind == DeclKind_Macro || decl->is_macro) && !String_starts(decl->name, String_from_c("__")))
        {
            Complete_item(out, decl->name, 21);
        }
    }
    for (int i = 0; i < line; i++)
    {
        String text = Hover_trim(Text_line(doc->text, i));
        if (!String_starts(text, String_from_c("#")))
        {
            continue;
        }
        text = Hover_trim(String_sub(text, 1, text.len));
        if (String_starts(text, String_from_c("define ")))
        {
            text = Hover_trim(String_sub(text, 7, text.len));
            Complete_item(out, String_head(text, Text_word_end(text, 0)), 21);
        }
    }
}

static void Complete_members(Eval* eval, Decl* decl, Buf* out)
{
    int i = 0;
    while (decl != 0 && i < decl->fields.len)
    {
        Field field = decl->fields.data[i];
        int inner = Eval_find(eval, DeclKind_Struct, field.type.name);
        if (field.is_anon && inner >= 0)
        {
            Complete_fields(&eval->decls.data[inner], out);
        }
        else if (!String_starts(field.name, String_from_c("__")))
        {
            Complete_item(out, field.name, 5);
        }
        i = i + 1;
    }
}

static void Complete_fields(Decl* decl, Buf* out)
{
    int i = 0;
    while (i < decl->fields.len)
    {
        Complete_item(out, decl->fields.data[i].name, 5);
        i = i + 1;
    }
}

static void Complete_scoped(Doc* doc, Eval* eval, String name, Buf* out)
{
    int index = Eval_find(eval, DeclKind_Enum, name);
    int i = 0;
    while (index >= 0 && i < eval->decls.data[index].names.len)
    {
        Complete_item(out, eval->decls.data[index].names.data[i], 20);
        i = i + 1;
    }
    i = 0;
    while (i < eval->decls.len)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->kind == DeclKind_Func && decl->path.len > 1 && String_eq(decl->path.data[0], name))
        {
            Complete_func(doc, decl, out);
        }
        i = i + 1;
    }
    Complete_bound(doc, eval, name, out);
}

static void Complete_bound(Doc* doc, Eval* eval, String name, Buf* out)
{
    for (int i = 0; eval->current != 0 && i < eval->current->bounds.len; i++)
    {
        Bound bound = eval->current->bounds.data[i];
        if (String_eq(bound.name, name))
        {
            Complete_scoped(doc, eval, bound.trait, out);
        }
    }
}

static void Complete_func(Doc* doc, Decl* decl, Buf* out)
{
    Buf label = (Buf){ 0 };
    Buf params = (Buf){ 0 };
    Signature_label(decl, &label, &params);
    Complete_open(out, decl->path.data[1], 3);
    Buf_add(out, ",\"detail\":");
    Buf_add_json(out, Buf_text(label));
    Hover_add_docs(doc, decl, out);
    Buf_add(out, "}");
    Buf_free(&label);
    Buf_free(&params);
}

static void Complete_list(Buf* out, char* words, int kind)
{
    int i = 0;
    int start = 0;
    while (words[i] != 0)
    {
        if (words[i] == ' ')
        {
            Complete_item(out, (String){ .data = words + start, .len = i - start, }, kind);
            start = i + 1;
        }
        i = i + 1;
    }
}

static void Complete_words(Eval* eval, Buf* out)
{
    Dynarr_String spaces = (Dynarr_String){ 0 };
    Dynarr_String imports = (Dynarr_String){ 0 };
    Complete_list(out, "func struct union enum typedef trait impl static const return defer do yield if else while for switch case default break continue inline sizeof ", 14);
    Complete_list(out, "int char long float double void ", 22);
    for (int i = 0; i < eval->decls.len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        String name = decl->kind == DeclKind_Func ? decl->path.data[0] : decl->name;
        if (decl->ns.len > 0)
        {
            if (!Slice_has_String(Dynarr_slice_String(&imports), decl->ns))
            {
                Dynarr_push_String(&imports, decl->ns);
                Complete_item(out, decl->ns, 9);
            }
            continue;
        }
        if (String_starts(name, String_from_c("__")) || String_has(name, ' '))
        {
            continue;
        }
        if (decl->kind == DeclKind_Struct || decl->kind == DeclKind_Alias)
        {
            Complete_item(out, name, 22);
        }
        else if (decl->kind == DeclKind_Var)
        {
            Complete_item(out, name, 6);
        }
        else if (decl->kind == DeclKind_Macro)
        {
            Complete_item(out, name, 21);
        }
        else if (decl->kind == DeclKind_Enum)
        {
            Complete_item(out, name, 13);
        }
        else if (decl->kind == DeclKind_Trait)
        {
            Complete_item(out, name, 8);
        }
        else if (decl->kind == DeclKind_Func && decl->path.len == 1)
        {
            Complete_item(out, name, 3);
        }
        else if (decl->kind == DeclKind_Func && !Slice_has_String(Dynarr_slice_String(&spaces), name) && Eval_find(eval, DeclKind_Struct, name) < 0 && Eval_find(eval, DeclKind_Trait, name) < 0 && Eval_find(eval, DeclKind_Enum, name) < 0)
        {
            Dynarr_push_String(&spaces, name);
            Complete_item(out, name, 9);
        }
    }
    for (int i = 0; i < eval->seen.len; i++)
    {
        Complete_item(out, eval->seen.data[i].name, 6);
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
        if (entry == 0)
        {
            return;
        }
        char* name = Path_base(entry);
        Buf label = (Buf){ 0 };
        Buf_add(&label, prefix);
        Buf_add(&label, name);
        Buf_add(&label, suffix);
        char* text = 0;
        if (headers)
        {
            text = File_read(entry);
        }
        if (!Path_same(name, self_name) && (!headers || (text != 0 && String_starts(String_from_c(text), String_from_c("#header")))))
        {
            Complete_item(out, Buf_text(label), 17);
        }
        i = i + 1;
    }
}

static void Complete_snippet(Buf* out, char* label, char* text)
{
    Complete_open(out, String_from_c(label), 15);
    Buf_add(out, ",\"insertTextFormat\":2,\"insertText\":");
    Buf_add_json(out, String_from_c(text));
    Buf_add(out, "}");
}

void Complete_decls(Buf* out)
{
    Complete_snippet(out, "struct", "struct ${1:Name}\n{\n    ${2:int} ${3:field};\n}");
    Complete_snippet(out, "union", "union ${1:Name}\n{\n    ${2:int} ${3:field};\n}");
    Complete_snippet(out, "enum", "enum ${1:Name}\n{\n    ${2:Member},\n}");
    Complete_snippet(out, "func", "func ${1:Name}::${2:name}(${3}) -> ${4:int}\n{\n    $0\n}");
    Complete_snippet(out, "trait", "trait ${1:Name}\n{\n}");
    Complete_list(out, "static ", 14);
}

static String Complete_path_before(String self)
{
    int start = self.len;
    while (start > 0 && (Text_is_word(self.data[start - 1]) || self.data[start - 1] == ':'))
    {
        start = start - 1;
    }
    return (String){ .data = self.data + start, .len = self.len - start, };
}

static int Complete_is_ns(Eval* eval, String name)
{
    for (int i = 0; i < eval->decls.len; i++)
    {
        if (String_eq(eval->decls.data[i].ns, name) || Complete_alias(eval, name) != 0)
        {
            return 1;
        }
    }
    return 0;
}

Decl* Complete_alias(Eval* eval, String name)
{
    for (int i = 0; i < eval->decls.len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->kind == DeclKind_Include && decl->is_alias && String_eq(decl->import, name))
        {
            return decl;
        }
    }
    return 0;
}

String Complete_full_name(Eval* eval, String ns, String name)
{
    Decl* alias = Complete_alias(eval, ns);
    if (alias == 0)
    {
        return String_format("%.*s::%.*s", ns.len, ns.data, name.len, name.data);
    }
    if (alias->alias_ns.len == 0)
    {
        return name;
    }
    return String_format("%.*s::%.*s", alias->alias_ns.len, alias->alias_ns.data, name.len, name.data);
}

static void Complete_in_ns(Eval* eval, String ns, Buf* out)
{
    Dynarr_String spaces = (Dynarr_String){ 0 };
    Decl* alias = Complete_alias(eval, ns);
    String target = alias != 0 ? alias->alias_ns : ns;
    String prefix = target.len > 0 ? String_format("%.*s::", target.len, target.data) : (String){ 0 };
    for (int i = 0; i < eval->decls.len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        String full = decl->kind == DeclKind_Func ? decl->path.data[0] : decl->name;
        if (!String_eq(decl->ns, target) || (prefix.len > 0 && !String_starts(full, prefix)))
        {
            continue;
        }
        if (target.len == 0 && !Complete_in_file(eval, decl, alias))
        {
            continue;
        }
        String name = String_sub(full, prefix.len, full.len);
        if (String_starts(name, String_from_c("__")) || String_has(name, ' '))
        {
            continue;
        }
        if (decl->kind == DeclKind_Struct || decl->kind == DeclKind_Alias)
        {
            Complete_item(out, name, 22);
        }
        else if (decl->kind == DeclKind_Var)
        {
            Complete_item(out, name, decl->is_macro ? 21 : 6);
        }
        else if (decl->kind == DeclKind_Macro)
        {
            Complete_item(out, name, 21);
        }
        else if (decl->kind == DeclKind_Enum)
        {
            Complete_item(out, name, 13);
        }
        else if (decl->kind == DeclKind_Trait)
        {
            Complete_item(out, name, 8);
        }
        else if (decl->kind == DeclKind_Func && decl->path.len == 1)
        {
            Complete_item(out, name, 3);
        }
        else if (decl->kind == DeclKind_Func && !Slice_has_String(Dynarr_slice_String(&spaces), name) && Eval_find(eval, DeclKind_Struct, full) < 0 && Eval_find(eval, DeclKind_Trait, full) < 0 && Eval_find(eval, DeclKind_Enum, full) < 0)
        {
            Dynarr_push_String(&spaces, name);
            Complete_item(out, name, 9);
        }
    }
    if (prefix.len > 0)
    {
        free(prefix.data);
    }
}

static int Complete_in_file(Eval* eval, Decl* decl, Decl* alias)
{
    if (decl->file == 0)
    {
        return 0;
    }
    if (Path_same(Path_real(decl->file), alias->alias_file))
    {
        return 1;
    }
    for (int i = 0; decl->unit != 0 && i < eval->decls.len; i++)
    {
        Decl* other = &eval->decls.data[i];
        if (other->file != 0 && other->unit == decl->unit && Path_same(Path_real(other->file), alias->alias_file))
        {
            return 1;
        }
    }
    return 0;
}

String Complete_picked(Eval* eval, char* file, String name)
{
    for (int i = 0; i < eval->decls.len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->kind != DeclKind_Include || decl->import.len == 0 || decl->file == 0 || !Path_same(Path_real(decl->file), Path_real(file)))
        {
            continue;
        }
        for (int k = 0; k < decl->names.len; k++)
        {
            if (String_eq(decl->names.data[k], name))
            {
                return Complete_full_name(eval, decl->import, name);
            }
        }
    }
    return (String){ 0 };
}

String Complete_seen_path(Eval* eval, char* file, String path)
{
    int at = String_find(path, String_from_c("::"));
    String head = at < 0 ? path : String_head(path, at);
    String full = Complete_picked(eval, file, head);
    if (full.len == 0)
    {
        return path;
    }
    return at < 0 ? full : String_format("%.*s%.*s", full.len, full.data, path.len - at, path.data + at);
}

void Complete_picks(Eval* eval, char* file, Buf* out)
{
    for (int i = 0; i < eval->decls.len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->kind != DeclKind_Include || decl->import.len == 0 || decl->file == 0 || !Path_same(Path_real(decl->file), Path_real(file)))
        {
            continue;
        }
        for (int k = 0; k < decl->names.len; k++)
        {
            String full = Complete_full_name(eval, decl->import, decl->names.data[k]);
            int kind = 9;
            if (Eval_find(eval, DeclKind_Struct, full) >= 0 || Eval_find(eval, DeclKind_Alias, full) >= 0)
            {
                kind = 22;
            }
            else if (Eval_find(eval, DeclKind_Enum, full) >= 0)
            {
                kind = 13;
            }
            else if (Eval_find(eval, DeclKind_Var, full) >= 0)
            {
                kind = 6;
            }
            Complete_item(out, decl->names.data[k], kind);
        }
    }
}

static void Complete_c_headers(Doc* doc, String sub, Buf* out)
{
    if (String_is(sub, "elcl/"))
    {
        Complete_lib_files(doc, out);
        return;
    }
    if (sub.len == 0)
    {
        Complete_item(out, String_from_c("elcl/"), 19);
    }
    Dynarr_charp dirs = Pre_dirs();
    Dynarr_charp modules = Unit_module_dirs();
    Dynarr_String seen = (Dynarr_String){ 0 };
    for (int i = 0; i < modules.len; i++)
    {
        Dynarr_push_charp(&dirs, modules.data[i]);
    }
    for (int i = 0; i < dirs.len; i++)
    {
        char* dir = Path_join(dirs.data[i], sub);
        char* names = Complete_c_entries(dir);
        String rest = String_from_c(names);
        while (rest.len > 0)
        {
            String name = String_cut(&rest, '\n');
            if (name.len > 0 && !Slice_has_String(Dynarr_slice_String(&seen), name))
            {
                Dynarr_push_String(&seen, name);
                Complete_item(out, name, String_ends(name, "/") ? 19 : 17);
            }
        }
        free(dir);
    }
}

static char* Complete_c_entries(char* dir)
{
    DIR             *d = opendir(dir);
    struct dirent   *entry;
    size_t          len = 0;
    size_t          cap = 256;
    char            *names = malloc(cap);

    names[0] = 0;

    if (!d)
    {
        return names;
    }

    while ((entry = readdir(d)))
    {
        char        *name = entry->d_name;
        size_t      n = strlen(name);
        char        *path = malloc(strlen(dir) + n + 2);
        struct stat st;

        if (name[0] == '.')
        {
            free(path);
            continue;
        }

        // stat, not d_type: it follows links, and d_type is not in plain POSIX
        sprintf(path, "%s/%s", dir, name);

        int is_dir = stat(path, &st) == 0 && S_ISDIR(st.st_mode);

        free(path);

        int is_h = n > 2 && strcmp(name + n - 2, ".h") == 0;
        int is_elc = n > 4 && strcmp(name + n - 4, ".elc") == 0;

        if (!is_dir && !is_h && !is_elc)
        {
            continue;
        }

        while (len + n + 3 > cap)
        {
            cap = cap * 2;
            names = realloc(names, cap);
        }

        memcpy(names + len, name, n);
        len = len + n;

        if (is_dir)
        {
            names[len++] = '/';
        }

        names[len++] = '\n';
        names[len] = 0;
    }

    closedir(d);

    return names;
}

static String Complete_c_sub(String before)
{
    int open = String_find(before, String_from_c("<"));
    int end = before.len;
    while (end > open + 1 && before.data[end - 1] != '/')
    {
        end = end - 1;
    }
    return (String){ .data = before.data + open + 1, .len = end - open - 1, };
}

static int Complete_is_import_name(String before)
{
    if (!String_starts(before, String_from_c("#import ")) || !String_ends(before, " "))
    {
        return 0;
    }
    String name = Hover_trim(String_sub(before, 8, before.len));
    while (name.len > 0 && name.data[name.len - 1] == ' ')
    {
        name.len = name.len - 1;
    }
    return name.len > 0 && !String_has(name, ' ') && !String_has(name, '"') && !String_has(name, '<');
}

static void Complete_lib_files(Doc* doc, Buf* out)
{
    char* lib = Unit_lib(doc->path);
    int i = 0;
    for (;;)
    {
        char* entry = Path_entry(lib, ".elc", i);
        if (entry == 0)
        {
            return;
        }
        String name = String_from_c(Path_base(entry));
        if (String_starts(name, String_from_c("elcl_")))
        {
            name = String_sub(name, 5, name.len);
            if (!String_has(name, '_'))
            {
                Complete_item(out, name, 17);
            }
        }
        i = i + 1;
    }
}

int Spot_same(Spot self, Spot other)
{
    return self.line == other.line && self.is_var == other.is_var && Path_same(Path_real(self.file), Path_real(other.file));
}

void Define_location(Buf* out, char* path, int line, int start, int end)
{
    Buf uri = (Buf){ 0 };
    Buf_add(&uri, "file://");
    Buf_add(&uri, Path_real(path));
    Buf_add(out, "{\"uri\":");
    Buf_add_json(out, Buf_text(uri));
    Buf_add(out, ",\"range\":{\"start\":{\"line\":");
    Buf_add_int(out, line - 1);
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, start);
    Buf_add(out, "},\"end\":{\"line\":");
    Buf_add_int(out, line - 1);
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, end);
    Buf_add(out, "}}}");
}

String Define_name(Doc* doc, int line, int column)
{
    String text = Text_line(doc->text, line);
    int start = Text_word_start(text, column);
    return (String){ .data = text.data + start, .len = Text_word_end(text, column) - start, };
}

static String Define_tagged(String before, String name)
{
    Buf tagged = (Buf){ 0 };
    if (String_ends(before, "struct "))
    {
        Buf_add(&tagged, "struct ");
    }
    else
    {
        Buf_add(&tagged, "union ");
    }
    Buf_add_str(&tagged, name);
    return Buf_text(tagged);
}

int Define_spot(Doc* doc, int line, int column, Spot* spot)
{
    String text = Text_line(doc->text, line);
    String name = Define_name(doc, line, column);
    String before = String_head(text, Text_word_start(text, column));
    if (doc->unit.kind == MaybeKind_Nothing || name.len == 0)
    {
        return 0;
    }
    Eval eval = Look_eval(doc, line);
    if (String_ends(before, "."))
    {
        before.len = before.len - 1;
        String receiver = Text_receiver(before);
        if (receiver.len == 0)
        {
            return Define_literal(&eval, doc, before.data + before.len, name, spot);
        }
        return Define_member(&eval, receiver, name, spot);
    }
    if (String_ends(before, "::"))
    {
        before.len = before.len - 2;
        String after = String_sub(text, Text_word_end(text, column), text.len);
        String path = Complete_seen_path(&eval, doc->path, Complete_path_before(before));
        if (Complete_is_ns(&eval, path))
        {
            return Define_word(&eval, doc, Complete_full_name(&eval, path, name), spot);
        }
        int at = String_find(path, String_from_c("::"));
        if (at >= 0)
        {
            String head = String_head(path, at);
            String rest = String_sub(path, at + 2, path.len);
            return Define_scoped(&eval, Complete_is_ns(&eval, head) ? Complete_full_name(&eval, head, rest) : path, name, after, spot);
        }
        return Define_scoped(&eval, Text_chain(before), name, after, spot);
    }
    String word = Complete_seen_path(&eval, doc->path, name);
    if (String_ends(before, "struct ") || String_ends(before, "union "))
    {
        word = Define_tagged(before, name);
    }
    return Define_word(&eval, doc, word, spot) || Define_declared(&eval, doc, line + 1, name, spot);
}

static String Define_quoted(String text)
{
    int start = 0;
    int end = 0;
    while (start < text.len && text.data[start] != '"')
    {
        start = start + 1;
    }
    end = start + 1;
    while (end < text.len && text.data[end] != '"')
    {
        end = end + 1;
    }
    if (end >= text.len)
    {
        return String_from_c("");
    }
    return (String){ .data = text.data + start + 1, .len = end - start - 1, };
}

static int Define_directive(Doc* doc, int line, int column, Buf* out)
{
    String text = Text_line(doc->text, line);
    String quoted = Define_quoted(text);
    if (!String_starts(text, String_from_c("#include")) && !String_starts(text, String_from_c("#module")) && !String_starts(text, String_from_c("#import")))
    {
        return 0;
    }
    if (quoted.len > 0)
    {
        Define_location(out, Path_join(Path_dir(doc->path), quoted), 1, 0, 0);
        return 1;
    }
    String module = Define_module_name(text);
    char* module_path = module.len > 0 ? Unit_module_path(Unit_lib(doc->path), module) : 0;
    if (module_path != 0)
    {
        Define_location(out, module_path, 1, 0, 0);
        return 1;
    }
    String header = Define_header_name(text);
    if (header.len > 0)
    {
        Dynarr_charp dirs = Pre_dirs();
        for (int i = 0; i < dirs.len; i++)
        {
            char* path = Path_join(dirs.data[i], header);
            if (Pre_exists(path))
            {
                Define_location(out, path, 1, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}

static String Define_module_name(String text)
{
    int open = String_find(text, String_from_c("<"));
    int close = String_find(text, String_from_c(".elc>"));
    if (open < 0 || close < open)
    {
        return (String){ 0 };
    }
    return (String){ .data = text.data + open + 1, .len = close + 4 - open - 1, };
}

static String Define_header_name(String text)
{
    int open = String_find(text, String_from_c("<"));
    int close = String_find(text, String_from_c(">"));
    if (open < 0 || close < open)
    {
        return (String){ 0 };
    }
    return (String){ .data = text.data + open + 1, .len = close - open - 1, };
}

Buf Define_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    Spot spot = (Spot){ 0 };
    if (Define_directive(doc, line, column, &out))
    {
        return out;
    }
    if (Define_spot(doc, line, column, &spot))
    {
        Define_location(&out, spot.file, spot.line, 0, 0);
    }
    else
    {
        Buf_add(&out, "null");
    }
    return out;
}

int Define_member(Eval* eval, String receiver, String name, Spot* spot)
{
    return Define_field(eval, Look_struct_of(eval, receiver), name, spot);
}

int Define_literal(Eval* eval, Doc* doc, char* at, String name, Spot* spot)
{
    return Define_field(eval, Look_literal(eval, doc, at), name, spot);
}

static int Define_field(Eval* eval, Decl* decl, String name, Spot* spot)
{
    int i = 0;
    if (decl != 0 && Eval_anon_of(eval, decl, name) >= 0)
    {
        int inner = Eval_find(eval, DeclKind_Struct, decl->fields.data[Eval_anon_of(eval, decl, name)].type.name);
        decl = &eval->decls.data[inner];
    }
    while (decl != 0 && i < decl->fields.len)
    {
        if (String_eq(decl->fields.data[i].name, name))
        {
            spot->file = decl->file;
            spot->line = decl->fields.data[i].line;
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

int Define_scoped(Eval* eval, String scope, String name, String after, Spot* spot)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    Dynarr_push_String(&path, scope);
    Dynarr_push_String(&path, name);
    int index = Eval_find_call(eval, path);
    if (index < 0 && Eval_is_enum_member(eval, scope, name))
    {
        index = Eval_find(eval, DeclKind_Enum, scope);
    }
    if (index < 0 && Eval_find_macro(eval, path) >= 0)
    {
        index = Eval_find_macro(eval, path);
        spot->file = eval->decls.data[index].file;
        spot->line = eval->decls.data[index].line;
        return 1;
    }
    if (index < 0)
    {
        return 0;
    }
    index = Look_impl_of(eval, index, after);
    spot->file = eval->decls.data[index].file;
    spot->line = eval->decls.data[index].line;
    return 1;
}

int Define_declared(Eval* eval, Doc* doc, int line, String name, Spot* spot)
{
    char* path = Path_real(doc->path);
    for (int i = 0; i < eval->decls.len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->file == 0 || !Path_same(Path_real(decl->file), path))
        {
            continue;
        }
        spot->file = decl->file;
        spot->line = decl->line;
        spot->is_var = 0;
        if (decl->kind == DeclKind_Macro && decl->line == line && Slice_has_String(Dynarr_slice_String(&decl->names), name))
        {
            spot->is_var = 1;
            return 1;
        }
        if (decl->line == line && (String_eq(decl->name, name) || (decl->path.len > 0 && String_eq(decl->path.data[decl->path.len - 1], name))))
        {
            return 1;
        }
        if (decl->kind == DeclKind_Enum && decl->line <= line && Slice_has_String(Dynarr_slice_String(&decl->names), name))
        {
            return 1;
        }
        for (int k = 0; k < decl->fields.len; k++)
        {
            if (decl->fields.data[k].line == line && String_eq(decl->fields.data[k].name, name))
            {
                spot->line = line;
                spot->is_var = decl->kind == DeclKind_Func;
                if (spot->is_var)
                {
                    spot->type = Type_text(decl->fields.data[k].type);
                }
                return 1;
            }
        }
    }
    return 0;
}

int Define_word(Eval* eval, Doc* doc, String name, Spot* spot)
{
    int i = Look_var(eval, name);
    if (i >= 0)
    {
        spot->file = doc->path;
        spot->line = eval->seen.data[i].line;
        spot->is_var = 1;
        if (eval->seen.data[i].type.kind == MaybeKind_Just)
        {
            spot->type = Type_text(eval->seen.data[i].type.value);
        }
        return 1;
    }
    i = Define_find_type(eval, name);
    if (i < 0)
    {
        i = Define_find_space(eval, name);
    }
    if (i < 0)
    {
        i = Eval_find(eval, DeclKind_Var, name);
    }
    if (i < 0)
    {
        i = Eval_find(eval, DeclKind_Macro, name);
    }
    if (i < 0)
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
    if (index < 0)
    {
        index = Eval_find(eval, DeclKind_Enum, name);
    }
    if (index < 0)
    {
        index = Eval_find(eval, DeclKind_Alias, name);
    }
    if (index < 0)
    {
        index = Eval_find(eval, DeclKind_Trait, name);
    }
    return index;
}

static int Define_find_space(Eval* eval, String name)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    int i = 0;
    Dynarr_push_String(&path, name);
    int index = Eval_find_func(eval, path);
    while (index < 0 && i < eval->decls.len)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->kind == DeclKind_Func && String_eq(decl->path.data[0], name))
        {
            index = i;
        }
        i = i + 1;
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
    while (self.len > 0 && (self.data[0] == ' ' || self.data[0] == '\t'))
    {
        self.data = self.data + 1;
        self.len = self.len - 1;
    }
    return self;
}

static void Hover_c_code(char* text, int line, Buf* out)
{
    int is_define = String_starts(Hover_trim(Text_line(text, line)), String_from_c("#"));
    int depth = 0;
    for (int end = line + 30; line < end; line++)
    {
        String next = Text_line(text, line);
        Buf_add_str(out, next);
        Buf_add(out, "\n");
        if (is_define && !String_ends(next, "\\"))
        {
            return;
        }
        depth += String_has(next, '{') - String_has(next, '}');
        if (!is_define && depth <= 0 && (String_has(next, ';') || String_has(next, '}')))
        {
            return;
        }
    }
}

static void Hover_code(char* text, int line, Buf* out)
{
    String first = Text_line(text, line);
    Buf_add_str(out, Hover_trim(first));
    Buf_add(out, "\n");
    if (!String_starts(first, String_from_c("struct")) && !String_starts(first, String_from_c("union")) && !String_starts(first, String_from_c("enum")) && !String_starts(first, String_from_c("trait")))
    {
        return;
    }
    for (int end = line + 100; line < end;)
    {
        line = line + 1;
        String next = Text_line(text, line);
        Buf_add_str(out, next);
        Buf_add(out, "\n");
        if (String_starts(next, String_from_c("}")) || (next.len == 0 && Text_line(text, line + 1).len == 0))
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
    if (!Define_spot(doc, line, column, &spot))
    {
        Buf_add(&out, "null");
        return out;
    }
    char* text = Hover_source(doc, spot.file);
    if (text == 0)
    {
        Buf_add(&out, "null");
        return out;
    }
    if (spot.is_var && spot.type.len > 0)
    {
        Buf_add(&value, "```elc\n");
        Buf_add_str(&value, spot.type);
        Buf_add(&value, " ");
        Buf_add_str(&value, Define_name(doc, line, column));
        Buf_add(&value, "\n```\n");
    }
    else if (String_ends(String_from_c(spot.file), ".elc"))
    {
        Buf_add(&value, "```elc\n");
        Hover_code(text, spot.line - 1, &value);
        Buf_add(&value, "```\n");
        Hover_comments(text, spot.line - 1, &value);
    }
    else
    {
        Buf_add(&value, "```c\n");
        Hover_c_code(text, spot.line - 1, &value);
        Buf_add(&value, "```\n");
        Hover_comments(text, spot.line - 1, &value);
    }
    Buf_add(&out, "{\"contents\":{\"kind\":\"markdown\",\"value\":");
    Buf_add_json(&out, Buf_text(value));
    Buf_add(&out, "}}");
    return out;
}

static String Hover_drop(String text, int n)
{
    return String_sub(text, n, text.len);
}

static String Hover_comment_line(String text)
{
    text = Hover_trim(text);
    if (String_ends(text, "*/"))
    {
        text.len -= 2;
    }
    if (String_starts(text, String_from_c("//")))
    {
        text = Hover_drop(text, 2);
        while (String_starts(text, String_from_c("/")) || String_starts(text, String_from_c("!")))
        {
            text = Hover_drop(text, 1);
        }
    }
    else if (String_starts(text, String_from_c("/*")))
    {
        text = Hover_drop(text, 2);
        while (String_starts(text, String_from_c("*")) || String_starts(text, String_from_c("!")))
        {
            text = Hover_drop(text, 1);
        }
    }
    else if (String_starts(text, String_from_c("*")))
    {
        text = Hover_drop(text, 1);
    }
    if (String_starts(text, String_from_c(" ")))
    {
        text = Hover_drop(text, 1);
    }
    return text;
}

static int Hover_comment_start(char* text, int line)
{
    int start = line;
    if (line > 0 && String_ends(Hover_trim(Text_line(text, line - 1)), "*/"))
    {
        for (start = line - 1; start >= 0 && start > line - 100; start--)
        {
            if (String_starts(Hover_trim(Text_line(text, start)), String_from_c("/*")))
            {
                return start;
            }
        }
        return line;
    }
    while (start > 0 && String_starts(Hover_trim(Text_line(text, start - 1)), String_from_c("//")))
    {
        start--;
    }
    return start;
}

void Hover_comments(char* text, int line, Buf* out)
{
    int start = Hover_comment_start(text, line);
    for (int i = start; i < line; i++)
    {
        String comment = Hover_comment_line(Text_line(text, i));
        if (comment.len > 0 || (i > start && i < line - 1))
        {
            Buf_add_str(out, comment);
            Buf_add(out, "\n");
        }
    }
}

void Hover_add_docs(Doc* doc, Decl* decl, Buf* out)
{
    Buf value = (Buf){ 0 };
    char* text = Hover_source(doc, decl->file);
    if (text == 0)
    {
        return;
    }
    Hover_comments(text, decl->line - 1, &value);
    if (value.len > 0)
    {
        Buf_add(out, ",\"documentation\":{\"kind\":\"markdown\",\"value\":");
        Buf_add_json(out, Buf_text(value));
        Buf_add(out, "}");
    }
    Buf_free(&value);
    if (text != doc->text)
    {
        Mem_free(text);
    }
}

static int Refs_comment(String text)
{
    for (int i = 0; i + 1 < text.len; i++)
    {
        if (text.data[i] == '/' && text.data[i + 1] == '/')
        {
            return i;
        }
    }
    return text.len;
}

static int Refs_is_at(String text, int column, String name)
{
    String word = (String){ .data = text.data + column, .len = name.len, };
    if (column + name.len > text.len || !String_eq(word, name))
    {
        return 0;
    }
    return (column == 0 || !Text_is_word(text.data[column - 1])) && (column + name.len == text.len || !Text_is_word(text.data[column + name.len]));
}

static void Refs_doc(Doc* doc, String name, Spot target, Dynarr_Place* places)
{
    int lines = 1;
    for (int i = 0; doc->text[i] != 0; i++)
    {
        lines += doc->text[i] == '\n';
    }
    for (int line = 0; line < lines; line++)
    {
        String text = Text_line(doc->text, line);
        int end = Refs_comment(text);
        for (int column = 0; column < end; column++)
        {
            Spot spot = (Spot){ 0 };
            if (Refs_is_at(text, column, name) && Define_spot(doc, line, column, &spot) && Spot_same(spot, target))
            {
                Place place = (Place){ .path = doc->path, .line = line, .start = Text_units(text, column), .end = Text_units(text, column + name.len), };
                Dynarr_push_Place(places, place);
            }
        }
    }
}

static void Refs_push_file(Dynarr_charp* files, char* path)
{
    Dynarr_push_charp(files, path);
}

static void Refs_walk(Dynarr_charp* files, char* dir, int depth)
{
    DIR             *d = depth < 8 ? opendir(dir) : 0;
    struct dirent   *entry;

    while (d && (entry = readdir(d)))
    {
        char        path[4096];
        struct stat info;
        size_t      len = strlen(entry->d_name);

        if (entry->d_name[0] == '.' || strcmp(entry->d_name, "build") == 0)
        {
            continue;
        }

        snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);

        if (stat(path, &info) != 0)
        {
            continue;
        }

        if (S_ISDIR(info.st_mode))
        {
            Refs_walk(files, path, depth + 1);
        }
        else if (len > 4 && strcmp(entry->d_name + len - 4, ".elc") == 0)
        {
            Refs_push_file(files, Path_real(path));
        }
    }

    if (d)
    {
        closedir(d);
    }
}

static Dynarr_charp Refs_files(Server* server, Doc* doc)
{
    Dynarr_charp files = (Dynarr_charp){ 0 };
    char* dir = Path_dir(doc->path);
    for (int i = 0; i < server->roots.len; i++)
    {
        Refs_walk(&files, server->roots.data[i], 0);
    }
    for (int i = 0; server->roots.len == 0 && Path_entry(dir, ".elc", i) != 0; i++)
    {
        Dynarr_push_charp(&files, Path_real(Path_entry(dir, ".elc", i)));
    }
    for (int i = 0; i < doc->unit.value.seen.len; i++)
    {
        char* path = doc->unit.value.seen.data[i];
        if (doc->unit.value.texts.data[i] != 0 && !Refs_has(files, path))
        {
            Dynarr_push_charp(&files, path);
        }
    }
    return files;
}

static int Refs_has(Dynarr_charp files, char* path)
{
    for (int i = 0; i < files.len; i++)
    {
        if (Path_same(files.data[i], path))
        {
            return 1;
        }
    }
    return 0;
}

Dynarr_Place Refs_places(Server* server, Doc* doc, int line, int column)
{
    Dynarr_Place places = (Dynarr_Place){ 0 };
    Spot target = (Spot){ 0 };
    String name = Define_name(doc, line, column);
    if (!Define_spot(doc, line, column, &target))
    {
        return places;
    }
    Refs_doc(doc, name, target, &places);
    if (target.is_var)
    {
        return places;
    }
    Dynarr_charp files = Refs_files(server, doc);
    for (int i = 0; i < files.len; i++)
    {
        if (Path_same(files.data[i], Path_real(doc->path)))
        {
            continue;
        }
        Doc other = Server_file(server, files.data[i]);
        if (other.text == 0 || !(strstr(other.text, String_to_c(name)) != 0))
        {
            continue;
        }
        if (other.unit.kind == MaybeKind_Nothing)
        {
            Pre_flags(other.path);
            Unit unit = Unit_check(other.path, other.text);
            if (unit.parsed)
            {
                other.unit = Maybe_just_Unit(unit);
            }
        }
        if (other.unit.kind == MaybeKind_Just)
        {
            Refs_doc(&other, name, target, &places);
        }
    }
    return places;
}

Buf Refs_run(Server* server, Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    Dynarr_Place places = Refs_places(server, doc, line, column);
    Buf_add(&out, "[");
    for (int i = 0; i < places.len; i++)
    {
        Place place = places.data[i];
        if (i > 0)
        {
            Buf_add(&out, ",");
        }
        Define_location(&out, place.path, place.line + 1, place.start, place.end);
    }
    Buf_add(&out, "]");
    return out;
}

static int Symbols_kind(Decl* decl)
{
    if (decl->kind == DeclKind_Func)
    {
        return 12;
    }
    if (decl->kind == DeclKind_Enum)
    {
        return 10;
    }
    if (decl->kind == DeclKind_Var)
    {
        return 13;
    }
    if (decl->kind == DeclKind_Struct)
    {
        return 23;
    }
    if (decl->kind == DeclKind_Alias)
    {
        return 5;
    }
    if (decl->kind == DeclKind_Macro)
    {
        return 14;
    }
    if (decl->kind == DeclKind_Trait)
    {
        return 11;
    }
    return 0;
}

static String Symbols_name(Decl* decl)
{
    Buf name = (Buf){ 0 };
    int i = 0;
    if (decl->kind != DeclKind_Func)
    {
        return decl->name;
    }
    while (i < decl->path.len)
    {
        if (i > 0)
        {
            Buf_add(&name, "::");
        }
        Buf_add_str(&name, decl->path.data[i]);
        i = i + 1;
    }
    return Buf_text(name);
}

static void Symbols_item(Buf* out, Decl* decl, int kind)
{
    if (out->len > 1)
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
    Buf_add(&out, "[");
    while (doc->unit.kind == MaybeKind_Just && i < doc->unit.value.main_len)
    {
        Decl* decl = &doc->unit.value.decls.data[i];
        int kind = Symbols_kind(decl);
        if (kind > 0)
        {
            Symbols_item(&out, decl, kind);
        }
        i = i + 1;
    }
    Buf_add(&out, "]");
    return out;
}

static int Signature_open(String before, int* active)
{
    int i = before.len - 1;
    int depth = 0;
    active[0] = 0;
    while (i >= 0)
    {
        char c = before.data[i];
        if (c == ')' || c == ']')
        {
            depth = depth + 1;
        }
        else if ((c == '(' || c == '[') && depth > 0)
        {
            depth = depth - 1;
        }
        else if (c == '(')
        {
            return i;
        }
        else if (c == ',' && depth == 0)
        {
            active[0] = active[0] + 1;
        }
        i = i - 1;
    }
    return -1;
}

static Dynarr_String Signature_path(String callee)
{
    Dynarr_String path = (Dynarr_String){ 0 };
    if (String_ends(callee, ">"))
    {
        while (callee.len > 0 && callee.data[callee.len - 1] != '<')
        {
            callee.len = callee.len - 1;
        }
        callee.len = callee.len - 3;
    }
    while (callee.len > 0)
    {
        String rest = Text_drop_word(callee);
        String part = (String){ .data = callee.data + rest.len, .len = callee.len - rest.len, };
        Dynarr_push_String(&path, part);
        callee = rest;
        if (!String_ends(callee, "::"))
        {
            break;
        }
        callee.len = callee.len - 2;
    }
    int i = 0;
    while (i < path.len / 2)
    {
        String part = path.data[i];
        path.data[i] = path.data[path.len - 1 - i];
        path.data[path.len - 1 - i] = part;
        i = i + 1;
    }
    return path;
}

void Signature_label(Decl* decl, Buf* label, Buf* params)
{
    int i = 0;
    while (i < decl->path.len)
    {
        if (i > 0)
        {
            Buf_add(label, "::");
        }
        Buf_add_str(label, decl->path.data[i]);
        i = i + 1;
    }
    i = 0;
    while (i < decl->generics.len)
    {
        if (i == 0)
        {
            Buf_add(label, "<");
        }
        else
        {
            Buf_add(label, ", ");
        }
        Buf_add_str(label, decl->generics.data[i]);
        i = i + 1;
    }
    if (decl->generics.len > 0)
    {
        Buf_add(label, ">");
    }
    Buf_add(label, "(");
    i = 0;
    while (i < decl->fields.len)
    {
        if (i > 0)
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
        i = i + 1;
    }
    if (decl->is_variadic)
    {
        Buf_add(label, i > 0 ? ", ..." : "...");
    }
    Buf_add(label, ")");
    if (decl->type != 0)
    {
        Buf_add(label, " -> ");
        Type_add_text(decl->type[0], label);
    }
}

Buf Signature_run(Doc* doc, int line, int column)
{
    Buf out = (Buf){ 0 };
    Buf label = (Buf){ 0 };
    Buf params = (Buf){ 0 };
    String before = String_head(Text_line(doc->text, line), column);
    int active = 0;
    int open = Signature_open(before, &active);
    int index = -1;
    if (open >= 0 && doc->unit.kind == MaybeKind_Just)
    {
        Eval eval = Look_eval(doc, line);
        Dynarr_String path = Signature_path(String_head(before, open));
        index = Eval_find_call(&eval, path);
        if (index >= 0)
        {
            index = Look_impl_of(&eval, index, String_sub(Text_line(doc->text, line), open, Text_line(doc->text, line).len));
        }
    }
    if (index < 0)
    {
        Buf_add(&out, "null");
        return out;
    }
    Decl* decl = &doc->unit.value.decls.data[index];
    Signature_label(decl, &label, &params);
    Buf_add(&out, "{\"signatures\":[{\"label\":");
    Buf_add_json(&out, Buf_text(label));
    Hover_add_docs(doc, decl, &out);
    Buf_add(&out, ",\"parameters\":[");
    Buf_add_str(&out, Buf_text(params));
    Buf_add(&out, "]}],\"activeSignature\":0,\"activeParameter\":");
    Buf_add_int(&out, active);
    Buf_add(&out, "}");
    return out;
}

static void Rename_range(Buf* out, int line, int start, int end)
{
    Buf_add(out, "\"range\":{\"start\":{\"line\":");
    Buf_add_int(out, line);
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, start);
    Buf_add(out, "},\"end\":{\"line\":");
    Buf_add_int(out, line);
    Buf_add(out, ",\"character\":");
    Buf_add_int(out, end);
    Buf_add(out, "}}");
}

static void Rename_file(Buf* out, Dynarr_Place places, char* path, String name)
{
    Buf uri = (Buf){ 0 };
    int first = 1;
    Buf_add(&uri, "file://");
    Buf_add(&uri, Path_real(path));
    Buf_add_json(out, Buf_text(uri));
    Buf_add(out, ":[");
    for (int i = 0; i < places.len; i++)
    {
        if (!Path_same(places.data[i].path, path))
        {
            continue;
        }
        if (!first)
        {
            Buf_add(out, ",");
        }
        first = 0;
        Buf_add(out, "{");
        Rename_range(out, places.data[i].line, places.data[i].start, places.data[i].end);
        Buf_add(out, ",\"newText\":");
        Buf_add_json(out, name);
        Buf_add(out, "}");
    }
    Buf_add(out, "]");
}

Buf Rename_run(Server* server, Doc* doc, int line, int column, String name)
{
    Buf out = (Buf){ 0 };
    Spot target = (Spot){ 0 };
    Dynarr_charp paths = (Dynarr_charp){ 0 };
    if (!Define_spot(doc, line, column, &target) || !String_ends(String_from_c(target.file), ".elc"))
    {
        Buf_add(&out, "null");
        return out;
    }
    Dynarr_Place places = Refs_places(server, doc, line, column);
    Buf_add(&out, "{\"changes\":{");
    for (int i = 0; i < places.len; i++)
    {
        if (Refs_has(paths, places.data[i].path))
        {
            continue;
        }
        if (paths.len > 0)
        {
            Buf_add(&out, ",");
        }
        Dynarr_push_charp(&paths, places.data[i].path);
        Rename_file(&out, places, places.data[i].path, name);
    }
    Buf_add(&out, "}}");
    return out;
}

static int Semantic_is_keyword(String name)
{
    return String_is(name, "if") || String_is(name, "while") || String_is(name, "for") || String_is(name, "switch") || String_is(name, "return") || String_is(name, "func") || String_is(name, "struct") || String_is(name, "union") || String_is(name, "enum") || String_is(name, "typedef") || String_is(name, "static") || String_is(name, "inline") || String_is(name, "case") || String_is(name, "default") || String_is(name, "else") || String_is(name, "break") || String_is(name, "continue") || String_is(name, "true") || String_is(name, "false") || String_is(name, "sizeof") || String_is(name, "const") || String_is(name, "trait") || String_is(name, "impl") || String_is(name, "defer") || String_is(name, "do") || String_is(name, "yield");
}

static int Semantic_kind(Eval* eval, Token before, Token prev, Token tok, Token next)
{
    String name = tok.text;
    if (Semantic_is_keyword(name))
    {
        return -1;
    }
    if (String_is(prev.text, "struct") || String_is(prev.text, "union"))
    {
        return 1;
    }
    if (String_is(prev.text, "."))
    {
        return 6;
    }
    if (String_is(next.text, "::"))
    {
        return (Eval_find(eval, DeclKind_Struct, name) >= 0 || Eval_find(eval, DeclKind_Enum, name) >= 0) ? 1 : 0;
    }
    if (String_is(prev.text, "::"))
    {
        if (Semantic_is_member(eval, before.text, name))
        {
            return 2;
        }
        if (Complete_is_ns(eval, before.text))
        {
            return Semantic_of(eval, Complete_full_name(eval, before.text, name), next);
        }
        return 3;
    }
    return Semantic_of(eval, name, next);
}

static int Semantic_is_member(Eval* eval, String owner, String name)
{
    for (int i = 0; i < eval->decls.len; i++)
    {
        Decl* decl = &eval->decls.data[i];
        if (decl->kind == DeclKind_Enum && Slice_has_String(Dynarr_slice_String(&decl->names), name) && (String_eq(decl->name, owner) || (String_ends(decl->name, "::") == 0 && decl->name.len > owner.len + 2 && String_eq(String_sub(decl->name, decl->name.len - owner.len, decl->name.len), owner) && decl->name.data[decl->name.len - owner.len - 1] == ':')))
        {
            return 1;
        }
    }
    return 0;
}

static int Semantic_of(Eval* eval, String name, Token next)
{
    int var = Eval_find(eval, DeclKind_Var, name);
    if (Eval_find(eval, DeclKind_Macro, name) >= 0 || (var >= 0 && eval->decls.data[var].is_macro))
    {
        return 4;
    }
    if (String_is(next.text, "("))
    {
        return 3;
    }
    if (Eval_find(eval, DeclKind_Struct, name) >= 0 || Eval_find(eval, DeclKind_Enum, name) >= 0 || Eval_find(eval, DeclKind_Alias, name) >= 0 || Eval_find(eval, DeclKind_Trait, name) >= 0 || is_number(name) || String_is(name, "void"))
    {
        return 1;
    }
    if (Eval_find(eval, DeclKind_Var, name) >= 0)
    {
        return 5;
    }
    return -1;
}

static int Semantic_column(char* text, char* at)
{
    char* start = at;
    while (start > text && start[-1] != '\n')
    {
        start = start - 1;
    }
    String line = (String){ .data = start, .len = at - start, };
    return Text_units(line, line.len);
}

Buf Semantic_run(Doc* doc)
{
    Buf out = (Buf){ 0 };
    Buf_add(&out, "{\"data\":[");
    if (doc->unit.kind == MaybeKind_Nothing)
    {
        Buf_add(&out, "]}");
        return out;
    }
    Eval eval = Eval_new(doc->unit.value.decls, 0, doc->unit.value.names);
    Lexer lexer = Lexer_new(doc->text);
    Token before = (Token){ 0 };
    Token prev = (Token){ 0 };
    Token tok = Lexer_next(&lexer);
    int last_line = 0;
    int last_column = 0;
    int count = 0;
    int directive = 0;
    Dynarr_String macros = (Dynarr_String){ 0 };
    while (tok.kind != TokenKind_End)
    {
        Token next = Lexer_next(&lexer);
        int kind = -1;
        if (tok.kind == TokenKind_Symbol && String_is(tok.text, "#") && prev.line != tok.line)
        {
            directive = tok.line;
        }
        if (tok.kind == TokenKind_Ident && tok.line == directive && (String_is(prev.text, "define") || String_is(prev.text, "undef")))
        {
            Dynarr_push_String(&macros, tok.text);
            kind = 4;
        }
        else if (tok.kind == TokenKind_Ident && tok.line != directive)
        {
            kind = Slice_has_String(Dynarr_slice_String(&macros), tok.text) ? 4 : Semantic_kind(&eval, before, prev, tok, next);
        }
        if (kind >= 0)
        {
            int line = tok.line - 1;
            int column = Semantic_column(doc->text, tok.text.data);
            if (count++ > 0)
            {
                Buf_add(&out, ",");
            }
            Buf_add_int(&out, line - last_line);
            Buf_add(&out, ",");
            Buf_add_int(&out, line == last_line ? column - last_column : column);
            Buf_add(&out, ",");
            Buf_add_int(&out, tok.text.len);
            Buf_add(&out, ",");
            Buf_add_int(&out, kind);
            Buf_add(&out, ",0");
            last_line = line;
            last_column = column;
        }
        before = prev;
        prev = tok;
        tok = next;
    }
    Buf_add(&out, "]}");
    return out;
}

static void Server_respond(String id, char* result)
{
    Buf out = (Buf){ 0 };
    Buf_add(&out, "{\"jsonrpc\":\"2.0\",\"id\":");
    Buf_add_str(&out, id);
    Buf_add(&out, ",\"result\":");
    Buf_add(&out, result);
    Buf_add(&out, "}");
    Io_send(&out);
}

static void Server_roots(Server* self, char* body)
{
    Maybe_String folders = Json_get(body, "workspaceFolders");
    if (folders.kind == MaybeKind_Just && String_starts(folders.value, String_from_c("[")))
    {
        char* at = String_to_c(folders.value);
        int len = 0;
        for (char* uri = Json_find(at, "uri", &len); uri != 0; uri = Json_find(uri + len, "uri", &len))
        {
            String raw = (String){ .data = uri, .len = len, };
            Dynarr_push_charp(&self->roots, Path_from_uri(Json_text(raw)));
        }
    }
    Maybe_String root = Json_get(body, "rootUri");
    if (self->roots.len == 0 && root.kind == MaybeKind_Just && String_starts(root.value, String_from_c("\"")))
    {
        Dynarr_push_charp(&self->roots, Path_from_uri(Json_text(root.value)));
    }
}

void Server_handle(Server* self, char* body)
{
    Maybe_String method = Json_get(body, "method");
    Maybe_String id = Json_get(body, "id");
    if (method.kind == MaybeKind_Nothing || String_starts(method.value, String_from_c("\"$/")))
    {
        return;
    }
    if (String_is(method.value, "\"initialize\""))
    {
        Buf result = (Buf){ 0 };
        Server_roots(self, body);
        Buf_add(&result, "{\"capabilities\":{\"textDocumentSync\":1,\"definitionProvider\":true,");
        Buf_add(&result, "\"hoverProvider\":true,\"referencesProvider\":true,\"documentSymbolProvider\":true,");
        Buf_add(&result, "\"signatureHelpProvider\":{\"triggerCharacters\":[\"(\",\",\"]},");
        Buf_add(&result, "\"renameProvider\":true,");
        Buf_add(&result, "\"semanticTokensProvider\":{\"full\":true,\"legend\":{\"tokenModifiers\":[],");
        Buf_add(&result, "\"tokenTypes\":[\"namespace\",\"type\",\"enumMember\",\"function\",\"macro\",\"variable\",\"property\"]}},");
        Buf_add(&result, "\"completionProvider\":{\"triggerCharacters\":[\".\",\":\",\"#\",\"\\\"\",\"/\",\"{\",\"<\"]}}}");
        Server_respond(id.value, result.data);
    }
    else if (String_is(method.value, "\"textDocument/didOpen\"") || String_is(method.value, "\"textDocument/didChange\""))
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
    else if (String_is(method.value, "\"textDocument/rename\""))
    {
        Server_rename(self, body, id.value);
    }
    else if (String_is(method.value, "\"textDocument/semanticTokens/full\""))
    {
        Server_semantic(self, body, id.value);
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
    else if (id.kind == MaybeKind_Just)
    {
        Server_respond(id.value, "null");
    }
}

static void Server_changed(Server* self, char* body)
{
    Maybe_String uri = Json_get(body, "uri");
    Maybe_String text = Json_get(body, "text");
    if (uri.kind == MaybeKind_Nothing || text.kind == MaybeKind_Nothing)
    {
        return;
    }
    Doc* doc = Server_doc(self, uri.value);
    doc->text = Json_text(text.value);
    Pre_flags(doc->path);
    Unit unit = Unit_check(doc->path, doc->text);
    if (unit.parsed)
    {
        doc->unit = Maybe_just_Unit(unit);
    }
    if (unit.diags.len == 0)
    {
        Publish_diags(doc, Server_c_diags(doc));
        return;
    }
    Publish_diags(doc, unit.diags);
}

static Dynarr_Diag Server_c_diags(Doc* doc)
{
    Unit unit = Unit_check(doc->path, doc->text);
    Transpiler transpiler = Transpiler_new(&unit);
    Transpiler_write(&transpiler);
    return transpiler.diags;
}

static Doc* Server_at(Server* self, char* body, int* line, int* column)
{
    Maybe_String uri = Json_get(body, "uri");
    Maybe_String at_line = Json_get(body, "line");
    Maybe_String at_column = Json_get(body, "character");
    if (uri.kind == MaybeKind_Nothing || at_line.kind == MaybeKind_Nothing || at_column.kind == MaybeKind_Nothing)
    {
        return 0;
    }
    Doc* doc = Server_doc(self, uri.value);
    line[0] = Text_int(at_line.value);
    column[0] = Text_int(at_column.value);
    if (doc->text != 0)
    {
        column[0] = Text_bytes(Text_line(doc->text, line[0]), column[0]);
    }
    return doc;
}

static void Server_complete(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, &line, &column);
    if (doc == 0)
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
    Doc* doc = Server_at(self, body, &line, &column);
    if (doc == 0)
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
    Doc* doc = Server_at(self, body, &line, &column);
    if (doc == 0)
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
    Doc* doc = Server_at(self, body, &line, &column);
    if (doc == 0)
    {
        Server_respond(id, "[]");
        return;
    }
    Server_respond(id, Refs_run(self, doc, line, column).data);
}

static void Server_signature(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, &line, &column);
    if (doc == 0)
    {
        Server_respond(id, "null");
        return;
    }
    Server_respond(id, Signature_run(doc, line, column).data);
}

static void Server_symbols(Server* self, char* body, String id)
{
    Maybe_String uri = Json_get(body, "uri");
    if (uri.kind == MaybeKind_Nothing)
    {
        Server_respond(id, "[]");
        return;
    }
    Server_respond(id, Symbols_run(Server_doc(self, uri.value)).data);
}

static void Server_rename(Server* self, char* body, String id)
{
    int line = 0;
    int column = 0;
    Doc* doc = Server_at(self, body, &line, &column);
    Maybe_String name = Json_get(body, "newName");
    if (doc == 0 || name.kind == MaybeKind_Nothing)
    {
        Server_respond(id, "null");
        return;
    }
    Server_respond(id, Rename_run(self, doc, line, column, String_from_c(Json_text(name.value))).data);
}

static void Server_semantic(Server* self, char* body, String id)
{
    Maybe_String uri = Json_get(body, "uri");
    if (uri.kind == MaybeKind_Nothing)
    {
        Server_respond(id, "null");
        return;
    }
    Server_respond(id, Semantic_run(Server_doc(self, uri.value)).data);
}

static Maybe_long Maybe_nothing_long(void)
{
    return (Maybe_long){ .kind = MaybeKind_Nothing, };
}

static Maybe_long Maybe_just_long(long value)
{
    return (Maybe_long){ .kind = MaybeKind_Just, .value = value, };
}

static Maybe_double Maybe_nothing_double(void)
{
    return (Maybe_double){ .kind = MaybeKind_Nothing, };
}

static Maybe_double Maybe_just_double(double value)
{
    return (Maybe_double){ .kind = MaybeKind_Just, .value = value, };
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

static Maybe_Type Maybe_just_Type(Type value)
{
    return (Maybe_Type){ .kind = MaybeKind_Just, .value = value, };
}

static Maybe_Type Maybe_nothing_Type(void)
{
    return (Maybe_Type){ .kind = MaybeKind_Nothing, };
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
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Doc) * self->cap, sizeof(Doc) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Dynarr_Var Dynarr_clone_Var(Dynarr_Var* self)
{
    Dynarr_Var copy = (Dynarr_Var){ .alloc = self->alloc, };
    Dynarr_extend_Var(&copy, Dynarr_slice_Var(self));
    return copy;
}

static void Dynarr_push_Place(Dynarr_Place* self, Place value)
{
    if (self->len == self->cap)
    {
        int cap = self->cap > 0 ? self->cap * 2 : 4;

        self->data = Alloc_resize(self->alloc, self->data, sizeof(Place) * self->cap, sizeof(Place) * cap);
        self->cap = cap;
    }

    self->data[self->len++] = value;
}

static Maybe_Unit Maybe_just_Unit(Unit value)
{
    return (Maybe_Unit){ .kind = MaybeKind_Just, .value = value, };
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

static int HashMap_has_String_char(HashMap_String_char* self, String key)
{
    return HashMap_find_String_char(self, key) >= 0;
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

static Maybe_int Maybe_nothing_int(void)
{
    return (Maybe_int){ .kind = MaybeKind_Nothing, };
}

static Maybe_int Maybe_just_int(int value)
{
    return (Maybe_int){ .kind = MaybeKind_Just, .value = value, };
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

static void Dynarr_extend_Var(Dynarr_Var* self, Slice_Var values)
{
    Dynarr_reserve_Var(self, self->len + values.len);
    for (int i = 0; i < values.len; i++)
    {
        Dynarr_push_Var(self, values.data[i]);
    }
}

static Slice_Var Dynarr_slice_Var(Dynarr_Var* self)
{
    return Slice_of_Var(self->data, self->len);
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

static void Dynarr_reserve_Var(Dynarr_Var* self, int cap)
{
    if (cap > self->cap)
    {
        self->data = Alloc_resize(self->alloc, self->data, sizeof(Var) * self->cap, sizeof(Var) * cap);
        self->cap = cap;
    }
}

static Slice_Var Slice_of_Var(Var* data, int len)
{
    return (Slice_Var){ .data = data, .len = len, };
}

