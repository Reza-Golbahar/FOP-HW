#include <stdio.h>

int main() {
    int equation;
    scanf("%d", &equation);
    int char_number;
    if (equation >= 100000){
            char_number = 6;
    }
    else if (equation >= 10000){
        char_number = 5;
    }
    else{
        char_number = 4;
    }


    int a, b, c;
    switch (char_number){
        case 4: 
        //a+a=aa
        a = equation / 1000;
        b = (equation / 100) - 10*a ;
        c = equation - 1000 * a - 100 *b; 
        if (a+b==c && (a>0 && b>0 && c>=10)){ //Checking for trailing zeros(i.e. c=02)
            printf("%d+%d=%d", a, b, c);}
        else{
            printf("No Equation Found");
        
        }
        break;



        case 5:
        //First form of equation a+aa=aa
        a = equation /10000;
        b = (equation / 100) - 100*a;
        c = equation - 10000*a - 100*b;
        if (a+b==c && (a>0 && b>=10 && c>=10)){ //Checking for trailing zeros(i.e. c=02)
            printf("%d+%d=%d", a, b, c);}
        else{
            //Second form of equation aa+a=aa
            a = equation / 1000;
            b = (equation / 100) - 10*a;
            c = equation - 1000*a - 100*b;
            if (a+b==c && (a>=10 && b>0 & c>=10)){ //Checking for trailing zeros(i.e. c=02)
                printf("%d+%d=%d", a, b, c);}
            else{
                printf("No Equation Found");
            }
        }
        break;
        
        case 6:
        //First form of equation aa+aa=aa
        a = equation/10000;
        b = (equation/100) - 100*a;
        c = equation - 100*b - 10000*a;
        if (a+b==c && (a>=10 && b>=10 && c>=10)){ //Checking for trailing zeros(i.e. c=02)
            printf("%d+%d=%d", a, b, c);}
        else{
            //Second form of equation a+aa=aaa
            a = equation / 100000;
            b = equation / 1000 - 100*a;
            c = equation - 1000*b - 100000*a;
            if (a+b==c && (a>0 && b>=10 && c>=100)){ //Checking for trailing zeros(i.e. c=02)
            printf("%d+%d=%d", a, b, c);} 
            else{
                //Third form of equation aa+a=aaa
                a = equation / 10000;
                b = equation / 1000 - 10*a;
                c = equation - b*1000 - a*10000;
                if (a+b==c && (a>=10 && b>0 && c>=100)){ //Checking for trailing zeros(i.e. c=02)
                    printf("%d+%d=%d", a, b, c);}
                else{
                    printf("No Equation Found");
                }
            }
        }
        break;
        }
    
    
    return 0;
}