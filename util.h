#pragma once
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdlib.h>
#include <string.h>

#define F_HANDLE(fname, buf, buf_len, inner) {\
  FILE *fptr = fopen(fname, "r"); \
  while(fgets(buf, buf_len, fptr)) {\
    inner \
  }\
  fclose(fptr);\
}


// vector
// hash map
// bin-tree
