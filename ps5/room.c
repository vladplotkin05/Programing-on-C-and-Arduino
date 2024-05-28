#include "room.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct room* create_room(char *name, char *description) {
    if (name == NULL || description == NULL || strlen(name) < 1 || strlen(description) < 1) {
        return NULL;
    }
    
    struct room* memory1 = calloc(1, sizeof(struct room));
    if (memory1 == NULL) {
        return NULL;
    }
    
    memory1->name = calloc(1, strlen(name) + 1);
    if (memory1->name == NULL) {
        free(memory1);
        return NULL;
    }
    strcpy(memory1->name, name);
    
    memory1->description = calloc(1, strlen(description) + 1);
    if (memory1->description == NULL) {
        free(memory1->name);
        free(memory1);
        return NULL;
    }
    strcpy(memory1->description, description);
    
    memory1->north = NULL;
    memory1->south = NULL;
    memory1->east = NULL;
    memory1->west = NULL;
    memory1->items = NULL;
    
    return memory1;
}
struct room* destroy_room(struct room* room) {
    if (room == NULL) {
        return NULL;
    }
    free(room->name);
    free(room->description);
    if (room->items != NULL) {
        destroy_containers(room->items);
    }    
    free(room);
    return NULL;
}
void set_exits_from_room(struct room *room, struct room *north, struct room *south, struct room *east, struct room *west) {
    if (room != NULL) {
        room->north = north;
        room->south = south;
        room->east = east;
        room->west = west;
    }
}
void show_room(const struct room* room) {
    if (room != NULL) {
        printf("%s\n", room->description);
        printf("Possible exits:\n");
        if (room->north != NULL) {
            printf("North\n");
        }
        if (room->south != NULL) {
            printf("South\n");
        }
        if (room->east != NULL) {
            printf("East\n");
        }
        if (room->west != NULL) {
            printf("West\n");
        }
        printf("Items in the room:\n");
        struct container* current_item = room->items;
                while (current_item != NULL) {
            struct item* item = (struct item*)current_item->room;
            if (item != NULL) {
                printf("%s\n", item->name);
            }
            current_item = current_item->next;
        }
    }
}
void delete_item_from_room(struct room* room, struct item* item) {
    if (room == NULL || item == NULL) {
        return;
    }
    room->items = remove_container(room->items, item);
}
void add_item_to_room(struct room* room, struct item* item) {
    if (room == NULL || item == NULL) {
        printf("Error: Invalid room or item.\n");
        return;
    }

    struct container* new_item = create_container(room->items, ITEM, item);
    if (room->items == NULL) {
        room->items = new_item;
    }
}
struct item* get_item_from_room(const struct room* room, const char* name) {
    if (room == NULL || name == NULL || strlen(name) == 0) {
        return NULL;
    }  
    return get_from_container_by_name(room->items, name);
}
