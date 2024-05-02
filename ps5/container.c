<<<<<<< HEAD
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

    struct container* memory = (struct container*)malloc(sizeof(struct container));
    if (memory == NULL) {
        return NULL;
    }

    memory->type = type;
    if (type == ROOM) {
        memory->room = (struct room*)entry;
    } else if (type == ITEM) {
        memory->item = (struct item*)entry;
    } else if (type == COMMAND) {
        memory->command = (struct command*)entry;
    } else if (type == TEXT) {
        memory->text = (char*)entry;
    } else {
        free(memory);
        return NULL;
    }
    memory->next = NULL;

    if (first == NULL) {
        return memory;
    }

    struct container* current = first;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = memory;

    return first;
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
=======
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

    struct container* memory = (struct container*)malloc(sizeof(struct container));
    if (memory == NULL) {
        return NULL;
    }

    memory->type = type;
    if (type == ROOM) {
        memory->room = (struct room*)entry;
    } else if (type == ITEM) {
        memory->item = (struct item*)entry;
    } else if (type == COMMAND) {
        memory->command = (struct command*)entry;
    } else if (type == TEXT) {
        memory->text = (char*)entry;
    } else {
        free(memory);
        return NULL;
    }
    memory->next = NULL;

    if (first == NULL) {
        return memory;
    }

    struct container* current = first;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = memory;

    return first;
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
>>>>>>> 1a4cdbe155972b25d1f72fc895034cecadcba4b5
