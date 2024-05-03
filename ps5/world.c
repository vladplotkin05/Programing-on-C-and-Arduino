#include "world.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


struct container* create_world(){
    struct room* room1 = create_room("Room 1", "Description 1");
    struct room* room2 = create_room("Room 2", "Description 2");
    struct room* room3 = create_room("Room 3", "Description 3");
    struct room* room4 = create_room("Room 4", "Description 4");
    struct room* room5 = create_room("Room 5", "Description 5");
    struct room* room6 = create_room("Room 6", "Description 6");
    struct room* room7 = create_room("Room 7", "Description 7");
    struct room* room8 = create_room("Room 8", "Description 8");
    struct room* room9 = create_room("Room 9", "Description 9");
    struct room* room10 = create_room("Room 10", "Description 10");
    struct room* room11 = create_room("Room 11", "Description 11");
    struct room* room12 = create_room("Room 12", "Description 12");
    struct room* room13 = create_room("Room 13", "Description 13");
    struct room* room14 = create_room("Room 14", "Description 14");
    struct room* room15 = create_room("Room 15", "Description 15");
    
    struct container* container1 = create_container(NULL, ROOM, room1);
    create_container(container1, ROOM, room2);
    create_container(container1, ROOM, room3);
    create_container(container1, ROOM, room4);
    create_container(container1, ROOM, room5);
    create_container(container1, ROOM, room6);
    create_container(container1, ROOM, room7);
    create_container(container1, ROOM, room8);
    create_container(container1, ROOM, room9);  
    create_container(container1, ROOM, room10);
    create_container(container1, ROOM, room11);
    create_container(container1, ROOM, room12);   
    create_container(container1, ROOM, room13);
    create_container(container1, ROOM, room14);
    create_container(container1, ROOM, room15);
    

    set_exits_from_room(room1, NULL, room2, NULL, room3);
    set_exits_from_room(room2, room1, NULL, room3, NULL);
    set_exits_from_room(room3, room2, room1, room1, NULL);
    
    set_exits_from_room(room4, NULL, room5, NULL, room6);
    set_exits_from_room(room5, room4, NULL, room6, NULL);
    set_exits_from_room(room6, room5, room4, NULL, NULL);
    
    set_exits_from_room(room7, NULL, room8, NULL, room9);
    set_exits_from_room(room8, room7, NULL, room9, NULL);
    set_exits_from_room(room9, room8, room7, NULL, NULL);
    
    set_exits_from_room(room10, NULL, room11, NULL, room12);
    set_exits_from_room(room11, room10, NULL, room12, NULL);
    set_exits_from_room(room12, room11, room10, NULL, NULL);
    
    set_exits_from_room(room13, NULL, room14, NULL, room15);
    set_exits_from_room(room14, room13, NULL, room15, NULL);
    set_exits_from_room(room15, room14, room13, NULL, NULL);
    
    struct item* item1 = create_item("VLAD", "PLOTKIN", NONE);
    struct item* item2 = create_item("DANYA", "DAZAY", OPENABLE);    
    struct item* item3 = create_item("VLAD", "DANILE", EXAMINABLE);    
    struct item* item4 = create_item("MICHYL", "CHYCHYL", USABLE);    
    struct item* item5 = create_item("YARIK", "SACA", MOVABLE);    

    add_item_to_room(room2, item1);
    add_item_to_room(room1, item3);
    add_item_to_room(room5, item2);
    add_item_to_room(room15, item4);
    add_item_to_room(room3, item5);



    return container1;
}


struct container* add_room_to_world(struct container* world, struct room* room) {
    if (room == NULL) {
        return NULL;
    }
    
    if (world == NULL) {
        struct container* new_container = calloc(1, sizeof(struct container));
        if (new_container == NULL) {
            return NULL; 
        }
        new_container->room = room;
        new_container->next = NULL;
        return new_container;
    }
    
    if (get_from_container_by_name(world, room->name) != NULL) {
        return NULL;
    }
    
    struct container* last = world;
    while (last->next != NULL) {
        last = last->next;
    }
    
    struct container* con = calloc(1, sizeof(struct container));
    if (con == NULL) {
        return NULL;
    }
    con->room = room;
    con->next = NULL;
    
    last->next = con;

    return world;
}


struct container* destroy_world(struct container* world) {
    if (world != NULL) {
        destroy_containers(world);
    }
    return NULL;
}
struct room* get_room(struct container* world, char* name) {
    if (world == NULL || name == NULL) {
        return NULL;
    }
    return get_from_container_by_name(world, name);
}
