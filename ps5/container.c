#include "container.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct container* create_container(struct container* first, enum container_type type, void* entry);


struct container* destroy_containers(struct container* first) {
    if (first == NULL) {
        return NULL;
    }
    if (first->next != NULL) {
        destroy_containers(first->next);
    }
    if (first->type == ROOM) {
        destroy_room(first->room);
        free(first);
        return NULL;
    }
    if (first->type == ITEM) {
        destroy_item(first->item);
        free(first);
        return NULL;
    }
    if (first->type == COMMAND) {
        destroy_command(first->command);
        free(first);
        return NULL;
    }    
    free(first);

    return NULL;
}

void* get_from_container_by_name(struct container *first, const char *name);

struct container* remove_container(struct container *first, void *entry);
