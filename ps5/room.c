<<<<<<< HEAD
#include "room.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct room* create_room(char *name, char *description) {
    if (name == NULL || description == NULL || strlen(name) < 1 || strlen(description) < 1) {
        return NULL;
    }
    
    struct room* memory = (struct room*)malloc(sizeof(struct room));
    if (memory == NULL) {
        return NULL;
    }
    
    memory->name = (char*)malloc(strlen(name) + 1);
    if (memory->name == NULL) {
        free(memory);
        return NULL;
    }
    strcpy(memory->name, name);
    
    memory->description = (char*)malloc(strlen(description) + 1);
    if (memory->description == NULL) {
        free(memory->name);
        free(memory);
        return NULL;
    }
    strcpy(memory->description, description);
    
    memory->north = NULL;
    memory->south = NULL;
    memory->east = NULL;
    memory->west = NULL;
    memory->items = NULL;
    
    return memory;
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
void set_exits_from_room(struct room *room, struct room *north, struct room *south, struct room *east, struct room *west){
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
void delete_item_from_room(struct room* room, struct item* item);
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
struct item* get_item_from_room(const struct room* room, const char* name);
=======
#include "room.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct room* create_room(char *name, char *description) {
    if (name == NULL || description == NULL || strlen(name) < 1 || strlen(description) < 1) {
        return NULL;
    }
    
    struct room* memory = (struct room*)malloc(sizeof(struct room));
    if (memory == NULL) {
        return NULL;
    }
    
    memory->name = (char*)malloc(strlen(name) + 1);
    if (memory->name == NULL) {
        free(memory);
        return NULL;
    }
    strcpy(memory->name, name);
    
    memory->description = (char*)malloc(strlen(description) + 1);
    if (memory->description == NULL) {
        free(memory->name);
        free(memory);
        return NULL;
    }
    strcpy(memory->description, description);
    
    memory->north = NULL;
    memory->south = NULL;
    memory->east = NULL;
    memory->west = NULL;
    memory->items = NULL;
    
    return memory;
}
struct room* destroy_room(struct room* room) {
    if (room == NULL) {
        return NULL;
    }
    if (room->north != NULL) {
        destroy_room(room->north);
    }
    if (room->south != NULL) {
        destroy_room(room->south);
    }
    if (room->east != NULL) {
        destroy_room(room->east);
    }
    if (room->west != NULL) {
        destroy_room(room->west);
    }
    if (room->items != NULL) {
        destroy_containers(room->items);
    }    
    free (room);

    return NULL;
}
void set_exits_from_room(struct room *room, struct room *north, struct room *south, struct room *east, struct room *west){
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
void delete_item_from_room(struct room* room, struct item* item);
void add_item_to_room(struct room* room, struct item* item);
// void add_item_to_room(struct room* room, struct item* item) {
//     if (room == NULL || item == NULL) {
//         printf("Error: Invalid room or item.\n");
//         return;
//     }

//     if (room->num_items >= 99) {
//         printf("Error: Room is full.\n");
//         return;
//     }
//     room->items[room->num_items++] = item;
// }
struct item* get_item_from_room(const struct room* room, const char* name);
>>>>>>> 1a4cdbe155972b25d1f72fc895034cecadcba4b5
