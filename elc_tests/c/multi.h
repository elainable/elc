/* read by test_c_names.elc: several names in one declaration */
struct pair { int x, y; const char *name, tag[4]; int (*cb)(int, int), n; };
int pair_count, *pair_last, pair_seen[3];
