#include <stdio.h>
#include "bmp.h"
#include "playfair.h"
int main(){
char* reversed = reverse("Hello world!");
printf("%s\n", reversed);
char* encrypted;
encrypted = vigenere_encrypt("CoMPuTeR", "Hello world!");
printf("%s\n", encrypted);

}
// для виравнивания пробелов astyle --mode=c --indent=spaces=4 mai