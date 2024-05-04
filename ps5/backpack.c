#include <stdbool.h>
#include "backpack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct backpack* create_backpack(const int capacity) {
    struct backpack* new_backpack = calloc(1, sizeof(struct backpack));
    if (new_backpack == NULL) {
        return NULL;
    }
    
    new_backpack->capacity = capacity;
    new_backpack->size = 0;

    return new_backpack;
}

struct backpack* destroy_backpack(struct backpack* backpack) {
    if (backpack == NULL) {
        return NULL;
    }

    if (backpack->items != NULL) {
        destroy_containers(backpack->items);
    }
    
    free(backpack);

    return NULL;
}

bool add_item_to_backpack(struct backpack* backpack, struct item* item) {
    if (backpack == NULL || item == NULL || backpack->size >= backpack->capacity) {
        return false;
    }
    
    if ((item->properties & MOVABLE)) {
        return true;
    }

    struct container* con = create_container(backpack->items, ITEM, item);
    if (con == NULL) {
        return false;
    }

    backpack->items = con;
    backpack->size++;

    return true;
}



void delete_item_from_backpack(struct backpack* backpack, struct item* item){
    if (backpack == NULL || item == NULL) {
        return;
    }

    if (get_from_container_by_name(backpack->items, item->name) != NULL){
        backpack->size--;
        backpack->items = remove_container(backpack->items, item);
    }
    
}

struct item* get_item_from_backpack(const struct backpack* backpack, char* name) {
    if (backpack == NULL || name == NULL) {
        return NULL;
    }
    return get_from_container_by_name(backpack->items, name);
}
