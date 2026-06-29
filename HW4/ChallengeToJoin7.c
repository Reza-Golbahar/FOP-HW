#include <stdio.h>

unsigned long long int square_side(unsigned long long int a, unsigned long long int b){

    if (a<b){
        if (b%a==0)
            return a;
        return square_side(a, b%a);}
    else if (b<a){
        if (a%b==0)
            return b;
        return square_side(a%b, b);
    }
    return a; //if a=b
}

int main(){
    unsigned long long int a, b;
    scanf("%llu %llu", &a, &b);
    printf("%llu", square_side(a, b));
}