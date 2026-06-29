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

unsigned char hex_char_to_int(char hex_char) {
    if (hex_char >= '0' && hex_char <= '9') {
        return hex_char - '0';  // For '0' to '9'
    }
    if (hex_char >= 'a' && hex_char <= 'f') {
        return hex_char - 'a' + 10;  // For 'a' to 'f'
    }
    if (hex_char >= 'A' && hex_char <= 'F') {
        return hex_char - 'A' + 10;  // For 'A' to 'F'
    }
    return 0;
}

int main() {
    char inputs[100][10000];
    char command_type[100];
    char keys[100][100];
    int which_input = 0;

    while (1) {
        char input1[1000];
        char *command, *key;
        
        fgets(input1, sizeof(input1), stdin);
        input1[strcspn(input1, "\n")] = 0;
        
        trim_string(input1);
        if (strcmp(input1, "exit") == 0)
            break;
        
        command = strtok(input1, " ");
        key = NULL;        
        if (command != NULL) {
            char *token;
            while ((token = strtok(NULL, " ")) != NULL) {
                key = token;
            }
        }
        
        if (key != NULL) {
            strcpy(keys[which_input], key);

            char message[10000];
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = 0;
            trim_string(message);
            strcpy(inputs[which_input], message);

            if (strcmp(command, "encrypt") == 0)
                command_type[which_input] = 'e';
            else
                command_type[which_input] = 'd';
            
            which_input++;
        }
    }

    for (int which_output = 0; which_output < which_input; which_output++) {
        char message[10000];
        char key[100];
        strcpy(message, inputs[which_output]);
        strcpy(key, keys[which_output]);

        int size_msg = strlen(message);
        int size = strlen(key);

        unsigned long long int sum_ascii = 0;
        char output[10000];
        if (command_type[which_output] == 'e') {
            for (int i = 0; i < size_msg; i += size) {
                for (int j = 0; j < size; j++) {
                    if (i + j == size_msg)
                        break;
                    char a1 = (char)message[i + j];
                    sum_ascii += a1;
                    char a2 = (char)key[j];
                    printf("%02x", (int)a1 ^ a2); // %02x for 2 padding zeros
                }
            }
            sum_ascii %= 65536;
            int sum_ascii_left_byte = sum_ascii % 256;
            sum_ascii /= 256;
            int sum_ascii_right_byte = sum_ascii;
            printf("%02x%02x", sum_ascii_left_byte, sum_ascii_right_byte); // %02x for 2 padding zeros
        } else {
            char decrypted_text[10000];
            for (int i = 0; i < size_msg - 4; i += 2) {
                char hex1 = message[i];
                char hex2 = message[i + 1];
                unsigned char byte = (hex_char_to_int(hex1) << 4) | hex_char_to_int(hex2);
                char decrypted_char = byte ^ key[(i / 2) % size];
                sum_ascii += (int)decrypted_char;
                decrypted_text[i / 2] = decrypted_char;
            }

            char hex1 = message[size_msg - 2];
            char hex2 = message[size_msg - 1];
            int checking_key;
            unsigned char left_byte = (hex_char_to_int(hex1) << 4) | hex_char_to_int(hex2);
            checking_key = left_byte * 256;
            hex1 = message[size_msg - 4];
            hex2 = message[size_msg - 3];
            unsigned char right_byte = (hex_char_to_int(hex1) << 4) | hex_char_to_int(hex2);
            checking_key += right_byte;

            if ((sum_ascii % 65536) == checking_key) {
                for (int k = 0; k < (size_msg - 4) / 2; k++)
                    printf("%c", decrypted_text[k]);
            } else
                printf("Invalid key!");
        }

        printf("\n");
    }

    return 0;
}
