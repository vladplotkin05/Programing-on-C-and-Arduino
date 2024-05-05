#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include <string.h>
#include "world.h"

struct game* create_game() {

    struct game* memory1 = calloc(1, sizeof(struct game));
    if (memory1 == NULL) {
        return NULL;
    }
    
    memory1->parser = create_parser();
    if (memory1->parser == NULL) {
        free(memory1);
        return NULL;
    }
    
    memory1->state = PLAYING;
    struct room* example_room = create_room("Example Room", "This is an example room.");
    memory1->world = create_container(NULL, ROOM, example_room);
    if (memory1->world == NULL) {
        destroy_parser(memory1->parser);
        free(memory1);
        return NULL;
    }
    memory1->current_room = create_room("VLAD", "PLOTKIn");
    
    memory1->backpack = create_backpack(3);
    if (memory1->backpack == NULL) {
        destroy_parser(memory1->parser);
        destroy_containers(memory1->world);
        free(memory1);
        return NULL;
    }

    memory1->current_room = NULL;
    return memory1;
}

struct game* destroy_game(struct game* game) {
    if (game != NULL) {
        if (game->parser != NULL) {
            destroy_parser(game->parser);
            game->parser = NULL;
        }
        if (game->world != NULL) {
            destroy_world(game->world);
            game->world = NULL;
        }
        if (game->current_room != NULL) {
            destroy_room(game->current_room);
            game->current_room = NULL;
        }
        if (game->backpack != NULL) {
            destroy_backpack(game->backpack);
            game->backpack = NULL;
        } 
        free(game);
        game = NULL;
    }
    return NULL;
}

void execute_command(struct game* game, struct command* command) {
    if (game == NULL || command == NULL) {
        return;
    }
    if (command->name == NULL) {
        return;
    }
    if (strcmp(command->name, "KONIEC") == 0) {
        game->state = GAMEOVER;
    }
    else if (strcmp(command->name, "RESTART") == 0) {
        game->state = RESTART;
    }
    else if (strcmp(command->name, "ZAPAD") == 0) {
        if (game->current_room != NULL && game->current_room->west != NULL) {
            game->current_room = game->current_room->west;
        }    
    }
    else if (strcmp(command->name, "JUH") == 0) {
        if (game->current_room != NULL && game->current_room->south != NULL) {
            game->current_room = game->current_room->south;
        }    
    }
    else if (strcmp(command->name, "SEVER") == 0) {
        if (game->current_room != NULL && game->current_room->north != NULL) {
            game->current_room = game->current_room->north;
        }    
    }
    else if (strcmp(command->name, "VYCHOD") == 0) {
        if (game->current_room != NULL && game->current_room->east != NULL) {
            game->current_room = game->current_room->east;
        }    
    }
}
