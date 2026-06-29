#include <stdio.h>
#include <string.h>

void trim_string(char* str) {
    int start = 0, end = strlen(str) - 1;
    while (str[start] && (str[start] == ' ' || str[start] == '\t')) 
        start++;
    
    while (end >= start && (str[end] == ' ' || str[end] == '\t' || str[end] == '\n')) 
        end--;
    
    if (start > 0) {
        int i;
        for (i = 0; i <= end - start; i++)
            str[i] = str[i + start];
        str[i] = '\0';
    } else {
        str[end + 1] = '\0';
    }
}


int isalpha_custom(char c) {
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

int isupper_custom(char c) {
    return (c >= 'A' && c <= 'Z');
}

char toupper_custom(char c) {
    return (c >= 'a' && c <= 'z') ? (c - 32) : c;
}

char tolower_custom(char c) {
    return (c >= 'A' && c <= 'Z') ? (c + 32) : c;
}

char shiftChar(char c, int amount) {
    if (!isalpha_custom(c)) return c;
    char base = isupper_custom(c) ? 'A' : 'a';
    int shift = amount % 26;
    if (shift < 0) shift += 26;
    return base + ((c - base + shift) % 26);
}

int countSubstring(char* str, char* sub) {
    int count = 0;
    char* tmp = str;
    while ((tmp = strstr(tmp, sub)) != NULL) {
        count++;
        tmp+=strlen(sub);
    }
    return count;
}

int main() {
    int text_cursor = 0;
    char output[30000];
    char text[30000];
    char command[110];

    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = 0;
    trim_string(text);
    strcpy(output, text);

    while (1) {
        scanf("%s", command);
        trim_string(command);
        if (strcmp(command, "&&") == 0) break;

        if (strcmp(command, "move") == 0) {
            long long int number;
            scanf("%lld", &number);
            if (text_cursor + number < 0 || text_cursor + number >= strlen(output)) {
                printf("Not enough characters.\n");
                continue;
            }
            text_cursor += number;
        }
        
        else if (strcmp(command, "position") == 0) {
            printf("%d\n", text_cursor);
        }
        
        else if (strcmp(command, "shift") == 0) {
            long long int number, amount;
            scanf("%lld %lld", &number, &amount);
            if (text_cursor + number >= strlen(output) || text_cursor + number <0) {
                printf("Not enough characters.\n");
                continue;
            }
            if (number>0){
                for (int i = 0; i < number; i++) {
                    if (isalpha_custom(output[text_cursor + i])) {
                        output[text_cursor + i] = shiftChar(output[text_cursor + i], amount);
                    }
                }
            }
            else{
                for (int i = 0; i > number; i--) {
                    if (isalpha_custom(output[text_cursor + i])) {
                        output[text_cursor + i] = shiftChar(output[text_cursor + i], amount);
                    }
                }
            }
            text_cursor += number;
        }
        
        else if (strcmp(command, "upper") == 0) {
            long long int number;
            scanf("%lld", &number);
            if (text_cursor + number >= strlen(output) || text_cursor + number<0) {
                printf("Not enough characters.\n");
                continue;
            }
            if (number>0){
                for (int i = 0; i < number; i++) {
                    output[text_cursor + i] = toupper_custom(output[text_cursor + i]);
                }
            }
            else{
                for (int i = 0; i > number; i--) {
                    output[text_cursor + i] = toupper_custom(output[text_cursor + i]);    
                }
            }   
            text_cursor += number;
        }
        
        else if (strcmp(command, "lower") == 0) {
            long long int number;
            scanf("%lld", &number);
            if (text_cursor + number >= strlen(output) || text_cursor + number <0) {
                printf("Not enough characters.\n");
                continue;
            }
            if (number>0){
                for (int i = 0; i < number; i++) {
                    output[text_cursor + i] = tolower_custom(output[text_cursor + i]);
                }
            }
            else{
                for (int i = 0; i > number; i--) {
                    output[text_cursor + i] = tolower_custom(output[text_cursor + i]);                
                }
            }
            text_cursor += number;
        }
        
        else if (strcmp(command, "count") == 0) {
            char substr[100];
            scanf(" %[^\n]", substr);
            printf("%d\n", countSubstring(output, substr));
        }
        
        else if (strcmp(command, "replace") == 0) {
            char word1[100], word2[100];
            scanf(" %s %s", word1, word2);
            trim_string(word1);
            trim_string(word2);
            char temp[10000];
            char *pos = output;
            char *found;
            int len1 = strlen(word1);
            
            while ((found = strstr(pos, word1)) != NULL) {
                strncpy(temp, output, found - output);
                temp[found - output] = '\0';
                strcat(temp, word2);
                strcat(temp, found + len1);
                strcpy(output, temp);
                pos = found + strlen(word2);
            }
            text_cursor = 0;
        }
        
        else if (strcmp(command, "translate") == 0) {
            char lang[10];
            scanf("%s", lang);
            if (strcmp(lang, "Hindi") == 0) {
                for (int i = 0; output[i]; i++) {
                    if (output[i] == 't') output[i] = 'd';
                    else if (output[i] == 'T') output[i] = 'D';
                }
            }
            else if (strcmp(lang, "French") == 0) {
                for (int i = 0; output[i]; i++) {
                    if (output[i] == 'r') output[i] = 'q';
                    else if (output[i] == 'R') output[i] = 'Q';
                }
            }
        }
    }
    
    printf("%s", output);
    return 0;
}