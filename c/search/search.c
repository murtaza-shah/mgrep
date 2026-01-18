#include "search.h"

#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include "../output/output.h"

#define PATH_BUF_SIZE 4096
#define LINE_BUF_SIZE 8192

static int is_dot_dir(const char *name) {
  return name[0] == '.' &&
         (name[1] == '\0' || (name[1] == '.' && name[2] == '\0'));
}

static const char *default_ignore_list[] = {
    ".git",  ".svn", ".hg",     "node_modules", "target",
    "build", "dist", ".vscode", ".idea",        NULL};

static int is_default_skip_candidate(const char *name) {
  for (int i = 0; default_ignore_list[i] != NULL; i++) {
    if (strcmp(name, default_ignore_list[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

static int should_skip_dir(const char *name) {
  return name[0] == '.' || is_default_skip_candidate(name);
}

static void search_line(const char *path, size_t line_no, const char *line,
                        const char *pattern, const SearchArgs *args) {
  size_t pat_len = strlen(pattern);
  if (pat_len == 0)
    return;

  const char *cur = line;
  while (1) {
    const char *found = strstr(cur, pattern);
    if (!found)
      break;
    size_t col = (size_t)(found - line) + 1;
    output_match(args->output, path, line_no, col, line);
    cur = found + pat_len;
  }
}

static void search_file(const char *path, const char *pattern,
                        const SearchArgs *args) {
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
    search_line(path, line_no, line_buf, pattern, args);
  }

  fclose(f);
}

static void walk_dir(const char *base, const char *pattern,
                     const SearchArgs *args) {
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
      walk_dir(path_buf, pattern, args);
    } else if (S_ISREG(st.st_mode)) {
      search_file(path_buf, pattern, args);
    }
  }

  closedir(dir);
}

void search_run(const SearchArgs *args) {
  if (!args || !args->pattern || !args->root)
    return;
  walk_dir(args->root, args->pattern, args);
}
