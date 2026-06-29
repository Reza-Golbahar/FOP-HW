#include <stdio.h>
#define MAX_SIZE 100

int main() {
    int count;
    scanf("%d", &count);
    int numbers[MAX_SIZE];
    for (int i=0;i<count;i++)
        scanf("%d", &numbers[i]);    
    
    int status=1;
    while(status<2){
        int temp[MAX_SIZE]; 
        char operand;
        int a1, a2;
        scanf("%c %d %d", &operand, &a1, &a2);
        switch(operand){
        case 114: //we have to compare the variable with an integer not the character'r'
            for(int i=a1;i<a2;i++){
                temp[i-1] = numbers[i-1];
        }
            int a1_copy = a1; //we need this variable because we are both adding it by 1 and need its first value for our 'for' condition
            for(int i=a2-1;i>=a1_copy;i--){
                numbers[i-1] = temp[a1-1];
                a1+=1;
            }
            break;
        case 115: //'s'
            for (int i=a2-2;i>=a1;i--){ // we start sorting from the last two numbers.Then we sort the last 3 numbers, and...
                for (int j=i;j<=a2-2;j++){
                    if (numbers[j-1]>numbers[j]){
                        int ntemp = numbers[j-1];
                        numbers[j-1] = numbers[j];
                        numbers[j] = ntemp;
                    }
                }
            }
            break;
        
        case 100: //'d' 
            for (int i=a1;i<a2;i++)
                numbers[i-1] *=2;
            break;
        
        case 101: //'e'
            for (int i=0;i<count;i++)
                printf("%d ", numbers[i]);
            status += 1;
            break;
                
}}
    return 0;
}