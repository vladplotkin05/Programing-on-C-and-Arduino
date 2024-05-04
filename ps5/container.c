#include "container.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct container* create_container(struct container* first, enum container_type type, void* entry) {
    if (entry == NULL) {
        return NULL;
    }

    if (first != NULL && first->type != type) {
        return NULL;
    }

    struct container* memory2 = calloc(1, sizeof(struct container));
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
    
    struct container* next = first->next;
    
    if (first->type == ROOM) {
        destroy_room(first->room);
    }
    else if (first->type == ITEM) {
        destroy_item(first->item);
    }
    else if (first->type == COMMAND) {
        destroy_command(first->command);
    }
    else if (first->type == TEXT) {
        free(first->text);
    }
    free(first);

    return destroy_containers(next);
}

void *get_from_container_by_name(struct container *first, const char *name) {
    if (first == NULL || name == NULL || strlen(name) <= 0) {
        return NULL;
    }

    struct container *last = first;
    while (last != NULL) {
        if (last->type == ROOM) {
            if (strcmp(last->room->name, name) == 0) {
                return last->room;
            }
        } else if (last->type == ITEM) {
            if (strcmp(last->item->name, name) == 0) {
                return last->item;
            }
        } else if (last->type == COMMAND) {
            if (strcmp(last->command->name, name) == 0) {
                return last->command;
            }
        } else if (last->type == TEXT) {
            if (strcmp(last->text, name) == 0) {
                return last->text;
            }
        }
        last = last->next;
    }
    
    return NULL;
}

/*
struct container *remove_container(struct container *first, void *entry) {
    if (first == NULL || entry == NULL) {
        return first;
    }

    struct container *early = NULL;
    struct container *temp = first;

    while (temp != NULL) {
        if (temp->type == ROOM) {
            if (temp->room == entry) {
                if (early != NULL) {
                    early->next = temp->next;
                } else {
                    first = temp->next;
                }
                free(temp);
                return first;
            }
        } else if (temp->type == ITEM) {
            if (temp->item == entry) {
                if (early != NULL) {
                    early->next = temp->next;
                } else {
                    first = temp->next;
                }
                free(temp);
                return first;
            }
        } else if (temp->type == COMMAND) {
            if (temp->command == entry) {
                if (early != NULL) {
                    early->next = temp->next;
                } else {
                    first = temp->next;
                }
                free(temp);
                return first;
            }
        } else if (temp->type == TEXT) {
            if (strcmp(temp->text, (char *)entry) == 0) {
                if (early != NULL) {
                    early->next = temp->next;
                } else {
                    first = temp->next;
                }
                free(temp->text);
                free(temp);
                return first;
            }
        }

        early = temp;
        temp = temp->next;
    }

    return first;
}
*/
struct container *remove_container(struct container *first, void *entry) {
    if (first == NULL || entry == NULL) {
        return first;
    }
    struct container *early = NULL;
    struct container *temp = first;
    while (temp != NULL) {
        if (temp->type == ROOM || temp->type == ITEM || temp->type == COMMAND) {
            void *temp_entry = NULL;
            if (temp->type == ROOM) {
                temp_entry = temp->room;
            } else if (temp->type == ITEM) {
                temp_entry = temp->item;
            } else if (temp->type == COMMAND) {
                temp_entry = temp->command;
            }
            if (temp_entry == entry) {
                if (early != NULL) {
                    early->next = temp->next;
                } else {
                    first = temp->next;
                }
                free(temp);
                return first;
            }
        } else if (temp->type == TEXT) {
            if (strcmp(temp->text, (char *)entry) == 0) {
                if (early != NULL) {
                    early->next = temp->next;
                } else {
                    first = temp->next;
                }
                free(temp->text);
                free(temp);
                return first;
            }
        }
        early = temp;
        temp = temp->next;
    }
    return first;
}

