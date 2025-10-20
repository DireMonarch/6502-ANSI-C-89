#include <stdio.h>

int i = 12;

int main() {
    printf("global i = %d\n", i);
    {
        int i = 34;
        printf("local i = %d\n", i);
    }
    printf("global i after block = %d\n", i);
    return 0;
}