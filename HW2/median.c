#include <stdio.h>

int main() {
    int a, b, c;
    scanf("%d %d %d", &a, &b, &c);
    if (((a<=b) & (b<=c)) | ((c<=b) & (b<=a))){
        a = a+b;
        b = a-b;
        a = a-b;
    }
    if (((a<=c) & (c<=b)) | ((b<=c) & (c<=a))){
        a = a+c;
        c = a-c;
        a = a-c;
    }
    printf("%d", a);
    return  0;
}