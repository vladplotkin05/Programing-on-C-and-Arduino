#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include "k.h"
#include "hof.h"
#include "ui.h"

int main() {
    struct game game = {
    .board = {
        {'A', 'B', 'C', 'D'},
        {'A', 'B', 'C', 'D'},
        {'A', 'B', 'C', 'D'},
        {'A', 'B', 'C', 'D'}
    },
    .score = 1234
    };
    add_random_tile(*game);
    is_move_possible(game);
    is_game_won(game);
    update(&game, dy, dx);
    render(game);
    struct player list[10];
    int size = load(list);
    struct player rrr = {.score = 1024, .name = "VLADOS"};
    add_player(list, &size, rrr);
    save(list, &size);
    return 0;
}