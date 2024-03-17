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
bool update(struct game *game, int dy, int dx){
    if(dy == 0 && dx == 0)
    {
        return 0;
    }
    if(dy != 0 && dx != 0)
    {
        return 0;
    }
    bool is_update = false;
//right walk
if (dx == 1) 
{
    for (int i = 0; i < SIZE; ++i) 
    {
        for (int j = SIZE - 2; j >= 0; --j) 
        {
        if (game->board[i][j] != *" ") 
        {
            int temp = j;
            while (game->board[i][temp + 1] == *" " &&  SIZE > temp + 1) 
            {
                game->board[i][temp + 1] = game->board[i][temp];
                game->board[i][temp] = *" ";
                temp++;
            is_update = true;
            }
            if (game->board[i][temp + 1] == game->board[i][temp] && SIZE > temp + 1) 
            {
                ++game->board[i][temp + 1];
                game->score = game->score + krat(game->board[i][temp + 1] - 64);
                game->board[i][temp] = *" ";
            is_update = true;
            }
        }
        }
    }   
}

//left walk
if (dx == -1) 
{
    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 1; j < SIZE; ++j) 
        {
        if (game->board[i][j] != *" ") 
        {
            int temp = j;
            while ( game->board[i][temp - 1] == *" " && temp - 1 >= 0) 
            {
                game->board[i][temp - 1] = game->board[i][temp];
                game->board[i][temp] = *" ";
                --temp;
                is_update = true;
            }
            
            if (temp - 1 >= 0 && game->board[i][temp - 1] == game->board[i][temp]) 
            {
                game->board[i][temp - 1]++;
                game->score = game->score + krat(game->board[i][temp + 1] - 64);
                game->board[i][temp] = *" ";
                is_update = true;
            }
        }         
        }
    }
}
//up walk 
if (dy == -1) 
{
    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 1; j < SIZE; ++j) 
        {
        if (game->board[j][i] != *" ") 
        {
            int temp = j;
            while ( game->board[temp - 1][i] == *" " && temp - 1 >= 0) 
            {
                game->board[temp - 1][i] = game->board[temp][i];
                game->board[temp][i] = *" ";
                --temp;
                is_update = true;
            }
            
            if (temp - 1 >= 0 && game->board[temp - 1][i] == game->board[temp][i]) 
            {
                game->board[temp - 1][i]++;
                game->score = game->score + krat(game->board[i][temp + 1] - 64);
                game->board[temp][i] = *" ";
                is_update = true;
            }
          
        }
        }
    }   
}
//down
if (dy == 1) 
{
    for (int i = 0; i < SIZE; ++i) 
    {
        for (int j = SIZE - 2; j >= 0; --j) 
        {
        if (game->board[j][i] != *" ") 
        {
            int temp = j;
            while (game->board[temp + 1][i] == *" " &&  SIZE > temp + 1) 
            {
                game->board[temp + 1][i] = game->board[temp][i];
                game->board[temp][i] = *" ";
                temp++;
            is_update = true;
            }
            if (game->board[i][temp + 1] == game->board[temp][i] && SIZE > temp + 1) 
            {
                ++game->board[temp + 1][i];
                game->score = game->score + krat(game->board[i][temp + 1] - 64);
                game->board[temp][i] = *" ";
            is_update = true;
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
//     initscr();
// //     struct game game = {
// // .score=2522,
// // .board={
// // 	{'A', 'A', 'J', ' '},
// // 	{'I', ' ', 'E', 'B'},
// // 	{'J', 'I', 'E', ' '},
// // 	{' ', 'I', 'F', 'A'}
// // }};
// // update(&game, -1, 0);
// struct game game = {
// .score=6414,
// .board={
// 	{' ', ' ', 'A', ' '},
// 	{'B', 'J', 'I', ' '},
// 	{'D', ' ', 'J', ' '},
// 	{' ', 'J', 'J', 'D'}
// }};
// update(&game, 0, -1);
// endwin();
//     render(game);
//     getch();
//     endwin();
 
    
//     return 0;
// }
