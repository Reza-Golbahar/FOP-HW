#include <stdio.h>
#define MAX_DIGITS 70
#include <math.h>

int digit_count(unsigned long long int num){
    unsigned long long int count = 0;
    for (int i=0;num>0;i++){
        num /=10;
        count ++;
    }
    return count;
}

int get_digits(unsigned long long int num, int digits[]){
    //digits[0] = Number of digits the number has
    digits[0] = digit_count(num); 
    for (int i=0;i<digits[0]; i++){
        digits[digits[0] - i] = num%10;
        num /=10;
    }
    return digits[MAX_DIGITS]; 
}

unsigned long long int decimal(unsigned long long int num, int base){
    int digits[MAX_DIGITS];
    get_digits(num, digits);
    unsigned long long int nd = 0;
    unsigned long long int exp[MAX_DIGITS] = {0, 1}; // for calculating base ** i //1-based
    for (int i=0;i<digits[0];i++){
        nd += (digits[digits[0]-i] * exp[i+1]);
        exp[i+2] = exp[i+1] * base;
    }
    return nd;
}

unsigned long long int change_to_base2(unsigned long long int num, int base){
    unsigned long long int nbase2 = 0;
    unsigned long long int exp[MAX_DIGITS] = {0, 1}; // for calculating digit ** i
    for (int i=0;num>0;i++){
        int digit = num % base;
        nbase2 += digit * exp[i+1];
        exp[i+2] = exp[i+1] * 10;
        num /= base;
    }
    return nbase2;
}

int main() {
    unsigned long long int n;
    int base1, base2;
    int segment[10]  = {6, 2, 5, 5, 4, 5, 6, 3, 7, 6};

    scanf("%llu", &n);
    scanf("%d %d", &base1, &base2);
    if (n==0){
        printf("6");
        return 0;}
    unsigned long long int nd = decimal(n, base1); //we can assign the return value to a variable becuase it's an int.the opposite of what happens to the funtciont'get_ditis'
    unsigned long long int nbase2 = change_to_base2(nd, base2);
    int digits[MAX_DIGITS];
    get_digits(nbase2, digits); //digits[0] = number of the digits the number has //no need for [] in passing an array to a function
    int Total = 0;
    for (int i=0;i<digits[0];i++)
        Total += segment[digits[i+1]];
    
    printf("%d", Total);
    return 0;
}