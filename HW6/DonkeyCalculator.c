#include <stdio.h>
#include <string.h>

int give_symbol_value(char symbol){
    if (symbol == 'I') return 1;
    else if (symbol == 'V') return 5;
    else if (symbol == 'X') return 10;
    else if (symbol == 'L') return 50;
    else if (symbol == 'C') return 100;
    else if (symbol == 'D') return 500;
    else if (symbol == 'M') return 1000;
    return 0;  // Just in case there's an invalid symbol
}

int decimal(char roman_number[]) {
    int output = 0;
    int length = strlen(roman_number);
    
    for (int i = 0; i < length; i++) {
        int value = give_symbol_value(roman_number[i]);
        
        if (i + 1 < length && value < give_symbol_value(roman_number[i + 1])) {
            output -= value;
        } else {
            output += value;
        }
    }
    
    return output;
}

int main() {
    long long int question_count;
    scanf("%lld", &question_count);
    
    int output[10000]; 
    
    for (int x = 0; x < question_count; x++) {
        char roman_number1[10], operand[8], roman_number2[10];

        scanf("%s %s", roman_number1, operand);
        if (strcmp(operand, "divided") == 0) {
            char temp[2];
            scanf("%s", temp);  // Deal with "by"
        }
        scanf("%s", roman_number2);

        int decimal_number1 = decimal(roman_number1);
        int decimal_number2 = decimal(roman_number2);
        
        if (strcmp(operand, "plus") == 0) {
            output[x] = decimal_number1 + decimal_number2;
        } else if (strcmp(operand, "minus") == 0) {
            output[x] = decimal_number1 - decimal_number2;
        } else if (strcmp(operand, "times") == 0) {
            output[x] = decimal_number1 * decimal_number2;
        } else if (strcmp(operand, "divided") == 0) {
            output[x] = decimal_number1 / decimal_number2;
        } else if (strcmp(operand, "mod") == 0) {
            output[x] = decimal_number1 % decimal_number2;
        }
    }
    
    for (int i = 0; i < question_count; i++) {
        printf("%d\n", output[i]);
    }
    
    return 0;
}
