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

    struct item* new1 = (struct item*)malloc(sizeof(struct item));
    if (new1 == NULL) {
        return NULL;
    }

    new1->name = (char*)malloc(strlen(name) + 1);
    new1->description = (char*)malloc(strlen(description) + 1);
    if (new1->name == NULL || new1->description == NULL) {
        free(new1->name);
        free(new1->description);
        free(new1);
        
        return NULL;
    }

    strcpy(new1->name, name);
    strcpy(new1->description, description);

    new1->properties = properties;

    return new1;
}
struct item* destroy_item(struct item* item) {
    free(item->name);
    free(item->description);
    free(item);
    return NULL;
}
