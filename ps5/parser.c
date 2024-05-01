#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

struct parser* create_parser();
struct parser* destroy_parser(struct parser* parser) {
    if (parser == NULL) {
        return NULL;
    }
    
    if (parser->history != NULL) {
        destroy_container(parser->history);
    }
    
    if (parser->commands != NULL) {
        destroy_container(parser->commands);
    }

    free(parser);

    return NULL;
}
struct command* parse_input(struct parser* parser, char* input);
