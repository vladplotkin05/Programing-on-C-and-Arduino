#include <stdlib.h>
#include<math.h>
#include<stdbool.h>
#include<stdio.h>
#include <string.h>
#include"k.h"
#define SIZE 4

void add_random_tile(struct game *game){
    int row, col;
    do{
        row = rand() % SIZE;
        col = rand() % SIZE;
    }while(game->board[row][col] != ' ');

    if(rand() % 2 == 0){
        game->board[row][col] = 'A';
    }else{
        game->board[row][col] = 'B';
    }
}

int krat(int n) {
    int result = 1;
    for (int i = 0; i < n; i++) {
        result *= 2;
    }
    return result;
}

bool update(struct game *game, int dy, int dx) {
    if (dy == 0 && dx == 0)
    {
        return false;
    }
    if(dy != 0 && dx != 0)
    {
        return 0;
    }
    bool is_update = false;
   int  temp = 0;
    
    // right
    if (dx == 1) {
  int max = 3;
//    int  temp = 0;
        for (int i = 0; i < SIZE; ++i) {
      max = 3;
            for (int j = SIZE - 2; j >= 0; --j) {
                if (game->board[i][j] != ' ') {
                    temp = j;
                    // if(game->board[i][temp+1] == NULL ){
                    //     game->board[i][temp+1] = ' ';
                    // }

                    while (game->board[i][temp + 1] == ' ' && temp + 1 < SIZE) {
                        game->board[i][temp + 1] = game->board[i][temp];
                        game->board[i][temp] = ' ';
                        temp++;
                        is_update = true;
                    }
                    if (temp + 1 < SIZE && game->board[i][temp + 1] == game->board[i][temp] && temp < max) {
                        game->board[i][temp + 1]++;
                        game->score += krat(game->board[i][temp + 1] - 64);
                        game->board[i][temp] = ' ';
      max--;
                        is_update = true;
                    }
                }
            }
        }
    }

    // left
    if (dx == -1) {
  int max = 0;
//   int  temp = 0;
        for (int i = 0; i < SIZE; ++i) {
      max = 0;
            for (int j = 1; j < SIZE; ++j) {
                if (game->board[i][j] != ' ') {
                    temp = j;
                    // if(game->board[i][temp-1] == NULL ){
                    //     game->board[i][temp-1] = ' ';
                    // }
                    while (game->board[i][temp - 1] == ' ' && temp - 1 >= 0) {
                        game->board[i][temp - 1] = game->board[i][temp];
                        game->board[i][temp] = ' ';
                        temp--;
                        is_update = true;
                    }
                    if (temp - 1 >= 0 && game->board[i][temp - 1] == game->board[i][temp] && temp > max) {
                        game->board[i][temp - 1]++;
                        game->score += krat(game->board[i][temp - 1] - 64);
                        game->board[i][temp] = ' ';
      max++;
                        is_update = true;
                        //break
                    }
                }
            }
        }
    }

    // up
    if (dy == -1) {
  int max = 0;
//    int  temp = 0;
        for (int j = 0; j < SIZE; ++j) {
      max = 0;
            for (int i = 1; i < SIZE; ++i) {
                if (game->board[i][j] != ' ') {
                     temp = i;
                    // if(game->board[temp-1][j] == NULL ){
                    //     game->board[temp-1][j] = ' ';
                    // }
                    while (game->board[temp - 1][j] == ' ' && temp - 1 >= 0) {
                        game->board[temp - 1][j] = game->board[temp][j];
                        game->board[temp][j] = ' ';
                        temp--;
                        is_update = true;
                    }
                    if (temp - 1 >= 0 && game->board[temp - 1][j] == game->board[temp][j] && temp > max) {
                        game->board[temp - 1][j]++;
                        game->score += krat(game->board[temp - 1][j] - 64);
                        game->board[temp][j] = ' ';
                        is_update = true;
      max++;
        //break
                    }
                }
            }
        }
    }

    // down
    if (dy == 1) {
  int max = 3;
//    int  temp = 0;
        for (int j = 0; j < SIZE; ++j) {
      max = 3;
            for (int i = SIZE - 2; i >= 0; --i) {
                if (game->board[i][j] != ' ') {
                    temp = i;
                    // if(game->board[temp+1][j] == NULL ){
                    //     game->board[temp+1][j] = ' ';
                    // }
                    while (game->board[temp + 1][j] == ' ' && temp + 1 < SIZE) {
                        game->board[temp + 1][j] = game->board[temp][j];
                        game->board[temp][j] = ' ';
                        temp++;
                        is_update = true;
                    }
                    if (temp + 1 < SIZE && game->board[temp + 1][j] == game->board[temp][j] && max > temp) {
                        game->board[temp + 1][j]++;
                        game->score += krat(game->board[temp + 1][j] - 64);
                        game->board[temp][j] = ' ';
      max--;
                        is_update = true;
                        //break
                    }
                }
            }
        }
    }

    return is_update;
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
// //     initscr();
// // //     struct game game = {
// // // .score=2522,
// // // .board={
// // // 	{'A', 'A', 'J', ' '},
// // // 	{'I', ' ', 'E', 'B'},
// // // 	{'J', 'I', 'E', ' '},
// // // 	{' ', 'I', 'F', 'A'}
// // // }};
// // // update(&game, -1, 0);
// // // 
// struct game game = {
// .score=5079,
// .board={
// 	{'C', ' ', 'C', 'F'},
// 	{' ', ' ', 'C', 'J'},
// 	{' ', ' ', 'G', 'G'},
// 	{'G', 'J', 'G', 'H'}
// }};
// update(&game, 1, 0);
// //     render(game);
// //     getch();
// //     endwin();
//     return 0;
// }
