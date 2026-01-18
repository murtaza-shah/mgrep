#ifndef MURT_OUTPUT_JSON_H
#define MURT_OUTPUT_JSON_H

#include <stddef.h>
#include <stdio.h>

void json_write_escaped(FILE *out, const char *s);
void json_write_match(FILE *out, const char *path, size_t line, size_t col, const char *text);

#endif
