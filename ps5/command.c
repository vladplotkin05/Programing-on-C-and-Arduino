#include <stdio.h>
#include <stddef.h>
#include "command.h"
#include <stdlib.h>
#include <string.h>

struct command* create_command(char* name, char* description, char* pattern, size_t nmatch) {
    if (name == NULL || description == NULL || strlen(name) < 1 || strlen(description) < 1) {
        return NULL;
    }

    struct command* command = (struct command*)malloc(sizeof(struct command));
    if (command == NULL) {
        return NULL;
    }

    command->name = (char*)malloc(strlen(name) + 1);
    if (command->name == NULL) {
        free(command);
        return NULL;
    }
    strcpy(command->name, name);

    command->description = (char*)malloc(strlen(description) + 1);
    if (command->description == NULL) {
        free(command->name);
        free(command);
        return NULL;
    }
    strcpy(command->description, description);

    if (pattern != NULL && strlen(pattern) > 0) {
        if (regcomp(&command->preg, pattern, REG_EXTENDED | REG_ICASE) != 0) {
            free(command->name);
            free(command->description);
            free(command);
            return NULL;
        }
    }

    command->nmatch = nmatch;

    return command;
}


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
        for (size_t i = 0; i < command->nmatch; i++) {
            if (command->groups[i] != NULL) {
                free(command->groups[i]);
            }
        }
        free(command->groups);
    }    
    free(command);

    return NULL;
}
