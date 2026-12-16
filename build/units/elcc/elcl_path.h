#ifndef ELC_ELCL_PATH_H
#define ELC_ELCL_PATH_H

#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <stdio.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_string.h"
#include "elcl_buf.h"


char* Path_dir(char* path);
char* Path_base(char* path);
char* Path_join(char* dir, String name);
char* Path_real(char* path);
int Path_same(char* path, char* other);
char* Path_from_uri(char* uri);
char* Path_entry(char* dir, char* ext, int index);

#endif
