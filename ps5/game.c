#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include <string.h>
#include "world.h"

void play_game(struct game* game);
struct game* create_game() {
    
    struct game* memory = (struct game*)malloc(sizeof(struct game));
    if (memory == NULL) {
        return NULL;
    }
    
    memory->parser = create_parser();
    if (memory->parser == NULL) {
        free(memory);
        return NULL;
    }
    
    memory->state = PLAYING;
    memory->world = create_world();
    memory->current_room = NULL;
    
    memory->backpack = create_backpack(10);
    if (memory->backpack == NULL) {
        destroy_parser(memory->parser);
        free(memory);
        return NULL;
    }
    
    return memory;
}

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
void execute_command(struct game* game, struct command* command) {
    if (game == NULL || command == NULL) {
        return;
    }
    if(strcmp(command->name, "KONIEC") == 0){
        game->state = GAMEOVER;
    }
    else if(strcmp(command->name, "RESTART") == 0){
        game->state = RESTART;
    }
    else if(strcmp(command->name, "ZAPAD") == 0){
        if (game->current_room->west != NULL) {
            game->current_room = game->current_room->west;
        }    
    }
    else if(strcmp(command->name, "JUH") == 0){
        if (game->current_room->south != NULL) {
            game->current_room = game->current_room->south;
        }    
    }
    else if(strcmp(command->name, "SEVER") == 0){
        if (game->current_room->north != NULL) {
            game->current_room = game->current_room->north;
        }    
    }
    else if(strcmp(command->name, "VYCHOD") == 0){
        if (game->current_room->east != NULL) {
            game->current_room = game->current_room->east;
        }    
    }
}