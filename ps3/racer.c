#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double timepart(double *speed, double *length, double k, int n) {
    double sum = 0.0;
    for(int i = 0; i < n; i++) {
        if((speed[i] + k) > 0) {
            sum += (length[i] / (speed[i] + k));
        }
        else {
            return 10000000000;
        } 
    }
    return sum;
}

double racer(double *speed, double *length, int n, double time) {
    double right = 100000;
    double left = -100000;
    while(fabs(left - right) > pow(10, -10)) {
        double time1 = timepart(speed,length,((left + right) / 2), n);
        if(time > time1) {
            right = (left + right) / 2;
        }
        else {
            left = (left + right) / 2;
        }
    }
    return left;
}

int main() {
    int n;
    double time;
    scanf("%d %lf", &n, &time);
    double *speed = calloc((unsigned int)n, sizeof(double)); 
    if(speed == NULL) {
        return -1;
    }
    double *length = calloc((unsigned int)n, sizeof(double)); 
    if(length == NULL) {
        free(speed);
        return -1;
    }

    for(int i = 0; i < n; i++) {
        scanf("%lf %lf", &length[i], &speed[i]);
    }
    double k = racer(speed, length, n, time);
    printf("%.9lf\n", k);
    free(speed);
    free(length);
    return 0;
}
