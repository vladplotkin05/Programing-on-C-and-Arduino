#include "world.h"
#include <stdio.h>
#include <stdlib.h>

struct container* create_world();
struct container* add_room_to_world(struct container* world, struct room* room);
struct container* destroy_world(struct container* world) {
    if (world != NULL) {
        destroy_containers(world);
    }
    return NULL;
}
struct room* get_room(struct container* world, char* name);
