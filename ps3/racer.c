#include<stdio.h>
#include<math.h>
#include<stdlib.h>

double timepart(double *speed, double *length, double k, int n){
    double sum = 0.0;
    for(int i = 0; i < n; i++){
        if((speed[i] + k) != 0){
        sum += (length[i]/(speed[i] + k));
        }
        else{
            sum+= 1000000;// because length/(speed[i]+k)~= 0 
        } 
    }
    return sum;
}

double racer(double *speed, double *length, int n,double time){
    double right = 1000000;
    double left = -1000000;
    // while(((right - left) > pow(10,-9)) || ((right - left) < pow(10,-9))){
    while((right - left) > 1e-9){
        
        // while ((right - left) > 1e-6) {
        double time1 = timepart(speed,length,((left+right)/2),n);
        if(time > time1){
            left = (left+right)/2;
        }
        else{
            right = (left+right)/2;
        }
    }
    return -right;
}

int main(){
    int n;
    double time;
    scanf("%d",&n);
    scanf("%lf",&time);
    double *speed = calloc((unsigned int)n, sizeof(double)); 
        if(speed == NULL){
            return -1;
        }
    double *length = calloc((unsigned int)n, sizeof(double)); 
        if(length == NULL){
            free(speed);
            return -1;
        }

    for(int i = 0; i < n; i++){
        scanf("%lf", &length[i]);   
        scanf("%lf", &speed[i]);
    }
    double k = racer(speed,length,n,time);
    printf("%.9lf\n", k);
    free(speed);
    free(length);
    return 0;
}
