#ifndef MURT_SEARCH_ARGS_H
#define MURT_SEARCH_ARGS_H

#include "../output/output.h"

typedef struct {
  const char *pattern;
  const char *root;
  OutputMode output;
  int json_output;
} SearchArgs;

#endif
