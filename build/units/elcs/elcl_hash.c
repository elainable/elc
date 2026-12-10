#include "elcl_hash.h"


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

