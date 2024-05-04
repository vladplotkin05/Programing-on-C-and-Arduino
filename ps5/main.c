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

    struct item *item = create_item("PLOTKIN", " VLAD", 3);
    struct backpack *backpack = create_backpack(3);
    destroy_backpack(backpack);
    add_item_to_backpack(backpack, key);
    delete_item_from_backpack(backpack, key);  
    get_item_from_backpack(backpack, "zlaty klucik");
    destroy_item(item);

    struct command* help = create_command("POMOC", "Zobrazi zoznam vsetkych prikazov", "(POMOC)", 1);
    help = destroy_command(help);
    
    struct game *game = create_game();
    execute_command(game, help);
    game = destroy_game(game);

    struct parser* parser = create_parser();
    parse_input(parser, "     VERZIA   ");
    parser = destroy_parser(parser);

    struct room* home = create_room("start", "Nachadzas sa v chyzi svarneho suhaja. Na vychode sa nachadzaju dvere veduce z chyze von.");
    struct room* garden = create_room("garden", "Stojis pred chyzou a rozoznavas zahradku, ktora je znacne neudrziavana. este ze husty lesik na severe v porovnani so zahradkou nicim nevynika.");

    set_exits_from_room(home, NULL, NULL, garden, NULL);
    set_exits_from_room(garden, NULL, NULL, NULL, home);
    get_item_from_room(home, "zlaty KLUC");
    add_item_to_room(home, key);
    delete_item_from_room(home, key);
    show_room(home);
    home = destroy_room(home);
    garden = destroy_room(garden);

    struct container *world = create_world();
    get_room(world, "start");
    add_room_to_world(world, home);
    world = destroy_world(world);

    struct room* example_room = create_room("Example Room", "This is an example room.");
    struct container *container = create_container(NULL, ROOM, example_room);
    remove_container(container, example_room);
    container = destroy_containers(container);
    return 0;
}