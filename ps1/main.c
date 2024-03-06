#include <stdio.h>
#include "bmp.h"
#include "playfair.h"
int main(){
char* reversed = reverse("Hello world!");
printf("%s\n", reversed);
char* encrypted;
encrypted = vigenere_encrypt("CoMPuTeR", "Hello world!");
printf("%s\n", encrypted);
encrypted = bit_encrypt("Hello world!");
for(int i=0; i < 12;i++) {
    printf("%x ", encrypted[i]);
}
free(encrypted);
}