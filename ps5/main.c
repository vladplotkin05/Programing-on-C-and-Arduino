#include <stdio.h>
#include <stdlib.h>
#include "item.h"


int main () {
struct item* key = create_item("ZLATY KLUC",
    "Zlaty kluc pravdepodobne od zlatej zamky. Su na nom viditelne vyryte pismena AB",
    MOVABLE | USABLE );
    key = destroy_item(key);

    struct item *new_item=create_item("PLOTKIN", " VLAD", 5);
    struct backpack *new_backpack=create_backpack(3);
    destroy_backpack(new_backpack);
    destroy_item(new_item);

    struct command *new_command=create_command("PLOTKIN", "VLAD", "VP", 69);
    destroy_command(new_command);

    struct game *new_game = create_game();
    destroy_game(new_game);

    struct parser* new_parser = create_parser();
    destroy_parser(new_parser);

    struct room *new_room= create_room(" ", " ");
    delete_item_from_room(new_room, new_item);
    destroy_room(new_room);

    struct container *new_con = create_world();
    destroy_world(new_con);

    struct container *new_container = (struct container)*malloc(sizeof(struct container));
    destroy_containers(new_container);
    return 0;
}