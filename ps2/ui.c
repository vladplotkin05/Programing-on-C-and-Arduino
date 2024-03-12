#include <stdio.h>
#include <ncurses.h>
#include <string.h>
#define  BACK_COLOR 103
#include "k.h"


void render(const struct game game){
    start_color();
 init_pair(13, 226, 2);
   wbkgd(stdscr, COLOR_PAIR(13));
        init_pair(0, 226, BACK_COLOR);
        init_pair(1, COLOR_RED, BACK_COLOR);
        init_pair(2, COLOR_GREEN, BACK_COLOR);
        init_pair(3, COLOR_YELLOW, BACK_COLOR);
        init_pair(4, COLOR_BLUE, BACK_COLOR);
        init_pair(5, COLOR_CYAN, BACK_COLOR);
    
    clear();
    char text[20];
    sprintf(text, "Score: %d", game.score);
    attrset(COLOR_PAIR(0));
    // mwprintw(1, (COLS - (int)strlen(text)) / 2, text);
    printw("%s", text);
    int x_start = (COLS - 25) / 2;
    int y_start = 3;
    attrset(COLOR_PAIR(6));

    for (int y = y_start; y < y_start + 17; y++){
        for (int x = x_start; x < x_start + 25; x++){
            mvprintw(y, x, " ");
        }
    }

    for (int y = 0; y < SIZE; y++){
        for (int x = 0; x < SIZE; x++) {
            if (game.board[y][x] == ' ')
                attrset(COLOR_PAIR(0));
            else if (game.board[y][x] < 'C')
                attrset(COLOR_PAIR(1));
            else if (game.board[y][x] < 'E')
                attrset(COLOR_PAIR(2));
            else if (game.board[y][x] < 'G')
                attrset(COLOR_PAIR(3));
            else if (game.board[y][x] < 'J')
                attrset(COLOR_PAIR(4));
            else
                attrset(COLOR_PAIR(5));

            mvprintw(y_start + (y * SIZE) + 1, x_start + (x * 6) + 1, "     ");
            mvprintw(y_start + (y * SIZE) + 2, x_start + (x * 6) + 1, "  %c  ", game.board[y][x]);
            mvprintw(y_start + (y * SIZE) + 3, x_start + (x * 6) + 1, "     ");
        }
    }

    refresh();
}
// int main(){
//     initscr();
//     // getch();
//     struct game game = {
//     .board = {
//         {'A', 'C', 'C', 'j'},
//         {'A', 'G', 'E', 'G'},
//         {'A', 'J', 'C', 'B'},
//         {'A', 'E', 'E', 'j'}
//     },
//     .score = 1234
//     };
//     render(game);
//     getch();
//     endwin();
//     return 0;
// }   

