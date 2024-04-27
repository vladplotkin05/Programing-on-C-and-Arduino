#include <stdbool.h>
#include "backpack.h"

struct backpack* create_backpack(const int capacity);
struct backpack* destroy_backpack(struct backpack* backpack);


bool add_item_to_backpack(struct backpack* backpack, struct item* item);


void delete_item_from_backpack(struct backpack* backpack, struct item* item);

struct item* get_item_from_backpack(const struct backpack* backpack, char* name);
