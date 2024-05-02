#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

struct parser* create_parser() {
    struct parser* memory1 = (struct parser*)malloc(sizeof(struct parser));
    if (memory1 == NULL) {
        return NULL;
    }
    struct command* command1 = create_command("KONIEC", "Príkaz ukončí rozohratú hru. Nastaví príslušný stav hry.", "(KONIEC|QUIT|EXIT)", 1);
    
    struct container* first = create_container(NULL, COMMAND, command1);
    memory1->history = NULL;
    memory1->commands = first;
    
    return memory1;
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
