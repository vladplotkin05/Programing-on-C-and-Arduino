#include <stdio.h>
#include "bmp.h"
int main(){
    char* reversed = reverse("Hello world!");
    printf("%s\n", reversed);
    // "!DLROW OLLEH"
}
// для виравнивания пробелов astyle --mode=c --indent=spaces=4 main.c