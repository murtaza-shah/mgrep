#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "arena.h"

#define PATH_BUF_SIZE 4096
#define LINE_BUF_SIZE 8192

static int is_dot_dir(const char *name) {
  return name[0] == '.' &&
         (name[1] == '\0' || (name[1] == '.' && name[2] == '\0'));
}

static int should_skip_dir(const char *name) {
  return name[0] == '.' || strcmp(name, ".git") == 0;
}

static void search_line(const char *path, size_t line_no, const char *line,
                        const char *pattern) {
  size_t pat_len = strlen(pattern);
  if (pat_len == 0)
    return;

  const char *cur = line;
  while (1) {
    const char *found = strstr(cur, pattern);
    if (!found)
      break;
    size_t col = (size_t)(found - line) + 1;
    printf("%s:%zu:%zu:%s\n", path, line_no, col, line);
    cur = found + pat_len;
  }
}

static void search_file(const char *path, const char *pattern) {
  FILE *f = fopen(path, "rb");
  if (!f)
    return;

  char line_buf[LINE_BUF_SIZE];
  size_t line_no = 0;

  while (fgets(line_buf, sizeof(line_buf), f)) {
    line_no++;
    size_t len = strlen(line_buf);
    if (len && line_buf[len - 1] == '\n')
      line_buf[len - 1] = '\0';
    search_line(path, line_no, line_buf, pattern);
  }

  fclose(f);
}

static void walk_dir(const char *base, const char *pattern) {
  DIR *dir = opendir(base);
  if (!dir)
    return;

  struct dirent *entry;
  char path_buf[PATH_BUF_SIZE];

  while ((entry = readdir(dir)) != NULL) {
    if (is_dot_dir(entry->d_name))
      continue;

    snprintf(path_buf, sizeof(path_buf), "%s/%s", base, entry->d_name);

    struct stat st;
    if (stat(path_buf, &st) != 0)
      continue;

    if (S_ISDIR(st.st_mode)) {
      if (should_skip_dir(entry->d_name))
        continue;
      walk_dir(path_buf, pattern);
    } else if (S_ISREG(st.st_mode)) {
      search_file(path_buf, pattern);
    }
  }

  closedir(dir);
}

typedef struct {
  int json_output;
} SearchArgs;

int parseSearchArgs(int argc, char **argv, SearchArgs *config) {
  config->json_output = 0;

  for (int i = 3; i < argc; i++) {
    if (strcmp(argv[i], "--json") == 0 || strcmp(argv[i], "-j") == 0) {
      config->json_output = 1;
    }
  }
  return 0;
}

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: %s <pattern> [path] [args]\n", argv[0]);
    fprintf(stderr, "Arg List:\n");
    fprintf(stderr, "\t--json | -j | Outputs results in JSON\n");
    return 1;
  }

  const char *pattern = argv[1];
  const char *root = (argc > 2) ? argv[2] : ".";

  size_t arena_size = 8 * 1024 * 1024;
  void *arena_mem = malloc(arena_size);
  if (!arena_mem) {
    fprintf(stderr, "arena alloc failed\n");
    return 1;
  }

  Arena arena = arena_make(arena_mem, arena_size);
  (void)arena;

  walk_dir(root, pattern);

  free(arena_mem);
  return 0;
}
