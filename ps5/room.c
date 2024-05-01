#include "room.h"
#include <stdio.h>
#include <stdlib.h>
struct room* create_room(char *name, char *description);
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
void set_exits_from_room(struct room *room, struct room *north, struct room *south, struct room *east, struct room *west);
void show_room(const struct room* room);
void delete_item_from_room(struct room* room, struct item* item);
void add_item_to_room(struct room* room, struct item* item);
struct item* get_item_from_room(const struct room* room, const char* name);
