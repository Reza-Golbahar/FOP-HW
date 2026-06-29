#include <stdio.h>
#include <stdlib.h>

long long int **matrix;
int row;

void create_matrix(long long int current_row) {
    matrix = (long long int **)realloc(matrix, current_row * sizeof(long long int *));    
    for (int i=0;i<current_row-1;i++)
        *(matrix+i) = (long long int *)realloc(*(matrix+i), current_row*sizeof(long long int));
    *(matrix + current_row - 1) = (long long int *)malloc(current_row * sizeof(long long int));    
    for (long long int i = 0; i < current_row - 1; i++) {
        scanf("%lld", (*(matrix + i)+current_row - 1));
    }
    for (long long int i = 0; i < current_row; i++) {
        scanf("%lld", *(matrix+current_row-1)+i);
    }
}

int main() {
    scanf("%d", &row);    
    matrix = (long long int **)malloc(0 * sizeof(long long int *));
    
    for (int i = 1; i <= row; i++) {
        create_matrix(i);
    }

    for (int z = 0; z < row; z++) {
        for (int i = 0; i <= z; i++) {
            for (int j = 0; j <= z; j++) {
                printf("%lld ", *(*(matrix + i) + j));
            }
            printf("\n");
        }
        printf("----\n");
    }
    // Free the memory for each row
    for (int i = 0; i < row; i++) {
        free(*(matrix + i));
    }
    free(matrix);

    return 0;
}
