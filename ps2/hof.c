#include<stdbool.h>
#include<string.h>
#include<stdlib.h>
#include <stdio.h>
#include"hof.h"

void sort(struct player list[], int size ){
        for(int i = 0; i < size - 1; i++){
            for(int j = i + 1; j < size; j++){
                if(list[i].score < list[j].score){
                    struct player temp = list[i];
                    list[i] = list[j];
                    list[j] = temp;
                    i = -1;
                    break;
                }
            }
        }
        for(int i = 0; i < size - 1; i++){
            if(list[i].score == list[i + 1].score){
                struct player temp = list[i + 1];
                list[i + 1] = list[i];
                list[i] = temp;
                break;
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
    if( (*size) == 0){
        list[0] = player;
        (*size)++;
        return 1;
    }
    if((*size) < 10){
        list[(*size)] = player;
        (*size)++;
        sort(list, *size);
    return 1;
    }
    else{
        if(list[(*size) - 1].score > player.score){
            return 0;
        }
        list[*size - 1] = player;
        sort(list, *size);
    return 1;
    }
    return 1;
}
// int main(){

//     struct player rrr = {.name="Bill", .score=1435};
// int size=10;
// struct player list[10] = {
//     {.score= 1814, .name="Manager"},
//     {.score= 1732, .name="Jack"},
//     {.score= 1704, .name="Manager"},
//     {.score= 1571, .name="Jack"},
//     {.score= 1571, .name="Manager"},
//     {.score= 1471, .name="Manager"},
//     {.score= 1103, .name="Samuel"},
//     {.score=  793, .name="Manager"},
//     {.score=  731, .name="John"},
//     {.score=  365, .name="Sue"}
// };
//     add_player(list, &size, rrr);
//     save(list, size);
// }

