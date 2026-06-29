#include <stdio.h>
#include<string.h>

int row, column;

char give_symbol(char color[], char character[]){
    int output = 0;
    if (strcmp(character, "king")==0)
        output = 107;//k
    else if(strcmp(character, "queen")==0)
        output = 113;//q
    else if(strcmp(character, "rook")==0)
        output = 114;//r
    else if(strcmp(character, "bishop")==0)
        output = 98;//b
    else if(strcmp(character, "knight")==0)
        output = 110;//n
    else if(strcmp(character, "pawn")==0)
        output = 112;//p
    else if(strcmp(character, "cannon")==0)
        output = 99;//c
    else if(strcmp(character, "chariot")==0)
        output = 104;//h
    else if(strcmp(character, "sorcerer")==0)
        output = 115;//s
    else if(strcmp(character, "dragon")==0)
        output = 100;//d
    else if(strcmp(character, "ninja")==0)
        output = 105;//i
    else if(strcmp(character, "warrior")==0)
        output = 119;//w
    else if(strcmp(character, "mage")==0)
        output = 109;//m
    else if(strcmp(character, "golem")==0)
        output = 103;//g
    else
        return 0;
    if (strcmp(color, "black")==0)
        return (char)(output -32);
    return (char)output;
}

int main(){
    scanf("%d %d", &row, &column);
    char board[100][100];
    for (int i=0;i<row;i++)
        for (int j=0;j<column;j++)
            board[i][j] = '.';


    int primary_command, secondary_commands;
    char on_board_character[50];
    scanf("%d", &primary_command);
    for (int i=0;i<primary_command;i++){
        char color[10], character[20];
        int character_row, character_column;
        scanf("%s %s is at column %d row %d", color, character, &character_column, &character_row);
        char symbol =  give_symbol(color, character);
        if (symbol!='0'){
            on_board_character[i] = symbol;
            board[character_row - 1][character_column - 1] = symbol;
        }
    }

    scanf("%d", &secondary_commands);
    for (int z=0;z<secondary_commands;z++){
        char color[10];
        char character[20];
        int character_column, character_row;
        scanf("%s %s to column %d row %d", color, character, &character_column, &character_row);
        char symbol = give_symbol(color, character);
        if (symbol=='0')
            continue;
        int is_on_board = 0;
        for (int i=0;i<row;i++){
            for (int j=0;j<column;j++){
                if (board[i][j] == symbol){
                    board[i][j]='.';
                    is_on_board = 1;
                }
            }
        }
        if (is_on_board==0)
            continue;
        // if (character_column>column || character_row>row){
        //     for (int k=0;k<primary_command;k++){ //eliminating the chracter
        //         if ((symbol == on_board_character[k]))
        //             on_board_character[k] = 0;
        // }    
        //     continue;
        // }
        board[character_row-1][character_column-1] = symbol;
    }
                
    for (int i=0;i<row;i++){
        for (int j=0;j<column;j++)
            printf("%c ", board[i][j]);
        printf("\n");
    }
    
    return 0;
}