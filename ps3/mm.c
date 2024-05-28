#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

double mm(char num[1000000]) {
    double sum = 0;
    for(int i = 0; i < strlen(num); i++) {
      sum += num[i] - '0';
    }
    if(sum >= 10) {
        int i = 0;
        while(sum / pow(10, i) >=10) {
            i++;
        }
        char *num1 = (char *)malloc((unsigned long long)i + 1);
        for(int j = i; j >= 0; j--) {
            num1[j] = (char)(((int)sum % 10) + '0');
            sum /= 10;            
        }
        num1[i + 1] = '\0';
        sum = mm(num1);
        free(num1);
        return sum;
    }
    return sum;
}

int main() {
    char num[1000000];
    scanf("%s", num);
    printf("%ld\n", (unsigned long)mm(num));
    return 0;
}
