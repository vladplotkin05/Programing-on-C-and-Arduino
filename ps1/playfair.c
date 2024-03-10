#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>

#define ALPHA "ABCDEFGHIJKLMNOPQRSTUVXYZ"
char* insert_spaces(const char* str) {
    char* new_str = (char*)malloc( (strlen(str) + strlen(str) / 2 + 1)* sizeof(char));
    if (new_str == NULL) {
        return NULL;
    }
    
    int j = 0;
    for (int i = 0; i < strlen(str); i++) {
        new_str[j++] = str[i];
        if ((i + 1) % 2 == 0 && i != strlen(str) - 1) {
            new_str[j++] = ' ';
        }
    }
    new_str[j] = '\0';
    
    return new_str;
}
char* playfair_encrypt(const char* key, const char* text){
    if(key == NULL){
        return NULL;
    }
    if(text == NULL){
        return NULL;
    }
    char *result = (char*)calloc(strlen(text) + 1, sizeof(char));
    if (result == NULL) {
            return NULL; 
    }
    int a = 0;
    int res = 0;
    int final;
    for(int i = 0; i < strlen(text); i++){
        final = 0;
        if(text[i] != ' ' && !isalpha(text[i])){
            free(result);
            return NULL;
        }
        if(i < strlen(text) - 1 && toupper(text[i]) == toupper(text[i + 1]) && isalpha(text[i]) && text[i] != 'X' && text[i] != 'x' && res == 0){
            result[a++] = toupper(text[i]);
            // result[a++] = 'X';
    if(strlen(result) % 2 != 0){
        result[a++] = 'X';
        result[a] = '\0';
    }

            result[a++] = toupper(text[i + 1]);
            i++;
            final = 1;

        }
        if(isalpha(text[i]) && final == 0){
            if(res == 0){
                res = 1;
            }
            else if(res == 1){
                res = 0;
            }
            result[a++] = toupper(text[i]);
        }
    }
    result[a] = '\0';
    for(int j = 0; j < strlen(result); j++){
        if(result[j] == 'w' || result[j] == 'W'){
            result[j] = 'V';
        }
    }
    if(strlen(result) % 2 != 0){
        result[a++] = 'X';
        result[a] = '\0';
    }
    
    char *memory = (char*)calloc(strlen(key) + 1, sizeof(char));   
    if (memory == NULL) {
            free(result);
            return NULL; 
    }
    int  b = 0;
    for(int i = 0; i < strlen(key); i++){
        if(key[i] != ' ' && !isalpha(key[i])){
            free(memory);
             free(result);
            return NULL;
        }                            
        memory[b++] = toupper(key[i]);
    }
    memory[b] = '\0';
    for(int j = 0; j < strlen(memory); j++){
        if(memory[j] == 'w' || memory[j] == 'W'){
            memory[j] = 'V';
        }
    }
    char matrix[25];
    int index = 0;
    int k = 0;
    for(int j = 0; j < 25; j++){
            if(index < strlen(memory)){
                char ch = toupper(memory[index]);
                if(ch != ' ' && strchr(matrix, ch) == NULL){
                    matrix[j] = ch;
                    matrix[j + 1] = '\0';
                    index++;
                }
                else{
                    index++;
                    j--;
                }
            }
        else{
                char ch = ALPHA[k];
                if(ch != ' ' && strchr(matrix, ch) == NULL){
                    matrix[j] = ch;
                    matrix[j + 1] = '\0';
                }
                else{
                    j--;
                }
                k++;
        }
    }
    int help = 0;
    char result1[5][5];
    for(int j = 0; j < 5; j++){
        for(int i = 0; i < 5; i++){
           result1[j][i] = matrix[help++];
        //    printf("%c ",result1[j][i]);
        }
        // printf("\n");
    }
    // printf("%s\n",result);
    int x1 = -1;
    int x2 = -1;
    int y1 = -1;
    int y2 = -1;
    for(int i = 0; i < strlen(result); i+=2){
        for(int c = 0; c < 5; c++){
            for(int j = 0; j < 5; j++){
                if(result[i] == result1[c][j]){
                    x1 = j;
                    y1 = c;
                }
               if(result[i+1] == result1[c][j]){
                    x2 = j;
                    y2 = c;
                }
            }
        }
        if(x1 == x2){
            y1++;
            y2++;
            if(y1 > 4){
                y1 = 0;
            } 
            if(y2 > 4){
                y2 = 0;
            }
        }
        else if(y1 == y2){
            x1++;
            x2++;
            if(x1 > 4){
                x1 = 0;
            } 
            if(x2 > 4){
                x2 = 0;
            }
        }
        else{
            int x = x1;
            x1 = x2;
            x2 = x;
        }
        result[i] = result1[y1][x1];
        result[i+1] = result1[y2][x2];
    }
    char *sss = insert_spaces(result);
    if(sss == NULL){
        free(result);
    free(memory);
    return NULL;
    }
    free(result);
    free(memory);
    return sss;
}
 char* playfair_decrypt(const char* key, const char* text){
    if(key == NULL){
        return NULL;
    }
    if(text == NULL){
        return NULL;
    }
    for(int i = 0; i < strlen(text); i++){
        if(text[i] == 'W' || text[i] == 'w'){
            return NULL;
        }
    }
    char *memory = (char*)calloc(strlen(key) + 1, sizeof(char));   
    if (memory == NULL) {
            return NULL; 
    }
    int  b = 0;
    for(int i = 0; i < strlen(key); i++){
        if(key[i] != ' ' && !isalpha(key[i])){
            free(memory);
            return NULL;
        }                            
        memory[b++] = toupper(key[i]);

    }

    memory[b] = '\0';
    for(int j = 0; j < strlen(memory); j++){
        if(memory[j] == 'w' || memory[j] == 'W'){
            memory[j] = 'V';
        }
    }
    char matrix[25];
    int index = 0;
    int k = 0;
    for(int j = 0; j < 25; j++){
            if(index < strlen(memory)){
                char ch = toupper(memory[index]);
                if(ch != ' ' && strchr(matrix, ch) == NULL){
                    matrix[j] = ch;
                    matrix[j + 1] = '\0';
                    index++;
                }
                else{
                    index++;
                    j--;
                }
            }
        else{
                char ch = ALPHA[k];
                if(ch != ' ' && strchr(matrix, ch) == NULL){
                    matrix[j] = ch;
                    matrix[j + 1] = '\0';
                }
                else{
                    j--;
                }
                k++;
        }
    }
    int help = 0;
    char result1[5][5];
    for(int j = 0; j < 5; j++){
        for(int i = 0; i < 5; i++){
           result1[j][i] = matrix[help++];
        }
    }

    //for text
    int count=0;
    for(int i = 0; i < strlen(text); i++){
        if(isalpha(text[i])){
            count++;
        }
    }
    char *brain = (char*)calloc(count + 1, sizeof(char));
    if (brain == NULL) {
        free(memory);
        return NULL; 
    }
    int c=0;
    for(int i = 0; i < strlen(text); i++){
        if(isalpha(text[i])){
            brain[c]=text[i];
            c++;
        }
    }
    int x1 = -1;
    int x2 = -1;
    int y1 = -1;
    int y2 = -1;
    for(int i = 0; i < count; i+=2){
        for(int c = 0; c < 5; c++){
            for(int j = 0; j < 5; j++){
                if(brain[i] == result1[c][j]){
                    x1 = j;
                    y1 = c;
                }
               if(brain[i+1] == result1[c][j]){
                    x2 = j;
                    y2 = c;
                }
            }
        }
        if(x1 == x2){
            y1--;
            y2--;
            if(y1 < 0){
                y1 = 4;
            } 
            if(y2 < 0){
                y2 = 4;
            }
        }
        else if(y1 == y2){
            x1--;
            x2--;
            if(x1 < 0){
                x1 = 4;
            } 
            if(x2 < 0){
                x2 = 4;
            }
        }
        else{
            int x = x1;
            x1 = x2;
            x2 = x;
        }
        brain[i] = result1[y1][x1];
        brain[i+1] = result1[y2][x2];

    }
    // free(brain);
    free(memory);
    return brain;
 }
int main(){

char *enc;
enc = playfair_encrypt("Ach poveda kdeze si mi tak dlho ako tazko za tebou cakam", "Zvierata stali na boku a lizali svojich skamenenych bratov");
// playfair_decrypt("Ak by sme poveda oboch dobre nezlahodili mohol by sa napapreny vlk do nas oddat ale sprobujme im hodit po kusku slaniny s chlebom ", "CM UT EV FM EV CI GP SA LO OV MP ZM OS KP RD ZU ZM DL KA QT CF TU KP JD KA KY SA VE MS VU OC MZ BM XV UT ZK");
printf("%s", enc);
free(enc);
    return 0;
}