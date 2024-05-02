#include <stdio.h>
#include <stdlib.h>
#include "game.h"

void play_game(struct game* game);
struct game* create_game();
struct game* destroy_game(struct game* game) {
    if (game != NULL) {
        if ( game->parser != NULL) {
            destroy_parser(game->parser);
        }
        destroy_parser(game->parser);
        if (game->world != NULL) {
            destroy_containers(game->world);
        }
        if(game->current_room != NULL) {
            destroy_room(game->current_room);
        }
        if(game->backpack != NULL) {
            destroy_backpack(game->backpack);
        } 
        free(game);
    }
    return NULL;

}
void execute_command(struct game* game, struct command* command);

