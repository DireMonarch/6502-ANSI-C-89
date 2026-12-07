#include "global.h"
#include "lexan.h"
#include "parser.h"
#include "generate.h"

void _usage(char **argv) {
    printf("Usage: %s [--debug] <source_file>\n", argv[0]);
    exit(1);
}


int main(int argc, char *argv[]) {

    char *filename;
    debug_mode = FALSE;
    switch(argc) {
        case 3:
            if (strcmp(argv[1], "--debug") == 0) {
                debug_mode = TRUE;
                filename = argv[2];
            } else {
                _usage(argv);
            }
            break;
        case 2:
            filename = argv[1];
            break;
        default:
            _usage(argv);
    }
  
    FILE *source = fopen(filename, "r");
    if (source == NULL) {
        printf("Could not open source file %s\n", argv[1]);
        exit(1);
    }


    /* load and lexical analyze file */
    TokenStream *ts = lexan(source);
    fclose(source);

    TokenStream *ts_out = create_token_stream();

    parse(ts, ts_out, stdout);

    printf("Visualizing token stream:\n");
    fvisualize_tokenstream(stdout, ts_out);

    generate_code(ts_out, stdout, stdout);
    
    return 0;
}   