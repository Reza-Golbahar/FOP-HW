#include <stdio.h>
#include <math.h>

int main() {
    int a, b;
    scanf("%d %d", &a, &b);

    int a_1bit = 0;
    int b_1bit= 0;
    int a_copy = a;
    int b_copy = b;

    a_1bit += (a_copy%2);
    a_copy/=2;
    a_1bit += (a_copy%2);
    a_copy/=2;
    a_1bit += (a_copy%2);
    a_copy/=2;
    a_1bit += (a_copy%2);
    a_copy/=2;
    a_1bit += (a_copy%2);
    a_copy/=2;
    a_1bit += (a_copy%2);
    a_copy/=2;
    a_1bit += (a_copy%2);
    a_copy/=2; 
    a_1bit += (a_copy%2);
    a_copy/=2; 


    b_1bit += (b_copy%2);
    b_copy/=2;
    b_1bit += (b_copy%2);
    b_copy/=2;
    b_1bit += (b_copy%2);
    b_copy/=2;
    b_1bit += (b_copy%2);
    b_copy/=2;
    b_1bit += (b_copy%2);
    b_copy/=2;
    b_1bit += (b_copy%2);
    b_copy/=2;
    b_1bit += (b_copy%2);
    b_copy/=2;
    b_1bit += (b_copy%2);
    b_copy/=2;    

    int exponent = (a_1bit + b_1bit) %2;
    int b1 = pow(-1.0, exponent)*b;
    printf("%d", a + b1);

    return 0;
}