#include <stdio.h>
#define MAX_SIZE 100000

int main() {
    long long int count;
    long long int result = -1;
    scanf("%lld", &count);
    long long int numbers[MAX_SIZE]; //we mustn't use 'int'
    for (int i=0;i<count;i++)
        scanf("%lld", &numbers[i]);
    
    for (int i=count-1;i>1;i--){
        if (numbers[i]<numbers[i-1]+numbers[i-2]){
            result = numbers[i] + numbers[i-1] + numbers[i-2];
            break;
        }
    }
    printf("%lld", result);
    return 0;
}