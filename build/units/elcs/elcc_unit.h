#ifndef ELC_ELCC_UNIT_H
#define ELC_ELCC_UNIT_H

#include <stdlib.h>
#include <sys/stat.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <glob.h>
#include <unistd.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_c.h"
#include "elcl_string.h"
#include "elcl_mem.h"
#include "elcl_buf.h"
#include "elcl_file.h"
#include "elcl_path.h"
#include "elcl_dynarr.h"
#include "elcl_hashmap.h"
#include "elcl_hashset.h"
#include "elcl_slice.h"
#include "elcc_parser.h"
#include "elcc_eval.h"

typedef struct Use Use;
typedef struct Unit Unit;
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
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
#ifndef ELC_TYPEDEF_Dynarr_charp
#define ELC_TYPEDEF_Dynarr_charp
typedef struct Dynarr_charp Dynarr_charp;
#endif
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
typedef struct CReader CReader;
#ifndef ELC_TYPEDEF_Dynarr_CToken
#define ELC_TYPEDEF_Dynarr_CToken
typedef struct Dynarr_CToken Dynarr_CToken;
#endif
typedef struct CToken CToken;
typedef struct NsNames NsNames;
typedef struct NsPass NsPass;
#ifndef ELC_TYPEDEF_HashMap_String_String
#define ELC_TYPEDEF_HashMap_String_String
typedef struct HashMap_String_String HashMap_String_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_NsNames
#define ELC_TYPEDEF_Dynarr_NsNames
typedef struct Dynarr_NsNames Dynarr_NsNames;
#endif
#ifndef ELC_TYPEDEF_Maybe_String
#define ELC_TYPEDEF_Maybe_String
typedef struct Maybe_String Maybe_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Type
#define ELC_TYPEDEF_Dynarr_Type
typedef struct Dynarr_Type Dynarr_Type;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Field
#define ELC_TYPEDEF_Dynarr_Field
typedef struct Dynarr_Field Dynarr_Field;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Bound
#define ELC_TYPEDEF_Dynarr_Bound
typedef struct Dynarr_Bound Dynarr_Bound;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Expr
#define ELC_TYPEDEF_Dynarr_Expr
typedef struct Dynarr_Expr Dynarr_Expr;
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
#ifndef ELC_TYPEDEF_HashMap_String_int
#define ELC_TYPEDEF_HashMap_String_int
typedef struct HashMap_String_int HashMap_String_int;
#endif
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
#ifndef ELC_TYPEDEF_Maybe_Type
#define ELC_TYPEDEF_Maybe_Type
typedef struct Maybe_Type Maybe_Type;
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

#ifndef ELC_STRUCT_Maybe_Type
#define ELC_STRUCT_Maybe_Type
struct Maybe_Type
{
    MaybeKind kind;
    Type value;
};
#endif

struct CDeclarator
{
    int at;
    Type type;
};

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

char* Unit_text(Unit* self, char* path);
Unit Unit_check(char* path, char* text);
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

#endif
