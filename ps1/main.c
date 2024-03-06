#include <stdio.h>
#include "bmp.h"
#include "playfair.h"
int main(){
 char *fff, *fff1;
  fff = playfair_encrypt("eee", "eee");
  fff1 = playfair_decrypt("eee", fff);

  fff = vigenere_encrypt("eee", "eee");
  fff1 = vigenere_decrypt("eee", fff);

  unsigned char *ggg = bmp_encrypt("eee", "eee");
  fff1 = bmp_decrypt("eee", ggg);
  free(fff);
  free(fff1);
  free(ggg);
}
// для виравнивания пробелов astyle --mode=c --indent=spaces=4 mai