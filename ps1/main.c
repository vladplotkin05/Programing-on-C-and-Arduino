#include <stdio.h>
#include "bmp.h"
#include "playfair.h"
int main(){
char* reversed = reverse("Hello world!");
printf("%s\n", reversed);
char* encrypted;
encrypted = vigenere_encrypt("CoMPuTeR", "Hello world!");
printf("%s\n", encrypted);
char* decrypted;
decrypted = vigenere_decrypt("CoMPuTeR", encrypted );
printf("%s\n", decrypted);

unsigned char* encrypted1;a

encrypted1 = bit_encrypt("Hello world!");
for(int i=0; i < 12;i++) {
    printf("%x ", encrypted1[i]);
}

decrypted = bit_decrypt(encrypted1);
printf("%s", decrypted);
free(encrypted);
free(encrypted1);
free(decrypted);
	unsigned char* help5;
	help5 = bmp_encrypt("Computer","Hello world!");
	for(int i=0; i < 12;i++) {
    	printf("%x ", help5[i]);
}

char *encrypted, *decrypted;

// even length of string
encrypted = playfair_encrypt("SeCReT", "Hello world");
printf("%s", encrypted);
// "Hello world" --> "HELXLOVORLDX"
// IS JZ JQ XN TK JC
decrypted = playfair_decrypt("SeCReT", encrypted);
printf("%s", decrypted);
// HELXLOVORLDX
free(encrypted);
free(decrypted);

printf("\n");
	for(int i=0; i < 12;i++) {
    		printf("%d ", help5[i]);
		}
	printf("\n");
	char* help6;
	help6 = bmp_decrypt("Computer", help5);
	printf("%s\n", help6);
        free(help6);
	free(help5);
    	return 0;

}