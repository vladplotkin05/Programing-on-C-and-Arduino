#include<stdbool.h>
#include<string.h>
#include<stdlib.h>
#include <stdio.h>
#include"hof.h"

void sort(struct player list[], int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (list[j].score < list[j + 1].score) {
                struct player temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}
// void sort1(struct player list[], int* size, struct player player){
//         sort(list, (*size));
//         for(int j = 0; j < (*size); j++){
//             if( j != 0){
//                 if(0==strcmp(player.name, list[j].name) && player.score == list[j].score){
//                     if(list[j-1].score == list[j].score){
//                         list[j] = list[j-1];
//                         list[j-1] = player;
//                     }
//                     return;
//                 }
//             }
//         }
// }
void insort(struct player list[], int* size, struct player player) {
    int i = *size - 1;
    while (i >= 0 && list[i].score <= player.score) {
        list[i + 1] = list[i];
        i--;
    }
    list[i + 1] = player;
    (*size)++;
}             
int load(struct player list[]){
    FILE *pl = fopen(HOF_FILE, "r");
    if (pl == NULL) {
        return -1;
    }
    char line[30];
    int size;
    for(size = 0; fgets(line, 30, pl) != NULL && size < 10; ++size) {
    char *name = strtok(line, " ");
        if (name != NULL) {
            strncpy(list[size].name, name, sizeof(list[size].name) - 1);
            list[size].name[sizeof(list[size].name) - 1] = '\0';
            list[size].score = atoi(strtok(NULL, " "));
        }else{
            break;
        }
    }
    fclose(pl);
    sort(list,size);

    return size;
}

bool save(const struct player list[], const int size){
    FILE *pl = fopen(HOF_FILE, "w");
    if (pl == NULL || list == NULL || size == 0) {
        return -1;
    }
    struct player *memory = calloc((unsigned long) size, sizeof(list[0]));  
    if(memory == NULL){
        fclose(pl);
        return 0;
    }
    for(int i = 0; i < size; i++){
        memory[i] = list[i];
    }

    sort(memory,size);
    for(int i = 0; i < size ;i++){
        fprintf(pl, "%s %d\n", memory[i].name, memory[i].score);
    }
    free(memory); 
    fclose(pl);
    return 1;     
}
bool add_player(struct player list[], int* size, const struct player player){
    if ((*size) == 0) {
        list[0] = player;
        (*size)++;
        return 1;
    }
    if ((*size) < 10) {
        insort(list, size,player);
        return 1;
    }
    else {
        if (list[(*size) - 1].score > player.score) {
            return 0;
        }
        (*size)--;
        insort(list, size,player);
    return 1;
    }
}

