#include <stdlib.h>
#include<math.h>
#include<stdbool.h>

#include "k.h"

#define SIZE 4

void add_random_tile(struct game *game){
    int row, col;
    // find random, but empty tile
    do{
        row = rand() % SIZE;
        col = rand() % SIZE;
    }while(game->board[row][col] != ' ');

    // place to the random position 'A' or 'B' tile
    if(rand() % 2 == 0){
        game->board[row][col] = 'A';
    }else{
        game->board[row][col] = 'B';
    }
}    
bool update(struct game *game, int dy, int dx){
    if(dy == 0 && dx == 0){
        return 0;
    }
    if(dy != 0 && dx != 0){
        return 0;
    }
    //right walk
    for(int i = 0; i < SIZE; i++){
        for(int j = SIZE - 2 ; j >= 0; j--){
            if(game->board[i][j] != ' '){
                if(game->board[i][j] == game->board[i][j+1] || game->board[i][j] == game->board[i][j-1] || game->board[i][j] == game->board[i][j+2]){
                    game->board[i][j+2] ='B';
                return false;
                }
            }
            
        }
    }
    //left walk
    for(int i = 0; i < SIZE; i++){
        for(int j = SIZE -2; j >= 0; j--){
            if(game->board[i][j] != ' '){
                if(game->board[i][j] == game->board[i][j+1] || game->board[i][j] == game->board[i][j-1] || game->board[i][j] == game->board[i][j+2]){
                    game->board[i][j-1] ='B';
                return false;
                }

            }
       }

    }
    //up walk
    for(int i = 0; i < SIZE; i++){
        for(int j = SIZE -2; j >= 0; j--){
            if(game->board[i][j] != ' '){
                if(game->board[i][j] == game->board[i+1][j] || game->board[i][j] == game->board[i+2][j] || game->board[i][j] == game->board[i+3][j]){
                    game->board[i][j] ='B';
                return false;
                }

            }
       }

    }
    //down
    for(int i = 0; i < SIZE; i++){
        for(int j = SIZE -2; j >= 0; j--){
            if(game->board[i][j] != ' '){
                if(game->board[i][j] == game->board[i+1][j] || game->board[i][j] == game->board[i+2][j] || game->board[i][j] == game->board[i+3][j]){
                    game->board[i][j+3] ='B';
                return false;
                }

            }
       }

    }
    return true;
}
bool is_move_possible(const struct game game){
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            if(game.board[i][j] == ' '){
                return true;
            }
        }
    }
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE - 1;j++){
            if(game.board[i][j] == game.board[i][j+1]){
                return true;
            }
        }
    }
    for(int i = 0; i < SIZE-1; i++){
        for(int j = 0; j < SIZE ;j++){
            if(game.board[i][j] == game.board[i+1][j]){
                return true;
            }
        }
    }
  
    return false;
}

bool is_game_won(const struct game game){
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            if(game.board[i][j]==75){
                return true;
            }
        }
    }
    return false;
}
// int main(){
//     struct game game = {
//     .board = {
//         {'A', ' ', ' ', ' '},
//         {'B', ' ', ' ', 'B'},
//         {'C', 'C', 'C', ' '},
//         {'D', 'D', 'D', 'D'}
//     },
//     // .score = 0
//     };
//     bool result = update(&game, 0, 1);

//     return 0;
// }


