#include "args.h"

#include <string.h>

int parse_search_args(int argc, char **argv, SearchArgs *config) {
  config->pattern = NULL;
  config->root = ".";
  config->json_output = 0;

  if (argc >= 2) {
    config->pattern = argv[1];
  }
  if (argc >= 3) {
    config->root = argv[2];
  }

  for (int i = 3; i < argc; i++) {
    if (strcmp(argv[i], "--json") == 0 || strcmp(argv[i], "-j") == 0) {
      config->json_output = 1;
    }
  }

  return 0;
}
