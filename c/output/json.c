#include "json.h"

void json_write_escaped(FILE *out, const char *s) {
  fputc('"', out);
  for (; *s; s++) {
    switch (*s) {
    case '"':
      fputs("\\\"", out);
      break;
    case '\\':
      fputs("\\\\", out);
      break;
    case '\n':
      fputs("\\n", out);
      break;
    case '\r':
      fputs("\\r", out);
      break;
    case '\t':
      fputs("\\t", out);
      break;
    default:
      fputc(*s, out);
    }
  }
  fputc('"', out);
}

void json_write_match(FILE *out, const char *path, size_t line, size_t col,
                      const char *text) {
  fputs("{\"path\":", out);
  json_write_escaped(out, path);
  fprintf(out, ",\"line\":%zu,\"col\":%zu,\"text\":", line, col);
  json_write_escaped(out, text);
  fputs("}\n", out);
}
