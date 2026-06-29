#include "grader.h"
#include <stdio.h>
#include <stdarg.h> //enables access to the arguments of the variadic function

double average(int n, ...){ //variadic function
    va_list numbers;
    va_start(numbers, n);
    double sum=0;
    for (int i=0;i<n;i++){
        double x = va_arg(numbers, double);
        sum += x;}
    va_end(numbers);
    double average = sum/n;
    return average;
}

double variance(int n, ...) { //variadic function
    va_list numbers;
    va_start(numbers, n);
    double sum1=0;
    for (int i=0;i<n;i++)
        sum1 += va_arg(numbers, double);
    va_end(numbers);     
    double avg = sum1/n;
    
    double sum2=0;
    va_start(numbers, n); //we can use this function twice
    for (int i=0;i<n;i++){
        double x = va_arg(numbers, double);
        sum2 += (x-avg)*(x-avg);
    }
    va_end(numbers);
    double variance = sum2/(n-1);
    return variance;
}

double calculate_a(int n, double average_x, double average_y, double average_xy, double variance_x) {
    double z = (n)*(average_xy - (average_x*average_y));
    // printf("b%lf\n", z); 
    // printf("%lf", variance_x);
    // printf("c%lf\n", variance_x*variance_x);
    double a = z/((n-1)*variance_x);
    return a;
}

double calculate_b(double a, double average_x, double average_y) {
    double b = average_y - (a*average_x);
    return b;
}
