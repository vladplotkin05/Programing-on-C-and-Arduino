#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>


char* reverse(const char* text){
    if( text == NULL){
        return NULL;
    }
    char *result = (char*)calloc(strlen(text) + 1, sizeof(char));
        if (result == NULL) {
        return NULL; 
        }
    for(int i = 0; i < strlen(text); i++){
        result[strlen(text) - 1 - i] = toupper(text[i]);
    }
    // result[strlen(text) + 1] = '\0';
    return result;
}
char* vigenere_encrypt(const char* key, const char* text){
    if(key == NULL){
        return NULL;
    }
    if(text == NULL){
        return NULL;
    }

    for(int i = 0; strlen(key); i++){
        if(isalpha(key[i]) != true){
            return NULL;
        }

    }

    char* new_key = (char*)malloc((strlen(text)) + 1) * sizeof(char));
    if(new_key == NULL){
        return NULL;
    }
    int a = 0;
    for(int i = 0; i < strlen(text); i++){
        if(isalpha(text[i])){
            new_key[i] = toupper(key[a % strlen(key)]);
            a++;
        }else{
            new_key[i] = text[i];
        }
       
    }
    new_key[strlen(text)] = '\0';
    char* result = (char*)malloc(strlen(text) * sizeof(char));
        if(result == NULL){
        free(new_key);
        return NULL;
    }
      for(int i = 0; i < strlen(text); i++){
        if(isalpha(text[i])){
            result[i] = ((new_key[i] - 'A') + toupper(text[i]) - 'A') % 26 + 'A';            
            if(result[i] > 90){
                result[i] = new_key[i] - 65 + toupper(text[i]) - 26;
            }
        }else{
            result[i]=text[i];
        }
      }
      result[strlen(text)]='\0';
    free(new_key);    
    return result;
}

char* vigenere_decrypt(const char* key, const char* text){
    if(key == NULL){
        return NULL;
    }
    if(text == NULL){
        return NULL;
    }
        for(int i = 0; strlen(key); i++){
        if(isalpha(key[i]) != true){
            return NULL;
        }

    }
        char* new_key = (char*)malloc(strlen(text) + 1);
            if(new_key == NULL){    
        free(new_key);
        return NULL;
            }
    int a = 0;

    for(int i = 0; i < strlen(text); i++){
        if(isalpha(text[i])){
             if(a == strlen(key)){
            a = 0;
        }
        new_key[i] = toupper(key[a++]);
        }
       new_key[i] = text[i];
    }
    new_key[strlen(text)] = '\0';
    char* result = (char*)malloc(strlen(text) + 1 );
           if(result == NULL){
        free(new_key);
        return NULL;}
      for(int i = 0; i < strlen(text); i++){
        if(isalpha(text[i])){
            result[i] = toupper(text[i]) - (new_key[i] - 65);
            
            if(result[i] < 65){
                result[i] = toupper(text[i]) - (new_key[i] - 65) + 26;
            }
        }else{
            result[i]=text[i];
        }
      }
 result[strlen(text)] = '\0';      

    free(new_key);    
    return result;

} 
// int* to_bits(int num){
//         int *res = (int *)malloc(8 * sizeof(int));
//     if (res == NULL) {
//         return NULL;
//     }
//     for(int j = 7;j >= 0;j--){
//         res[j] = ((num%2) == 1);
//         num /= 2;
//     }
//     return res;
// }
// int to_int(int bits[8]){
//     int res=0;
//     return res;
// }
unsigned char* bit_encrypt(const char* text){
//    if(text == NULL){
//         return NULL;
//     }
//     int *a;
//     int tmp;
//     unsigned char* result = (unsigned char*)malloc(strlen(text)+1);

//     for(int i = 0; i < strlen(text)/sizeof(char); i++){
//         a = to_bits(text[i]);
//         tmp=a[0];
//         a[0]=a[1];
//         a[1]=tmp;
//         tmp=a[2];
//         a[2]=a[3];
//         a[3]=tmp;
//         for(int j=4;j<8;++j){
//             a[j]=a[j-4]^a[j];
//         }
//         result[i]=to_int(a);
//     }
    // return result;
    return NULL;
}

char* bit_decrypt(const unsigned char* text){
//    char* result = (char*)malloc(strlen(text) / sizeof(char));
//     for(int i = 0; i < strlen(text)/sizeof(unsigned char); i++){
//          char a = 0;
//         for(int j = 0; j < 8; j++){
//             a = a * 2 + bytes[i][j];
//         }
//          result[i] = text[i];
//     }
//     text[strlen(text)/sizeof(unsigned char) - 1] = '\0';
return NULL;
}



//unsigned char* bmp_encrypt(const char* key, const char* text){}


//char* bmp_decrypt(const char* key, const unsigned char* text){}
// int main(){
// encrypted = bit_encrypt("Hello world!");
// for(int i=0; i < 12;i++) {
//     printf("%x ", encrypted[i]);
//     //80 9c 95 95 96 11 bc 96 b9 95 9d 10
// }
// char* reversed = reverse("Nic sme poveda nezastrelili ale sme doviedli dvoch vlkov a do mastale sme ich zatvorili ");
// printf("%s\n", reversed);
// free(encrypted);
// }



