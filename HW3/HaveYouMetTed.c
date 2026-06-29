#include <stdio.h>
#include <math.h>
#define MAX_SIZE 1000

int main() {
    int string_length, question_count;
    long int p, m;
    scanf("%d%d%ld%ld", &string_length, &question_count, &p, &m);
    long int HashList[27]; //1-based array(We ignore HashList[0])
    for (int i=1;i<27;i++)
        scanf("%ld", &HashList[i]);
    
    char string[MAX_SIZE+1];
    for (int i=1;i<=string_length;i++) //1-based array 
        scanf(" %c", &string[i]); //if you don't add the space in the string, it will count the space as a character
        //note the space after %c

    long int queries1[MAX_SIZE+1]; //1-based
    long int queries2[MAX_SIZE+1];
    long int queries3[MAX_SIZE+1];
    for (int i=0;i<question_count;i++)
        scanf("%d%d%ld", &queries1[i+1], &queries2[i+1], &queries3[i+1]);//inputing l r hash
    
    unsigned long long int pp[MAX_SIZE+1]; //we create this to help us calculate p to the power of i-1
    pp[0] = 1;
    for (int i=0;i<question_count;i++){
        unsigned long long int hashSum = 0;
        int j=queries1[i+1];
        int index = 0;
        if (queries2[i+1]>=j){
            for (;j<=queries2[i+1];j++){
                //calculating hash
                pp[index+1] = pp[index] * p;
                pp[index+1] %= m;
                unsigned long long int pp_copy = pp[index];
                pp_copy *= HashList[string[j]-96];
                pp_copy %= m;
                hashSum += pp_copy;
                hashSum %= m;
                index += 1;
        }}
        else {    
            for (;j>=queries2[i+1];j--){
                //calculating hash
                pp[index+1] = pp[index] * p;
                pp[index+1] %= m;
                unsigned long long int pp_copy = pp[index];
                pp_copy *= HashList[string[j]-96];
                pp_copy %= m;
                hashSum += pp_copy;
                hashSum %= m;
                index += 1;
                }}
        
        if (hashSum == queries3[i+1])
        printf("YES\n");
        else
        printf("NO\n");
    }
    return 0;
}