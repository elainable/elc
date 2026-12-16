#ifndef ELC_ELCL_FILE_H
#define ELC_ELCL_FILE_H

#include <stdio.h>
#include <stdlib.h>
#include "elcp_maybe.h"
#include "elcp_result.h"
#include "elcl_string.h"


char* File_read(char* path);
int File_write(char* path, String text);

#endif
