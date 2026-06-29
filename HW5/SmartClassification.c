#include <stdio.h>
#include <stdlib.h>

void* allocate_array(int dimensions[], int current_dim, int total_dims) {
    if (current_dim == total_dims - 1) {
        return malloc(dimensions[current_dim] * sizeof(int));
    } else {
        void** next_dimension = malloc(dimensions[current_dim] * sizeof(void*));
        for (int i = 0; i < dimensions[current_dim]; i++) {
            next_dimension[i] = allocate_array(dimensions, current_dim + 1, total_dims);
        }
        return next_dimension;
    }
}

void input_array(void* array, int dimensions[], int indices[], int current_dim, int total_dims) {
    if (current_dim == total_dims - 1) {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            scanf("%d", (int*)array + i);
        }
    } else {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            indices[current_dim] = i;
            input_array(((void**)array)[i], dimensions, indices, current_dim + 1, total_dims);
        }
    }
}

void print_array(void* array, int dimensions[], int indices[], int current_dim, int total_dims) {
    if (current_dim == total_dims - 1) {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            printf("(");
            for (int j = 0; j < total_dims - 1; j++) {
                printf("%d", indices[j] + 1);
                printf(",");
            }
            printf("%d): %d\n", i + 1, ((int*)array)[i]);
        }
    } else {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            indices[current_dim] = i;
            print_array(((void**)array)[i], dimensions, indices, current_dim + 1, total_dims);
        }
    }
}

void free_array(void* array, int dimensions[], int current_dim, int total_dims) {
    if (current_dim == total_dims - 1) {
        free(array);
    } else {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            free_array(((void**)array)[i], dimensions, current_dim + 1, total_dims);
        }
        free(array);
    }
}

void swap_first_and_second_dimensions(int dimensions[], int dimension_count) {
    if (dimension_count >= 2) {
        int temp = dimensions[0];
        dimensions[0] = dimensions[1];
        dimensions[1] = temp;
    }
}

void get_numbers(void* matrix, int dimensions[], int dimensions_count, int* matrix_numbers, int current_dim, int *index) {
    if (current_dim == dimensions_count - 1) {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            matrix_numbers[*index] = *((int*)matrix + i);
            (*index)++;
        }
    } else {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            get_numbers(((void**)matrix)[i], dimensions, dimensions_count, matrix_numbers, current_dim + 1, index);
        }
    }
}

void put_numbers(void* matrix, int dimensions[], int dimensions_count, int* matrix_numbers, int current_dim, int *index) {
    if (current_dim == dimensions_count - 1) {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            *((int*)matrix + i) = matrix_numbers[*index];
            (*index)++;
        }
    } else {
        for (int i = 0; i < dimensions[current_dim]; i++) {
            put_numbers(((void**)matrix)[i], dimensions, dimensions_count, matrix_numbers, current_dim + 1, index);
        }
    }
}

int main() {
    int dimension_count;
    scanf("%d", &dimension_count);
    int dimensions[10];
    for (int i = 0; i < dimension_count; i++) {
        scanf("%d", &dimensions[i]);
    }
    int total_elements = 1;
    for (int i = 0; i < dimension_count; i++) {
        total_elements *= dimensions[i];
    }
    int* matrix1_numbers = (int*)malloc(total_elements * sizeof(int));
    int* matrix2_numbers = (int*)malloc(total_elements * sizeof(int));
    int* result = (int*)malloc(total_elements * sizeof(int));
    void* matrix1 = allocate_array(dimensions, 0, dimension_count);
    void* matrix2 = allocate_array(dimensions, 0, dimension_count);

    int indices[dimension_count];

    input_array(matrix1, dimensions, indices, 0, dimension_count);
    input_array(matrix2, dimensions, indices, 0, dimension_count);

    int question_count;
    scanf("%d", &question_count);
    for (int i = 0; i < question_count; i++) {
        char command;
        scanf(" %c", &command);
        switch (command) {
            case 'T': // Swap dimensions and reallocate
                if (dimension_count > 1) {
                    int index = 0;
                    get_numbers(matrix1, dimensions, dimension_count, matrix1_numbers, 0, &index);
                    index = 0;
                    get_numbers(matrix2, dimensions, dimension_count, matrix2_numbers, 0, &index);

                    swap_first_and_second_dimensions(dimensions, dimension_count);

                    matrix1 = allocate_array(dimensions, 0, dimension_count);
                    matrix2 = allocate_array(dimensions, 0, dimension_count);

                    index = 0;
                    put_numbers(matrix1, dimensions, dimension_count, matrix1_numbers, 0, &index);
                    index = 0;
                    put_numbers(matrix2, dimensions, dimension_count, matrix2_numbers, 0, &index);
                }
                break;
            case 'R': {
                int index = 0;
                get_numbers(matrix1, dimensions, dimension_count, matrix1_numbers, 0, &index);
                index = 0;
                get_numbers(matrix2, dimensions, dimension_count, matrix2_numbers, 0, &index);

                scanf("%d", &dimension_count);
                for (int j = 0; j < dimension_count; j++) {
                    scanf("%d", &dimensions[j]);
                }

                matrix1 = allocate_array(dimensions, 0, dimension_count);
                matrix2 = allocate_array(dimensions, 0, dimension_count);

                index = 0;
                put_numbers(matrix1, dimensions, dimension_count, matrix1_numbers, 0, &index);
                index = 0;
                put_numbers(matrix2, dimensions, dimension_count, matrix2_numbers, 0, &index);
                break;
            }
            case 'L': {
                int which_matrix;
                scanf("%d", &which_matrix);     
                int a1, a2;
                scanf("%d %d", &a1, &a2);
                a1 %= 100; a2 %= 100;

                int index = 0;

                get_numbers(matrix1, dimensions, dimension_count, matrix1_numbers, 0, &index);
                index = 0;
                get_numbers(matrix2, dimensions, dimension_count, matrix2_numbers, 0, &index);

                int iterations = 1;
                for (int i = 0; i < dimension_count; i++) {
                    iterations *= dimensions[i];
                }
                for (int i = 0; i < iterations; i++) {
                    result[i] = (a1 * matrix1_numbers[i] + a2 * matrix2_numbers[i]) % 100;
                }

                index = 0;
                if (which_matrix == 1) {
                    matrix1 = allocate_array(dimensions, 0, dimension_count);
                    put_numbers(matrix1, dimensions, dimension_count, result, 0, &index);
                } else {
                    matrix2 = allocate_array(dimensions, 0, dimension_count);
                    put_numbers(matrix2, dimensions, dimension_count, result, 0, &index);
                }
                break;
            }
        }
    }
    printf("Matrix 1:\n");
    print_array(matrix1, dimensions, indices, 0, dimension_count);
    printf("Matrix 2:\n");
    print_array(matrix2, dimensions, indices, 0, dimension_count);

    free_array(matrix1, dimensions, 0, dimension_count);
    free_array(matrix2, dimensions, 0, dimension_count);

    free(matrix1_numbers);
    free(matrix2_numbers);
    free(result);

    return 0;
}