#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100100

int main() {
    char limit_char[500];
    int limit;
    
    char input[MAX_SIZE];
    fgets(limit_char, MAX_SIZE, stdin);
    sscanf(limit_char, "%d", &limit);
    fgets(input, MAX_SIZE, stdin);
    input[strcspn(input, "\n")] = 0;
    
    int len = strlen(input);
    int current_line_size = 0;
    char temp[MAX_SIZE];
    int temp_size = 0;
    
    for(int i = 0; i < len; i++) {
        //printf("|||");
        if (input[i] == '\\' && input[i+1]== 'n'){
            //printf("2");
            temp_size = 0;
            i++;
        }
        // if (temp_size ==limit && input[i]== '\\' && input[i+1] == 'n'){
        //     printf("3");
        //     temp_size = 0;
        //     i+=2;
        // }
        else if(input[i] != ' '){
            temp_size++;
            //printf("1");
        }
        else if(input[i] == ' ' || input[i] == '\\') {
            //printf("5");
            temp_size = 0;
        }
        if(temp_size > limit) {
            if (input[i] == '\\' && input[i+1] == 'n'){
                i+=2;
                temp_size = 0;
            }
            else{
                //printf("4");
                printf("can not be aligned\n");
                return 0;
            }
        }
    }
    
    temp_size = 0;
    
    // Process text
    for(int i = 0; i < len; i++) {
        if(input[i] == '\\' && input[i+1] == 'n') {
            if (temp_size == limit){
                temp_size = 0;
                printf("%s\n", temp);
            }
            if(temp_size > 0) {
                for(int j = 0; j < temp_size; j++)
                    printf("%c", temp[j]);
            }
            printf("\n");
            current_line_size = 0;
            temp_size = 0;
            i++;
        }
        else if(input[i] == ' ') {
            if(i > 0 && input[i-1] != ' ') {
                for(int j = 0; j < temp_size; j++)
                    printf("%c", temp[j]);
                current_line_size += temp_size;
                temp_size = 0;
            }
            // Print spaces and maintain current line size
            while(input[i] == ' ') {
                if(current_line_size >= limit) {
                    printf("\n");
                    current_line_size = 0;
                }
                printf(" ");
                current_line_size++;
                i++;
            }
            i--; // Adjust for the loop increment
        }
        else {
            if(current_line_size + temp_size >= limit) {
                printf("\n");
                current_line_size = 0;
            }
            temp[temp_size++] = input[i];
        }
    }
    
    if(temp_size > 0) {
        for(int j = 0; j < temp_size; j++)
            printf("%c", temp[j]);
    }
    printf("\n");
    
    return 0;
}