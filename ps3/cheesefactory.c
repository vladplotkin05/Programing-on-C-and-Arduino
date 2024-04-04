#include <stdio.h>
#include <stdlib.h>
#define SIZE 100


void cheese() {
    int count;
    int count1;
    scanf("%d   %d", &count, &count1);
    if(count == 0) {
        for(int i = 0; i < count1; i++) {
            printf("%.6f\n", (float)(100 / count1));
        }
        return;
    }
    if(count1 == 1) {
        printf("%.6f\n", (float)100.0);
    }
}


int main() {
    cheese();
    return 0;
}