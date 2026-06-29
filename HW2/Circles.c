#include <stdio.h>

int main(){
    int x1, y1, r1;
    int x2, y2, r2;

    scanf("%d %d %d %d %d %d", &x1, &y1, &r1, &x2, &y2, &r2);

    int deltax = (x2 - x1) * (x2 - x1);
    int deltay = (y2 - y1) * (y2 - y1);
    int center_displacement = (deltax + deltay); //we use double data type for storing high-precision numbers    

    int rsum = (r1 + r2)*(r1 + r2); 
    int rdiff = (r1 - r2)*(r1 - r2);

    if (rsum<center_displacement){ //motakharej
        printf("0");}
    else if(rsum==center_displacement){ //momase_kharej
        printf("1");}
    else if (rsum>center_displacement && rdiff<center_displacement){ //motaghatee
        printf("2");
    }
    else if (rdiff==center_displacement){
        printf("1");
    }
    else {
        printf("0");
    }
    return 0;
}