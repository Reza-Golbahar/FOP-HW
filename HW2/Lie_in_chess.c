#include <stdio.h>

int main(){
    unsigned long long int board; //we cannot use double type in if clause and pay attention that it has to be
    //unsigned so that we can apply for number up to (2^64 - 1)
    scanf("%llu", &board);
    
    //Variables for checking for two or more castles in the same column

    //Variables for checking for two or more castles in the same row

    int row1, row2, row3, row4, row5, row6, row7, row8;
    row1 = board % 256;
    board = board >> 8;
    row2 = board % 256;
    board = board >>8;
    row3 = board % 256;
    board = board >> 8;
    row4 = board % 256;
    board = board >>8;
    row5 = board % 256;
    board = board >> 8;
    row6 = board % 256;
    board = board >>8;
    row7 = board % 256;
    board = board >> 8;
    row8 = board % 256;
    board = board >>8;

    unsigned long long int column12 = row1 & (row2);
    unsigned long long int column34 = (row3) & (row4);
    unsigned long long int column56 = (row5) & (row6);
    unsigned long long int column78 = (row7) & (row8);

    unsigned long long int column12or = row1 | (row2);
    unsigned long long int column34or = (row3) | (row4);
    unsigned long long int column56or = (row5) | (row6);
    unsigned long long int column78or = (row7) | (row8);


    if (column12 || column34 || column56 || column78){
        printf("YES");
    }

    else if ((column12or &column34or) || (column12or & column56or) || (column12or & column78or)
    || (column34or & column56or) || (column34or & column78or) || (column56or & column78or)){
        printf("YES");
    }


    //Checking for two or more castles in the same row

    else if((row1 & (row1 << 1)) || (row1 & (row1 << 2)) || (row1 & (row1 << 3)) || 
    (row1 & (row1 << 4)) || (row1 & (row1 << 5)) || (row1 & (row1 << 6)) || 
    (row1 & (row1 << 7))){  
        printf("YES");
    }
    
    else if((row2 & (row2 << 1)) || (row2 & (row2 << 2)) || (row2 & (row2 << 3)) || 
    (row2 & (row2 << 4)) || (row2 & (row2 << 5)) || (row2 & (row2 << 6)) || 
    (row2 & (row2 << 7))){  
        printf("YES");
    }
    
    else if((row3 & (row3 << 1)) || (row3 & (row3 << 2)) || (row3 & (row3 << 3)) || 
    (row3 & (row3 << 4)) || (row3 & (row3 << 5)) || (row3 & (row3 << 6)) || 
    (row3 & (row3 << 7))){  
        printf("YES");
    }
    
    else if((row4 & (row4 << 1)) || (row4 & (row4 << 2)) || (row4 & (row4 << 3)) || 
    (row4 & (row4 << 4)) || (row4 & (row4 << 5)) || (row4 & (row4 << 6)) || 
    (row4 & (row4 << 7))){  
        printf("YES");
    }
    
    else if((row5 & (row5 << 1)) || (row5 & (row5 << 2)) || (row5 & (row5 << 3)) || 
    (row5 & (row5 << 4)) || (row5 & (row5 << 5)) || (row5 & (row5 << 6)) || 
    (row5 & (row5 << 7))){  
        printf("YES");
    }
    
    else if((row6 & (row6 << 1)) || (row6 & (row6 << 2)) || (row6 & (row6 << 3)) || 
    (row6 & (row6 << 4)) || (row6 & (row6 << 5)) || (row6 & (row6 << 6)) || 
    (row6 & (row6 << 7))){  
        printf("YES");
    }
    
    else if((row7 & (row7 << 1)) || (row7 & (row7 << 2)) || (row7 & (row7 << 3)) || 
    (row7 & (row7 << 4)) || (row7 & (row7 << 5)) || (row7 & (row7 << 6)) || 
    (row7 & (row7 << 7))){  
        printf("YES");
    }
    
    else if((row8 & (row8 << 1)) || (row8 & (row8 << 2)) || (row8 & (row8 << 3)) || 
    (row8 & (row8 << 4)) || (row8 & (row8 << 5)) || (row8 & (row8 << 6)) || 
    (row8 & (row8 << 7))){  
        printf("YES");
    }

    else{
        printf("NO");
    }
    return 0;

}