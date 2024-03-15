#include<stdbool.h>
#include"hof.h"
#include<string.h>
#include<stdlib.h>
#include <stdio.h>

void sort(struct player list[], int size ){
        for(int i = 0; i < size; i++){
        for(int j = 0; j < size - i - 1; j++){
            if(list[j].score <= list[j+1].score){
                struct player temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}
void sort1(struct player list[], int* size, struct player player){
        sort(list, (*size));
        for(int j = 0; j < (*size); j++){
            if( j != 0){
                if(strcmp(player.name, list[j].name)){
                    if(list[j-1].score == player.score){
                        list[j-1] = list[j];
                        list[j] = player;
                    }
                }
            }
        }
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
    struct player *memory = (struct player*) calloc(size + 1, sizeof list[0]);  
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
    if( (*size) == 0){
        list[0] = player;
        (*size)++;
        return 1;
    }
    if((*size) < 10){
        list[(*size)] = player;
        (*size)++;
        sort1(list, size, player);
    return 1;
    }
    else{
        if(list[(*size) - 1].score > player.score){
            return 0;
        }
        int i ;
        for( i = (*size) -1; i >=0; i--){
            if(list[i].score > player.score){
                list[9] = list[i+1];
                list[i+1] = player;
            }

        }
        if(i == 0){
            list[(*size) - 1] = list[0];
            list[0] = player;
        }
        sort1(list, size, player);
    return 1;
    }
    return 1;
}
// int main(){
//     struct player list[10];
//     int size = load();
//     struct player rrr = {.score = 1024, .name = "VLADOS"};
//     add_player(list, &size, rrr);
//     save(list, size);
// }
