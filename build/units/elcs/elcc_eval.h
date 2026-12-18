#ifndef ELC_ELCC_EVAL_H
#define ELC_ELCC_EVAL_H

#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_mem.h"
#include "elcl_buf.h"
#include "elcl_dynarr.h"
#include "elcl_hashmap.h"
#include "elcc_ast.h"
#include "elcc_diag.h"
#include "elcc_parser.h"

typedef struct Eval Eval;
#ifndef ELC_TYPEDEF_Dynarr_Decl
#define ELC_TYPEDEF_Dynarr_Decl
typedef struct Dynarr_Decl Dynarr_Decl;
#endif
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
#ifndef ELC_TYPEDEF_Dynarr_Var
#define ELC_TYPEDEF_Dynarr_Var
typedef struct Dynarr_Var Dynarr_Var;
#endif
typedef struct Var Var;
#ifndef ELC_TYPEDEF_Dynarr_Type
#define ELC_TYPEDEF_Dynarr_Type
typedef struct Dynarr_Type Dynarr_Type;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
#ifndef ELC_TYPEDEF_Maybe_Type
#define ELC_TYPEDEF_Maybe_Type
typedef struct Maybe_Type Maybe_Type;
#endif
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
#ifndef ELC_TYPEDEF_Slice_String
#define ELC_TYPEDEF_Slice_String
typedef struct Slice_String Slice_String;
#endif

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

#ifndef ELC_STRUCT_Slice_String
#define ELC_STRUCT_Slice_String
struct Slice_String
{
    String* data;
    int len;
};
#endif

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

#endif
