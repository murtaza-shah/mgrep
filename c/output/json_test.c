#include "json.h"

int main(void) {
    json_write_match(stdout, "src/main.c", 12, 3, "hello \"world\"\nnext");
    return 0;
}
