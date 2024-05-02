<<<<<<< HEAD
#include <stdio.h>
#include <stdlib.h>
#include "game.h"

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
    memory->world = NULL;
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
void execute_command(struct game* game, struct command* command);

=======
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

>>>>>>> 3b2e975236b2147420712466b27e42bf64e7bc14
