#include "elcs.h"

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
static Maybe_String Maybe_nothing_String(void);
static Maybe_String Maybe_just_String(String value);
static Maybe_Unit Maybe_nothing_Unit(void);
static void Dynarr_push_Doc(Dynarr_Doc* self, Doc value);
static Decl* Mem_box_Decl(Decl value);
static Dynarr_Var Dynarr_clone_Var(Dynarr_Var* self);
static int Slice_has_String(Slice_String self, String value);
static Slice_String Dynarr_slice_String(Dynarr_String* self);
static void Dynarr_push_String(Dynarr_String* self, String value);
static char* Unit_lib(char* path);
static void Dynarr_push_charp(Dynarr_charp* self, char* value);
static int Unit_is_prelude(String name);
static char* Unit_prelude_dir(char* path);
static void Dynarr_push_Place(Dynarr_Place* self, Place value);
static Maybe_Unit Maybe_just_Unit(Unit value);
static int is_number(String name);
static Decl* Mem_alloc_Decl(int count);
static void Dynarr_extend_Var(Dynarr_Var* self, Slice_Var values);
static Slice_Var Dynarr_slice_Var(Dynarr_Var* self);
static int Slice_find_String(Slice_String self, String value);
static Slice_String Slice_of_String(String* data, int len);
static int Unit_is_dir(char* path);
static char* Unit_installed(void);
static char* Unit_prelude_name(int i);
static char* Unit_installed_prelude(void);
static void Dynarr_reserve_Var(Dynarr_Var* self, int cap);
static void Dynarr_push_Var(Dynarr_Var* self, Var value);
static Slice_Var Slice_of_Var(Var* data, int len);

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
    while (c > text && Text_is_word(c[-1]))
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

Decl* Look_literal(Eval* eval, char* text, char* at)
{
    String type = Text_literal_type(text, at);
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
        Complete_snippet(out, "elcl::{}", "elcl::{$1}");
        Complete_some_files(doc, "\"./", "\"", 0, out);
    }
    else if (String_is(before, "#module "))
    {
        Complete_some_files(doc, "\"./", "\"", 1, out);
    }
    else if (String_starts(before, String_from_c("#include")) && String_ends(before, "::"))
    {
        Complete_libs(doc, "{", "}", out);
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
    else if (String_starts(before, String_from_c("#include")) && String_has(before, '{'))
    {
        Complete_libs(doc, "", "", out);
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
            Complete_members(&eval, Look_literal(&eval, doc->text, before.data + before.len - 1), out);
        }
        else
        {
            Complete_members(&eval, Look_struct_of(&eval, receiver), out);
        }
    }
    else if (String_ends(before, "::"))
    {
        before.len = before.len - 2;
        String path = Complete_path_before(before);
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

char* Complete_lib_name(char* file, char* text)
{
    size_t len = strlen(file);

    if (strncmp(file, "elcl_", 5) != 0 || len < 10 || strcmp(file + len - 4, ".elc") != 0)
    {
        free(text);
        return 0;
    }

    char    *name = strndup(file + 5, len - 9);
    size_t  n = len - 9;

    if (strchr(name, '_'))
    {
        free(name);
        free(text);
        return 0;
    }

    name[0] = toupper((unsigned char)name[0]);

    for (char *c = text; c && *c; c++)
    {
        char *word = strncmp(c, "struct ", 7) == 0 ? c + 7 : strncmp(c, "trait ", 6) == 0 ? c + 6
            : strncmp(c, "func ", 5) == 0 ? c + 5 : 0;

        if (word && strncasecmp(word, name, n) == 0 && !isalnum((unsigned char)word[n]) && word[n] != '_')
        {
            memcpy(name, word, n);
            break;
        }
    }

    free(text);

    return name;
}

void Complete_libs(Doc* doc, char* open, char* close, Buf* out)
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
        char* name = Complete_lib_name(Path_base(entry), File_read(entry));
        if (name != 0)
        {
            Buf label = (Buf){ 0 };
            Buf_add(&label, open);
            Buf_add(&label, name);
            Buf_add(&label, close);
            Complete_item(out, Buf_text(label), 9);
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
            return Define_literal(&eval, doc->text, before.data + before.len, name, spot);
        }
        return Define_member(&eval, receiver, name, spot);
    }
    if (String_ends(before, "::"))
    {
        before.len = before.len - 2;
        String after = String_sub(text, Text_word_end(text, column), text.len);
        String path = Complete_path_before(before);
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
    String word = name;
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
    Buf path = (Buf){ 0 };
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
    String name = Define_name(doc, line, column);
    if (!String_has(text, '{') || name.len == 0 || String_is(name, "elcl") || String_is(name, "elcp"))
    {
        return 0;
    }
    if (Unit_is_prelude(name))
    {
        Buf_add(&path, Unit_prelude_dir(doc->path));
        Buf_add(&path, "/elcp_");
    }
    else
    {
        Buf_add(&path, Unit_lib(doc->path));
        Buf_add(&path, "/elcl_");
    }
    Buf_add(&path, Unit_lower(name));
    Buf_add(&path, ".elc");
    Define_location(out, path.data, 1, 0, 0);
    return 1;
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

int Define_literal(Eval* eval, char* text, char* at, String name, Spot* spot)
{
    return Define_field(eval, Look_literal(eval, text, at), name, spot);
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
        return Eval_is_enum_member(eval, before.text, name) ? 2 : 3;
    }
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

static Decl* Mem_box_Decl(Decl value)
{
    Decl* at = Mem_alloc_Decl(1);
    at[0] = value;
    return at;
}

static Dynarr_Var Dynarr_clone_Var(Dynarr_Var* self)
{
    Dynarr_Var copy = (Dynarr_Var){ .alloc = self->alloc, };
    Dynarr_extend_Var(&copy, Dynarr_slice_Var(self));
    return copy;
}

static int Slice_has_String(Slice_String self, String value)
{
    return Slice_find_String(self, value) >= 0;
}

static Slice_String Dynarr_slice_String(Dynarr_String* self)
{
    return Slice_of_String(self->data, self->len);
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

static Decl* Mem_alloc_Decl(int count)
{
    return malloc(sizeof(Decl) * count);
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

static Slice_String Slice_of_String(String* data, int len)
{
    return (Slice_String){ .data = data, .len = len, };
}

static int Unit_is_dir(char* path)
{
    struct stat info;

    return stat(path, &info) == 0 && S_ISDIR(info.st_mode);
}

static char* Unit_installed(void)
{
#ifdef ELCL_DEFAULT
    return ELCL_DEFAULT;
#else
    return 0;
#endif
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

static char* Unit_installed_prelude(void)
{
#ifdef ELCP_DEFAULT
    return ELCP_DEFAULT;
#else
    return 0;
#endif
}

static void Dynarr_reserve_Var(Dynarr_Var* self, int cap)
{
    if (cap > self->cap)
    {
        self->data = Alloc_resize(self->alloc, self->data, sizeof(Var) * self->cap, sizeof(Var) * cap);
        self->cap = cap;
    }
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

static Slice_Var Slice_of_Var(Var* data, int len)
{
    return (Slice_Var){ .data = data, .len = len, };
}

