#include <stdio.h>
#include <stdlib.h>

#include "arena.h"
#include "cli/args.h"
#include "output/output.h"
#include "search/search.h"

int main(int argc, char **argv) {
  SearchArgs args;

  if (parse_search_args(argc, argv, &args) != 0 || args.pattern == NULL) {
    fprintf(stderr, "usage: %s <pattern> [path] [args]\n", argv[0]);
    fprintf(stderr, "Arg List:\n");
    fprintf(stderr, "\t--json | -j | Outputs results in JSON\n");
    return 1;
  }

  size_t arena_size = 8 * 1024 * 1024;
  void *arena_mem = malloc(arena_size);
  if (!arena_mem) {
    fprintf(stderr, "arena alloc failed\n");
    return 1;
  }

  Arena arena = arena_make(arena_mem, arena_size);
  (void)arena;

  SearchArgs search_args = args;
  search_args.output = args.json_output ? OUT_JSON : OUT_PLAIN;
  search_run(&search_args);

  free(arena_mem);
  return 0;
}
