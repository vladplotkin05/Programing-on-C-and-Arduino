#include "world.h"
#include <stdio.h>
#include <stdlib.h>

struct container* create_world(){    
    struct room* room1 = create_room("Room 1", "Description");
    struct room* room2 = create_room("Room 2", "Description");
    struct room* room3 = create_room("Room 3", "Description");
    
    struct container* container1 = create_container(NULL, ROOM, room1);
    create_container(container1, ROOM, room2);
    create_container(container1, ROOM, room3);
    
    set_exits_from_room(room1, NULL, room2, NULL, room3);
    set_exits_from_room(room2, room1, NULL, room3, NULL);
    set_exits_from_room(room3, room2, room1, room1, NULL);
    
    return container1;
}

struct container* add_room_to_world(struct container* world, struct room* room);
struct container* destroy_world(struct container* world) {
    if (world != NULL) {
        destroy_containers(world);
    }
    return NULL;
}
struct room* get_room(struct container* world, char* name);
