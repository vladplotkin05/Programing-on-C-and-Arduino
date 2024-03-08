#include<stdio.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>
#include<math.h>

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

    for(int i = 0; i < strlen(key); i++){
        if(!isalpha(key[i])){
            return NULL;
        }

    }

    char* new_key = (char*)malloc((strlen(text) + 1) * sizeof(char));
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
    char* result = (char*)malloc((strlen(text) + 1)* sizeof(char));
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
        for(int i = 0; i < strlen(key); i++){
        if(!isalpha(key[i])){
            return NULL;
        }

    }
        char* new_key = (char*)malloc(strlen(text) + 1);
            if(new_key == NULL){    
        // free(new_key);
        return NULL;
            }

    //  int a = 0;

    // for(int i = 0; i < strlen(text); i++){
    //     if(isalpha(text[i])){
    //          if(a == strlen(key)){
    //         a = 0;
    //     }
    //     new_key[i] = toupper(key[a++]);
    //     }
    //    new_key[i] = text[i];
    // }
    for (int i = 0, j = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            new_key[i] = toupper(key[j]);
            j = (j + 1) % strlen(key);
                    } else {
            new_key[i] = text[i];
        }
    }
    new_key[strlen(text)] = '\0';
    char* result = (char*)malloc(strlen(text) + 1 );
           if(result == NULL){
        free(new_key);
        return NULL;}

      for(int i = 0; i < strlen(text); i++){
        if(isalpha(text[i])){
            // result[i] = toupper(text[i]) - (new_key[i] - 65);
            char rr = text[i] - (new_key[i] - 65);
            if(rr < 65){
            // if(result[i] < 65){
                // result[i] = toupper(text[i]) - (new_key[i] - 65) + 26;
            rr += 26;
            }
            result[i] = rr;
            
        }else{
            result[i]=text[i];
        }
      }
 result[strlen(text)] = '\0';      

    free(new_key);    
    return result;

} 
int* to_bits(int num){
        int *res = (int *)malloc(8 * sizeof(int));
    if (res == NULL) {
        return NULL;
    }
    for(int j = 7;j >= 0;j--){
        res[j] = num%2;
        num /= 2;
    }
    return res;
}
int to_int(int bits[8]){
    int res=0;
    for(int  a = 7;a >= 0;a--){
        res += bits[a] * pow(2,7-a);
    }
    return res;
}
unsigned char* bit_encrypt(const char* text){
   if(text == NULL){
        return NULL;
    }
    int *a;
    int tmp;
    unsigned char* result = (unsigned char*)malloc(strlen(text)+1);
  if(result == NULL){
        return NULL;}
    for(int i = 0; i < strlen(text); i++){
        a = to_bits(text[i]);
        tmp=a[0];
        a[0]=a[1];
        a[1]=tmp;
        tmp=a[2];
        a[2]=a[3];
        a[3]=tmp;
        for(int j=4;j<8;++j){
            a[j]=a[j-4]^a[j];
        }
        result[i]=to_int(a);
    free(a);
    }

    // free(a);
    result[strlen(text)] = '\0';
    return result;
}

char* bit_decrypt(const unsigned char* text){
  if(text == NULL){
        return NULL;
    }
    int *a;
    int tmp;
    int lengs=0;
    while(text[lengs]!='\0'){
        lengs++;
    }
    char* result = (char*)malloc(lengs+1);
  if(result == NULL){
        return NULL;}
    for(int i = 0; i < lengs; i++){
        a = to_bits(text[i]);
       
        for(int j=4;j<8;++j){
            a[j]=(a[j-4]^a[j]);
        }
        tmp=a[0];
        a[0]=a[1];
        a[1]=tmp;
        tmp=a[2];
        a[2]=a[3];
        a[3]=tmp;
        result[i]=to_int(a);
    free(a);
    }
    // free(a);
    result[lengs] = '\0';
    return result;
}



unsigned char* bmp_encrypt(const char* key, const char* text) {
    if (key == NULL || text == NULL)
        return NULL;

    char* reversed_text = reverse(text);
    if (reversed_text == NULL)
        return NULL;

    char* vigenere_encrypted_text = vigenere_encrypt(key, reversed_text);
    free(reversed_text);
    if (vigenere_encrypted_text == NULL)
        return NULL;

    unsigned char* encrypted_text = bit_encrypt(vigenere_encrypted_text);
    free(vigenere_encrypted_text);
        if (encrypted_text == NULL) {
        return NULL;
    }
    return encrypted_text;
}

char* bmp_decrypt(const char* key, const unsigned char* text) {
    if (key == NULL || text == NULL)
        return NULL;

    char* bit_decrypted_text = bit_decrypt(text);
    if (bit_decrypted_text == NULL)
        return NULL;

    char* vigenere_decrypted_text = vigenere_decrypt(key, bit_decrypted_text);
    free(bit_decrypted_text);
    if (vigenere_decrypted_text == NULL)
        return NULL;

    char* reversed_text = reverse(vigenere_decrypted_text);
    free(vigenere_decrypted_text);
    if (reversed_text == NULL) {
        return NULL;
    }
    return reversed_text;
}

//  int main(){
//     unsigned char* encrypted1;

// encrypted1 = bit_encrypt("Hello world!");
// for(int i=0; i < 12;i++) {
//     printf("%x ", encrypted1[i]);
// }

// char* res=bit_decrypt(encrypted1);
// printf("\n%s\n",res);
//  }


