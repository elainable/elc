#ifndef ELC_ELCC_TRANSPILER_H
#define ELC_ELCC_TRANSPILER_H

#include <string.h>
#include <ctype.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_mem.h"
#include "elcl_buf.h"
#include "elcl_dynarr.h"
#include "elcl_hashmap.h"
#include "elcl_slice.h"
#include "elcc_ast.h"
#include "elcc_eval.h"
#include "elcc_unit.h"
#include "elcc_parser.h"

typedef struct Inst Inst;
#ifndef ELC_TYPEDEF_Dynarr_Type
#define ELC_TYPEDEF_Dynarr_Type
typedef struct Dynarr_Type Dynarr_Type;
#endif
typedef struct Transpiler Transpiler;
#ifndef ELC_TYPEDEF_Dynarr_charp
#define ELC_TYPEDEF_Dynarr_charp
typedef struct Dynarr_charp Dynarr_charp;
#endif
#ifndef ELC_TYPEDEF_Dynarr_String
#define ELC_TYPEDEF_Dynarr_String
typedef struct Dynarr_String Dynarr_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Inst
#define ELC_TYPEDEF_Dynarr_Inst
typedef struct Dynarr_Inst Dynarr_Inst;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Stat
#define ELC_TYPEDEF_Dynarr_Stat
typedef struct Dynarr_Stat Dynarr_Stat;
#endif
#ifndef ELC_TYPEDEF_HashMap_String_String
#define ELC_TYPEDEF_HashMap_String_String
typedef struct HashMap_String_String HashMap_String_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_int
#define ELC_TYPEDEF_Dynarr_int
typedef struct Dynarr_int Dynarr_int;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
#ifndef ELC_TYPEDEF_Maybe_Type
#define ELC_TYPEDEF_Maybe_Type
typedef struct Maybe_Type Maybe_Type;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Expr
#define ELC_TYPEDEF_Dynarr_Expr
typedef struct Dynarr_Expr Dynarr_Expr;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Maybe_Type
#define ELC_TYPEDEF_Dynarr_Maybe_Type
typedef struct Dynarr_Maybe_Type Dynarr_Maybe_Type;
#endif
#ifndef ELC_TYPEDEF_Maybe_String
#define ELC_TYPEDEF_Maybe_String
typedef struct Maybe_String Maybe_String;
#endif
#ifndef ELC_TYPEDEF_Slice_String
#define ELC_TYPEDEF_Slice_String
typedef struct Slice_String Slice_String;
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

struct Inst
{
    Decl* decl;
    Dynarr_Type args;
};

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

#ifndef ELC_STRUCT_Maybe_Type
#define ELC_STRUCT_Maybe_Type
struct Maybe_Type
{
    MaybeKind kind;
    Type value;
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

#ifndef ELC_STRUCT_Maybe_String
#define ELC_STRUCT_Maybe_String
struct Maybe_String
{
    MaybeKind kind;
    String value;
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

#endif
