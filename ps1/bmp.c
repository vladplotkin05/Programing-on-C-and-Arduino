#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>


char* reverse(const char* text){
    if( text == NULL){
        return NULL;
    }
    char *result = (char*)calloc(strlen(text)/sizeof(char) , sizeof(char));
    for(int i = 0; i < strlen(text)/sizeof(char); i++){
        result[(strlen(text)/sizeof(char)) - 1 - i] = toupper(text[i]);
    }
    return result;
}
//char* vigenere_encrypt(const char* key, const char* text){}

//char* vigenere_decrypt(const char* key, const char* text){}

//unsigned char* bit_encrypt(const char* text){}

//char* bit_decrypt(const unsigned char* text){}


//unsigned char* bmp_encrypt(const char* key, const char* text){}


//char* bmp_decrypt(const char* key, const unsigned char* text){}




