#ifndef MURT_OUTPUT_H
#define MURT_OUTPUT_H

#include <stddef.h>

typedef enum { OUT_PLAIN, OUT_JSON } OutputMode;

void output_match(OutputMode mode, const char *path, size_t line, size_t col, const char *text);

#endif
