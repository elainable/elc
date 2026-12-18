#ifndef ELC_ELCS_H
#define ELC_ELCS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <strings.h>
#include <dirent.h>
#include <sys/stat.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_string.h"
#include "elcl_mem.h"
#include "elcl_buf.h"
#include "elcl_file.h"
#include "elcl_path.h"
#include "elcl_dynarr.h"
#include "elcc_unit.h"
#include "elcc_transpiler.h"

typedef struct Server Server;
#ifndef ELC_TYPEDEF_Dynarr_Doc
#define ELC_TYPEDEF_Dynarr_Doc
typedef struct Dynarr_Doc Dynarr_Doc;
#endif
typedef struct Doc Doc;
#ifndef ELC_TYPEDEF_Dynarr_charp
#define ELC_TYPEDEF_Dynarr_charp
typedef struct Dynarr_charp Dynarr_charp;
#endif
#ifndef ELC_TYPEDEF_Maybe_String
#define ELC_TYPEDEF_Maybe_String
typedef struct Maybe_String Maybe_String;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Diag
#define ELC_TYPEDEF_Dynarr_Diag
typedef struct Dynarr_Diag Dynarr_Diag;
#endif
#ifndef ELC_TYPEDEF_Maybe_Unit
#define ELC_TYPEDEF_Maybe_Unit
typedef struct Maybe_Unit Maybe_Unit;
#endif
#ifndef ELC_TYPEDEF_Maybe_Type
#define ELC_TYPEDEF_Maybe_Type
typedef struct Maybe_Type Maybe_Type;
#endif
#ifndef ELC_TYPEDEF_Dynarr_String
#define ELC_TYPEDEF_Dynarr_String
typedef struct Dynarr_String Dynarr_String;
#endif
typedef struct Spot Spot;
typedef struct Place Place;
#ifndef ELC_TYPEDEF_Dynarr_Place
#define ELC_TYPEDEF_Dynarr_Place
typedef struct Dynarr_Place Dynarr_Place;
#endif
#ifndef ELC_TYPEDEF_Dynarr_Var
#define ELC_TYPEDEF_Dynarr_Var
typedef struct Dynarr_Var Dynarr_Var;
#endif
#ifndef ELC_TYPEDEF_Slice_String
#define ELC_TYPEDEF_Slice_String
typedef struct Slice_String Slice_String;
#endif
#ifndef ELC_TYPEDEF_Slice_Var
#define ELC_TYPEDEF_Slice_Var
typedef struct Slice_Var Slice_Var;
#endif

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

#ifndef ELC_STRUCT_Maybe_String
#define ELC_STRUCT_Maybe_String
struct Maybe_String
{
    MaybeKind kind;
    String value;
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

#ifndef ELC_STRUCT_Maybe_Type
#define ELC_STRUCT_Maybe_Type
struct Maybe_Type
{
    MaybeKind kind;
    Type value;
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

#ifndef ELC_STRUCT_Slice_String
#define ELC_STRUCT_Slice_String
struct Slice_String
{
    String* data;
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
Decl* Look_literal(Eval* eval, char* text, char* at);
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
int Define_literal(Eval* eval, char* text, char* at, String name, Spot* spot);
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

#endif
