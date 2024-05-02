#include <stdio.h>
#include <stdlib.h>
#include "item.h"
#include <string.h>


struct item* create_item(char* name, char* description, unsigned int properties) {
    if (name == NULL || description == NULL) {
        return NULL;
    }
    if (strlen(name) == 0 || strlen(description) == 0) {
        return NULL;
    }

    struct item* new = (struct item*)malloc(sizeof(struct item));
    if (new == NULL) {
        return NULL;
    }

    new->name = (char*)malloc(strlen(name) + 1);
    new->description = (char*)malloc(strlen(description) + 1);
    if (new->name == NULL || new->description == NULL) {
        free(new->name);
        free(new->description);
        free(new);
        
        return NULL;
    }

    strcpy(new->name, name);
    strcpy(new->description, description);

    new->properties = properties;

    return new;
}
struct item* destroy_item(struct item* item) {
    free(item->name);
    free(item->description);
    free(item);
    return NULL;
}
