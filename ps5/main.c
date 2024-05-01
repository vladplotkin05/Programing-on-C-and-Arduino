#include <stdio.h>
#include <stdlib.h>
#include "item.h"
#include "command.h"
#include "container.h"
#include "backpack.h"
#include "parser.h"
#include "game.h"
#include "room.h"
#include "world.h"

int main () {
struct item* key = create_item("ZLATY KLUC",
    "Zlaty kluc pravdepodobne od zlatej zamky. Su na nom viditelne vyryte pismena AB",
    MOVABLE | USABLE );
    key = destroy_item(key);

    struct item *new_item=create_item("PLOTKIN", " VLAD", 5);
    struct backpack *new_backpack=create_backpack(3);
    destroy_backpack(new_backpack);
    destroy_item(new_item);

    struct command* help = create_command("POMOC", "Zobrazi zoznam vsetkych prikazov", "(POMOC)", 1);
    help = destroy_command(help);
    
    struct game *new_game = create_game();
    new_game = destroy_game(new_game);

    struct parser* new_parser = create_parser();
    new_parser = destroy_parser(new_parser);

    struct room* home = create_room("start", "Nachadzas sa v chyzi svarneho suhaja. Na vychode sa nachadzaju dvere veduce z chyze von.");
    struct room* garden = create_room("garden", "Stojis pred chyzou a rozoznavas zahradku, ktora je znacne neudrziavana. este ze husty lesik na severe v porovnani so zahradkou nicim nevynika.");

    set_exits_from_room(home, NULL, NULL, garden, NULL);
    set_exits_from_room(garden, NULL, NULL, NULL, home);

    show_room(home);
    home = destroy_room(home);
    garden = destroy_room(garden);

    struct container *world = create_world();
    world = destroy_world(world);

    struct container *new_container = (struct container*)malloc(sizeof(struct container));
    new_container = destroy_containers(new_container);
    return 0;
}