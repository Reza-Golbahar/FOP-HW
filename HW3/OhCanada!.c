#include <stdio.h>
#define MAX_SIZE 100

int main() {
    int count;
    scanf("%d", &count);
    unsigned long long int IDcodes[MAX_SIZE]; //we mustn't define it as int.
    for(int counter1=0;counter1<count;counter1++){
        scanf("%llu", &IDcodes[counter1]);}
    
    
    for(int counter2=0;counter2<count;counter2++) {
        unsigned long long int idcode = IDcodes[counter2];
        int ControlDigit = idcode % 10;
        unsigned long long int TotalSum =0;
        idcode /=10;
        for(int i=2;i<11;i++){
            int digit = idcode % 10;
            TotalSum += (digit * i);
            idcode /= 10;
        }
        int mod = TotalSum %11;
        if (mod>=2)
            mod = 11- mod;
        if (mod==ControlDigit)
            printf("YES\n");
        else
            printf("NO\n");

        }
    return 0;
}