#include <stdio.h>

int row, column;
int column_hints[11][6]; //column_hints[i][0] = number of hints in each column
int row_hints[11][6]; //row_hints[i][0] = number of hints in each row
int board[11][11];

int fill_row(int current_row);
void give_next_row_hints_index(int current_row, int row_hints_index[5], int row_hints_count);
void clear_row(int current_row);
void modify_board(int current_row, int row_hints_index[5], int row_hints_count);
int check_columns(int current_row);


//remember row_hints and column_hints[i][0] = number of hints in each row
int fill_row(int current_row){
    if (current_row==row)
        return 1;
    int row_hints_count = row_hints[current_row][0];
    int row_hints_index[5];
    row_hints_index[0]=0;
    for (int i=1;i<row_hints_count;i++)
        row_hints_index[i] = row_hints_index[i-1]+row_hints[current_row][i]+1;
    

    modify_board(current_row, row_hints_index, row_hints_count);
    int check = check_columns(current_row);
    if (check==1){
        if (fill_row(current_row+1)==1)
            return 1;
    }
    clear_row(current_row);
    int current_row_blank_spaces = column;
    for (int i=0;i<row_hints_count;i++)
        current_row_blank_spaces -= row_hints[current_row][i+1]; //gives us the blank spaces in that row
    
    while ((row_hints_index[0]!=(current_row_blank_spaces-row_hints_count+1))){
        give_next_row_hints_index(current_row, row_hints_index, row_hints_count);
        if (current_row==0)
            clear_row(0);
        modify_board(current_row, row_hints_index, row_hints_count);
        int check = check_columns(current_row);
        if (check==-1)
            clear_row(current_row);
        if (check==1){
            if (fill_row(current_row+1)==1)
                return 1;
            clear_row(current_row);
        }
    }
    clear_row(current_row);
    return -1;
}

void give_next_row_hints_index(int current_row, int row_hints_index[5], int row_hints_count){
    int limit = column - row_hints[current_row][row_hints_count];
    for (int i=row_hints_count-1;i>=0;i--){
        if (row_hints_index[i]<limit){
            row_hints_index[i]++;
            for (int j=i+1;j<row_hints_count;j++)
                row_hints_index[j]=row_hints_index[j-1]+row_hints[current_row][j]+1;
            break;
        }
        limit -= row_hints[current_row][i];
    }}


void clear_row(int current_row){
        for (int i=0;i<column;i++)
            board[current_row][i]=0;}


void modify_board(int current_row, int row_hints_index[5], int row_hints_count){
        for (int i=0;i<row_hints_count;i++){
            for (int j=0;j<row_hints[current_row][i+1];j++)
                board[current_row][row_hints_index[i]+j]=1;}
    // printf("\n");
    // for (int j=0;j<=current_row;j++){
    // for (int i=0;i<row;i++){
    //     printf("%d ", board[j][i]);
    // }
    // printf("\n");}
    // printf("\n");
    }


int check_columns(int current_row){
    //number different with the hint
    for (int j=0;j<column;j++){
        int current_num = 0;
        int num_count=0;
        int last0_index=0;
        for (int i=0;i<=current_row;i++){
            if (board[i][j]==1)
                current_num++;
            else if(current_num>0){ //&&board[i][j]==0 (always true)
                if(column_hints[j][num_count+1]<current_num){
                    return -1;}
                num_count++;
                current_num = 0;
                last0_index = i;//used in 'no space left for the remaining numbers'
            }
            if (i==current_row && column_hints[j][num_count+1]<current_num)
                return -1;
    }
    //no space left for the remaining numbers
    if (num_count<column_hints[current_row][0]){
        int limit = row;
        int column_num_left = column_hints[j][0] - num_count;
        limit = limit -column_num_left+1;
        for (int i=num_count;i<column_hints[j][0];i++)
            limit -= column_hints[j][i+1];
        if (last0_index>limit)
            return -1;
}
        }
        return 1;
    }


int main() {
    scanf("%d %d", &row, &column);
    
    for (int i=0;i<row;i++){
        scanf("%d", &row_hints[i][0]);
        for (int j=0;j<row_hints[i][0];j++)
            scanf("%d", &row_hints[i][j+1]);
    }
    for (int i=0;i<column;i++){
        scanf("%d", &column_hints[i][0]);
        for (int j=0;j<column_hints[i][0];j++)
            scanf("%d", &column_hints[i][j+1]);
    }


    for (int i=0;i<11;i++){
        for (int j=0;j<11;j++)
            board[i][j]=0;
    }
    int nonogram_completed =  fill_row(0);
    //print the board
    if (nonogram_completed==1){
        for (int i=0;i<row;i++){
            for (int j=0;j<column;j++){
                if (board[i][j]==0)
                    printf("  ");
                else
                    printf("EE");
            }
            printf("\n");
        }
    }
    else{
        printf("Not Found");
    }
    return 0;
}