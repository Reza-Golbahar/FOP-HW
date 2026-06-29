#include <stdio.h>

int main() {
    int lines;
    scanf("%d", &lines);
    for (int i=1;i<=lines;i++){
        for (int i2=1;i2<(lines-i+1);i2++)
            printf(" ");
        
        for (int j=1;j<=i;j++)
            printf("%d ", j);
        printf("\n");
    }
    
    for(int i=lines-1;i>0;i--){
        for(int i2=1;i2<(lines-i+1);i2++)
            printf(" ");

        for (int j=1;j<=i;j++)
            printf("%d ", j);
        printf("\n");    
    }
    return 0;
}