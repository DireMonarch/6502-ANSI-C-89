#include "symboltable.h"

int hash(char *s) {
    char *p;
    unsigned h = 0, g;
    for (p = s; *p != EOS; ++p) {
        h = (h << 4) + (*p);
        if ((g = h & 0xF0000000)) {
            h ^= g >> 24;
            h ^= g;
        }
    }
    return h % PRIME;
}

