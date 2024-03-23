#include<stdio.h>
#include<stdlib.h>
unsigned long long mm(unsigned long long num){
    unsigned long long sum = 0;
    unsigned long long last= 0;
    while(num>0){
        if(num == 0){
            num = sum;
            sum = 0;
        }
        last = num%10;
        sum += last;
        num /= 10;
    }
     if(sum > 9){
        sum = mm(sum);
    }
    return sum;
}

int main(){
    unsigned long long num;
    scanf("%llu", &num);
    printf("%llu\n", mm(num));
    return 0;
}