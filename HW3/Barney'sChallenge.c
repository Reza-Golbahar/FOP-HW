#include <stdio.h>
#include <math.h>
#define MAX_SIZE 100

int main() {
    int numbercount = 0;
    int numbers[MAX_SIZE]; 
    int result[MAX_SIZE]; //for storing powed_digits_sum for each number

    scanf("%d", &numbercount);
    for(int i1=0;i1<numbercount;i1++) //inputing all the numbers and storing them in an array
        scanf("%d", &numbers[i1]);
    
    
    for(int counter=0;counter<numbercount;counter+=1){
        int current_number = numbers[counter];
        int digit_count = 0;
        int current_number_copy = current_number;
        int digits[MAX_SIZE];
        for(int i2 =0;current_number_copy;i2++){ /*Both finding digit count of each number and storing each number 
        for calculating powed_digits_sum at the same time*/
            digit_count +=1;
            digits[i2] = current_number_copy % 10;
            current_number_copy /= 10;
        }
        double powed_digits_sum = 0; //it has to be double because function 'pow' returns a double number.
        for (int i3=0;i3<digit_count; i3++){
            powed_digits_sum += pow(digits[i3], digit_count);
        }
        result[counter] = powed_digits_sum;
    }

    for (int i4=0;i4<numbercount;i4++){
        if (numbers[i4] == result[i4])
            printf("%d is Armstrong\n", numbers[i4]);
        else{
            printf("%d is Not Armstrong\n", numbers[i4]);
        }
    }
    return 0;
}