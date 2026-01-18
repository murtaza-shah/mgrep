#include "output.h"

#include <stdio.h>

#include "json.h"

void output_match(OutputMode mode, const char *path, size_t line, size_t col,
                  const char *text) {
  if (mode == OUT_JSON) {
    json_write_match(stdout, path, line, col, text);

    return;
  }

  printf("%s:%zu:%zu:%s\n", path, line, col, text);
}
