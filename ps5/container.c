#include "container.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct container* create_container(struct container* first, enum container_type type, void* entry) {
    if (entry == NULL) {
        return NULL;
    }

    if (first != NULL && first->type != type) {
        return NULL;
    }

    struct container* memory2 = (struct container*)malloc(sizeof(struct container));
    if (memory2 == NULL) {
        return NULL;
    }

    memory2->type = type;
    if (type == ROOM) {
        memory2->room = (struct room*)entry;
    } else if (type == ITEM) {
        memory2->item = (struct item*)entry;
    } else if (type == COMMAND) {
        memory2->command = (struct command*)entry;
    } else if (type == TEXT) {
        memory2->text = (char*)entry;
    } else {
        free(memory2);
        return NULL;
    }
    memory2->next = NULL;

    if (first == NULL) {
        return memory2;
    }

    struct container* current1 = first;
    while (current1->next != NULL) {
        current1 = current1->next;
    }
    current1->next = memory2;

    return memory2;
}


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
