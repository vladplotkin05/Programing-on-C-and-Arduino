<<<<<<< HEAD
#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

struct parser* create_parser() {
    struct parser* memory = (struct parser*)malloc(sizeof(struct parser));
    if (memory == NULL) {
        return NULL;
    }
    
    memory->history = NULL;
    memory->commands = NULL;
    
    return memory;
}

struct parser* destroy_parser(struct parser* parser) {
    if (parser == NULL) {
        return NULL;
    }
    
    if (parser->history != NULL) {
        destroy_containers(parser->history);
    }
    
    if (parser->commands != NULL) {
        destroy_containers(parser->commands);
    }

    free(parser);

    return NULL;
}
struct command* parse_input(struct parser* parser, char* input);
=======
#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

struct parser* create_parser();
struct parser* destroy_parser(struct parser* parser) {
    if (parser == NULL) {
        return NULL;
    }
    
    if (parser->history != NULL) {
        destroy_containers(parser->history);
    }
    
    if (parser->commands != NULL) {
        destroy_containers(parser->commands);
    }

    free(parser);

    return NULL;
}
struct command* parse_input(struct parser* parser, char* input);
>>>>>>> 3b2e975236b2147420712466b27e42bf64e7bc14
