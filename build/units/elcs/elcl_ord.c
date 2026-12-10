#include "elcl_ord.h"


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

