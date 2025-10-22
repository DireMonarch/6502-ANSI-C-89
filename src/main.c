#include "global.h"
#include "lexan.h"
#include "parser.h"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <source>\n", argv[0]);
        exit(1);
    }
    FILE *source = fopen(argv[1], "r");
    if (source == NULL) {
        printf("Could not open source file %s\n", argv[1]);
        exit(1);
    }
    // target = fopen(argv[2], "w");
    // if (target == NULL) {
    //     printf("Could not open target file %s\n", argv[2]);
    //     exit(1);
    // }

    /* load and lexical analyze file */
    TokenStream *ts = lexan(source);
    fclose(source);

    TokenStream *ts_out = create_token_stream();

    parse(ts, ts_out, stdout);

    fvisualize_tokenstream(stdout, ts_out);

    return 0;
}   