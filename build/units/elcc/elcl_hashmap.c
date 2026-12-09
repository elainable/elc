#include "elcl_hashmap.h"

static int HashMap_hash(String key);

static int HashMap_hash(String key)
{
    unsigned h = 2166136261u;

    for (int i = 0; i < key.len; i++)
    {
        h = (h ^ (unsigned char)key.data[i]) * 16777619u;
    }

    return (int)(h & 0x7fffffff);
}

