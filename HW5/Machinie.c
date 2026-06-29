#include<stdio.h>
#include <stdlib.h>

int x;
long long y;
float z;
int number_int;
long long number_longlong;
float number_float;

void load(int type){
    switch(type){
        case 1:
            x = number_int;
            break;
        case 2:
            y = number_longlong;
            break;
        case 4:
            z = number_float;
            break;
    }
}

void add(int type){
    switch(type){
        case 1:
            x+=number_int;
            break;
        case 2:
            y+=number_longlong;
            break;
        case 4:
            z+=number_float;
            break;
    }
}

void print(int type){
    switch(type){
        case 1:
            printf("%d\n", x);
            break;
        case 2:
            printf("%lld\n", y);
            break;
        case 4:
            printf("%.3f\n", z);
            break;
    }
}

int main(){
    while (1){
        char commandAndType;
        scanf(" %c", &commandAndType);
        if(commandAndType=='!')
            break;
        int type = (int)commandAndType %16;
        int command = ((int)commandAndType/16)%16;
        char *number;
        if (command==5){
            print(type);
            continue;}
        
        switch(type){
        case 2: //long long
            number = (char *)malloc(8*sizeof(char ));
            for (int i=0;i<8;i++)
                scanf("%c", number+i); //char Type[8]
            number_longlong = *((long long int*)number);
            break;
        case 1: //int
            number = (char *)malloc(4*sizeof(char ));
            for (int i=0;i<4;i++)
                scanf(" %c", number+i); //char Type[4]
            number_int = *((int*)number);
            break;
        case 4: //float
            number = (char *)malloc(4*sizeof(char ));
            for (int i=0;i<4;i++)
                scanf(" %c", number+i);  
            number_float = *((float*)number);
            break;
        }
        if (command==3)
            load(type);
        else if (command==4)
            add(type);

    }
    return 0;
}