#include "global.h"

void error(char *m, int lineno) {
    fprintf(stderr, "line %d: %s", lineno, m);
    exit(1);
}