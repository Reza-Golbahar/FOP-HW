#include <stdio.h>
#include <stdlib.h>

long long int **board;
long long int row_count;

void add() {
    long long int row;
    scanf("%lld", &row);
    if (row<1 || row>row_count + 1) {
        printf("Invalid row number\n");
        return;
    }    
    //board = realloc(board, (row_count + 1) * sizeof(long long int *));
    //*(board+row_count) = (long long int *)malloc((row_count) * sizeof(long long int));
        
    for (int i = row_count; i > row - 1; i--) {
        for (int j=0;j<i;j++)
            *(*(board+i)+j) = *(*(board+i-1)+j); //board[i][j] = board[i-1][j]
    }
    for (int i = 0; i < row; i++)
        scanf("%lld", *(board + row -1)+i); //&board[row-1][i]
    
    for (int i=row;i<=row_count;i++)
        scanf("%lld", *(board+i)+i); //&board[i][i]
    row_count++;
}

void delete() {
    long long int row;
    scanf("%lld", &row);
    if (row < 1 || row > row_count) {
        printf("Invalid row number\n");
        return;
    }

    for (int i = row - 1; i < row_count - 1; i++) {
        for (int j=0;j<=i;j++)
            *(*(board+i)+j) = *(*(board+i+1)+j);
    }
    //free(*(board+row_count - 1)); // free the memory of the row to be deleted
    row_count--;
    //board = realloc(board, row_count * sizeof(long long int *));
}

int main() {
    scanf("%lld", &row_count);
    board = (long long int **)malloc(300 * row_count * sizeof(long long int *));
    
    for (int i = 0; i < 300; i++) {
        *(board+i) = (long long int *)malloc((i+1) * sizeof(long long int));
        for (int j = 0; j <= i; j++) {
            scanf("%lld", *(board+i)+j); //&board[i][j]
        }
    }

    while (1) {
        char command;
        scanf(" %c", &command); // Don't forget the whitespace before %c
        if (command == 'a') {
            add();
        } else if (command == 'd') {
            delete();
        } else if (command == '#') {
            break;
        }
    }
    for (int i = 0; i < row_count; i++) {
        for (int j = 0; j <= i; j++) {
            printf("%lld ", *(*(board+i)+j));
        }
        printf("\n");
    }


    for (int i = 0; i < row_count; i++) {
        free(*(board+i));
    }
    free(board);
    return 0;
}
