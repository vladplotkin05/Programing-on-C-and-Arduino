#include <stdbool.h>
#include "backpack.h"
#include <stdio.h>
#include <stdlib.h>

struct backpack* create_backpack(const int capacity);struct backpack* create_backpack(const int capacity) {
    struct backpack* new_backpack = (struct backpack*)malloc(sizeof(struct backpack));
    if (new_backpack == NULL) {
        return NULL;
    }
    
    new_backpack->capacity = capacity;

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


bool add_item_to_backpack(struct backpack* backpack, struct item* item);


void delete_item_from_backpack(struct backpack* backpack, struct item* item);

struct item* get_item_from_backpack(const struct backpack* backpack, char* name);
