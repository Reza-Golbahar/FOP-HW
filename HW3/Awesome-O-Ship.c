#include <stdio.h>
#define MAX_SIZE 100
int main() {
    int x, y; //x:board width y:board length
    int InitialBoats = 0;
    scanf("%d%d", &x, &y);
    int board[MAX_SIZE][MAX_SIZE]; //left: x, right: y

    int BoatsLeft = 0;
    for (int i=0;i<x;i++){
        for(int j=0;j<y;j++){
            scanf("%d", &board[i][j]);
            if (board[i][j]==1){
                BoatsLeft +=1;
                InitialBoats +=1;}
        }
    }

    int shotcount;
    scanf("%d", &shotcount);
    int shotx; int shoty;    //Shotsx:x coordinate of each shot ,Shotsy:y coordinate of each shot
    for (int ShotsMade=0;ShotsMade<shotcount;){
        
        scanf("%d %d", &shotx, &shoty);
        if (shotx>x-1 || shoty>y-1)
            printf("Out Of Board");
        
        else if (board[shotx][shoty]==1){
                ShotsMade +=1;
                BoatsLeft -=1;
                board[shotx][shoty] = 2; //for identifying duplicate shots("Wrong Place")
                printf("Hit");}
        else{
            if (board[shotx][shoty]==2)
                printf("Wrong Place");
                
            else{
                ShotsMade +=1;
                board[shotx][shoty] = 2;
                printf("Sea");}}

        printf(", %d of %d bombs have been used.\n", ShotsMade, shotcount);
        if (!BoatsLeft){
            printf("You Won!");
            break;}
    }


    if (BoatsLeft)
        printf("You Lost!, %d of %d boats still remaining.", BoatsLeft, InitialBoats);
    return 0;
}