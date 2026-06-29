#include <stdio.h>
#include <math.h>

int main(){
    double a, b, c, d;
    scanf("%lf %lf %lf %lf", &a, &b, &c, &d); //Pay attention that these numbers are not always integers.
    double delta = (4*b*b) - (12*a*c);
    if (delta>0){
        double x_1, x_2;
        x_1 = ((-2*b) - sqrt(delta))/(6*a);
        x_2 = ((-2*b) + sqrt(delta))/(6*a);
        double temp;
        if (x_1>x_2){
            temp = x_1;
            x_1 = x_2;
            x_2 = temp;
        }   
        printf("%.2lf, %.2lf", x_1, x_2);
        
    }
    else{
        printf("No Local Extrema Points");
    }
}
