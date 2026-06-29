#include <stdio.h>
#define MAX_SIZE 100

int main(){
    int row, column;
    int board[MAX_SIZE][MAX_SIZE]; //left:row right:column
    scanf("%d %d", &row, &column);
    for (int i=0;i<row;i++){
        for (int j=0;j<column;j++)
            scanf("%d", &board[i][j]);}
    
    int query;
    scanf("%d", &query);
    int queries[400+1];
    for (int i=0;i<4*query;i+=4){
        int x1, x2, y1, y2;
        scanf("%d%d%d%d", &x1, &y1, &x2, &y2);
        queries[i+1] = x1;
        queries[i+2] = y1;
        queries[i+3] = x2;
        queries[i+4] = y2;
    }

    for (int i1=0;i1<4*query;i1+=4){
        int Checkarray[10000+1]; //1-based
            for (int i2=0;i2<10002;i2++)
                Checkarray[i2] = 0;
        int DifferentEntryCount = 0;   
        //DifferentEntries[0] = board[queries[1]][queries[2]]; //The First Entry
        for (int i = queries[i1+1]; i <= queries[i1+3]; i++) {
            for (int j = queries[i1+2]; j <= queries[i1+4]; j++) {
                if (Checkarray[board[i-1][j-1]] != 1){
                    Checkarray[board[i-1][j-1]] = 1;
                    DifferentEntryCount += 1;}}}

        printf("%d ", DifferentEntryCount);
}}