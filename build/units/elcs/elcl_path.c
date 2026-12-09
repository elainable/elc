#include "elcl_path.h"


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

