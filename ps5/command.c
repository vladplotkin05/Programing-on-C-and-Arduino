#include <stdio.h>
#include <stddef.h>
#include "command.h"
#include <stdlib.h>

struct command* create_command(char* name, char* description, char* pattern, size_t nmatch) ;


struct command* destroy_command(struct command* command) {
    if (command == NULL) {
        return NULL;
    }
    
    if(command->name != NULL){
        free(command->name);
    }
    if(command->description != NULL){
        free(command->description);
    }
    if (command->groups != NULL) {
        for (int i = 0; i < command->nmatch; i++) {
            free(command->groups[i]);
        }
        free(command->groups);

    }    
    free(command);

    return NULL;
}