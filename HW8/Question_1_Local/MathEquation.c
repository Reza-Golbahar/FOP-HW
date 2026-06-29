#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int compute_expression(const char *expression, int *final_result, int *error_flag);
int get_operator_precedence(char operator_char);
int execute_operation(int operand1, int operand2, char operator_char, int *error_flag);

int main(int argc, char *argv[]) {
    FILE *input_fp;
    FILE *output_fp;
    char input_expression[MAX_LENGTH];
    int calculated_result = 0;
    int division_error = 0;

    input_fp = fopen("input.txt", "r");

    
    fgets(input_expression, sizeof(input_expression), input_fp);

    input_expression[strcspn(input_expression, "\r\n")] = '\0';

    fclose(input_fp);

    compute_expression(input_expression, &calculated_result, &division_error);


    output_fp = fopen("output.txt", "w");

    // Remove all spaces from the expression
    char cleaned_expression[MAX_LENGTH] = "";
    int clean_index = 0;
    for(int idx = 0; input_expression[idx] != '\0'; idx++) {
        if(!isspace(input_expression[idx])) {
            cleaned_expression[clean_index++] = input_expression[idx];
        }
    }
    cleaned_expression[clean_index] = '\0';

    fprintf(output_fp, "%s", cleaned_expression);

    if (division_error == 1) {
        fprintf(output_fp, "=Error");
    } else {
        fprintf(output_fp, "=%d", calculated_result);
    }

    fclose(output_fp);
    return 0;
}

int compute_expression(const char *expr, int *result, int *error_flag) {
    int operand_stack[MAX_LENGTH];
    char operator_stack[MAX_LENGTH];
    int operand_top = -1, operator_top = -1;
    int pos = 0;
    int expr_length = strlen(expr);

    while (pos < expr_length) {
        if (isspace(expr[pos])) {
            pos++;
            continue;
        }

        if (isdigit(expr[pos]) || (expr[pos] == '-' && (pos == 0 || 
            expr[pos-1] == '+' || expr[pos-1] == '-' || expr[pos-1] == '*' || expr[pos-1] == '/'))) {
            int number = 0;
            int is_negative = 0;

            // Handle negative numbers
            if (expr[pos] == '-') {
                is_negative = 1;
                pos++;
            }

    
            while (pos < expr_length && isdigit(expr[pos])) {
                number = number * 10 + (expr[pos] - '0');
                pos++;
            }

            if (is_negative) {
                number = -number;
            }

            
            operand_stack[++operand_top] = number;
        }
        
        else {
            char current_operator = expr[pos];

            
            while (operator_top != -1 && get_operator_precedence(operator_stack[operator_top]) >= get_operator_precedence(current_operator)) {
                int operand2 = operand_stack[operand_top--];
                int operand1 = operand_stack[operand_top--];
                char op = operator_stack[operator_top--];
                int intermediate_result = execute_operation(operand1, operand2, op, error_flag);
                if (*error_flag) {
                    return 0;
                }
                operand_stack[++operand_top] = intermediate_result;
            }

            
            operator_stack[++operator_top] = current_operator;
            pos++;
        }
    }

    
    while (operator_top != -1) {
        int operand2 = operand_stack[operand_top--];
        int operand1 = operand_stack[operand_top--];
        char op = operator_stack[operator_top--];
        int intermediate_result = execute_operation(operand1, operand2, op, error_flag);
        if (*error_flag) {
            return 0;
        }
        operand_stack[++operand_top] = intermediate_result;
    }

    *result = operand_stack[operand_top];
    return 1;
}


int get_operator_precedence(char operator_char) {
    if (operator_char == '+' || operator_char == '-') {
        return 1;
    } else if (operator_char == '*' || operator_char == '/') {
        return 2;
    }
    return 0;
}


int execute_operation(int operand1, int operand2, char operator_char, int *error_flag) {
    switch (operator_char) {
        case '+':
            return operand1 + operand2;
        case '-':
            return operand1 - operand2;
        case '*':
            return operand1 * operand2;
        case '/':
            if (operand2 == 0) {
                *error_flag = 1; 
                return 0;
            }
            return operand1 / operand2;
    }
}
