#include<stdio.h>
#include <stdlib.h>
#include<math.h>
#include<stdbool.h>
#include "k.h"
int main(){
    struct game game = {
    .board = {
        {'A', 'B', 'C', 'D'},
        {'A', 'B', 'C', 'D'},
        {'A', 'B', 'C', 'D'},
        {'A', 'B', 'C', 'D'}
    },
    .score = 1234
    };
    add_random_tile( *game);
    is_move_possible(game);
    is_game_won(game);
    update(&game, 0, -1);
    render(game);
    return 0;
}