#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int handle_positive_bit(void* input_data, int bit_position, int* accumulated_num, int* bit_length);
int handle_negative_byte(void* input_data, int byte_position, int* accumulated_num, int* bit_length);
void add_char_to_output(char** output_array, int* output_length, int* accumulated_num, int* bit_length);
void finalize_output_array(char** output_array, int* output_length, int accumulated_num, int bit_length);

char* find_array(void* data, int* password) {
    char* output = (char*)malloc(sizeof(char));
    int accumulated_num = 0, bit_length = 0, output_length = 0, index = 0;

    while (*(password + index) != 0) {
        int current_value = *(password + index);

        if (current_value > 0) {
            handle_positive_bit(data, current_value, &accumulated_num, &bit_length);
        } else {
            handle_negative_byte(data, current_value, &accumulated_num, &bit_length);
        }

        if (bit_length >= 8) {
            add_char_to_output(&output, &output_length, &accumulated_num, &bit_length);
        }
        index++;
    }

    finalize_output_array(&output, &output_length, accumulated_num, bit_length);
    return output;
}

int handle_positive_bit(void* input_data, int bit_position, int* accumulated_num, int* bit_length) {
    unsigned char shifted_byte = *((unsigned char*)input_data + ((bit_position - 1) / 8)) >> (7 - ((bit_position - 1) % 8));
    *accumulated_num = (*accumulated_num << 1) + (shifted_byte % 2);
    (*bit_length)++;
    return *accumulated_num;
}

int handle_negative_byte(void* input_data, int byte_position, int* accumulated_num, int* bit_length) {
    byte_position = (-1) * byte_position;
    unsigned char selected_byte = *((unsigned char*)input_data + byte_position - 1);
    *accumulated_num = (*accumulated_num << 8) + selected_byte;
    *bit_length += 8;
    return *accumulated_num;
}

void add_char_to_output(char** output_array, int* output_length, int* accumulated_num, int* bit_length) {
    *output_array = (char*)realloc(*output_array, (*output_length + 1) * sizeof(char));
    *(*output_array + *output_length) = (unsigned char)(*accumulated_num >> (*bit_length - 8));
    *accumulated_num = *accumulated_num % (1 << (*bit_length - 8));
    *bit_length -= 8;
    (*output_length)++;
}

void finalize_output_array(char** output_array, int* output_length, int accumulated_num, int bit_length) {
    if (bit_length > 0) {
        accumulated_num = accumulated_num << (8 - bit_length);
        *output_array = (char*)realloc(*output_array, (*output_length + 1) * sizeof(char));
        *(*output_array + *output_length) = (unsigned char)accumulated_num;
        (*output_length)++;
    }
    *output_array = (char*)realloc(*output_array, (*output_length + 1) * sizeof(char));
    *(*output_array + *output_length) = '\0';
}
