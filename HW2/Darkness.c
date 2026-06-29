#include <stdio.h>

int main() {
    int x, y;
    int base_x, base_y, base_o;
    scanf("%d %d %d", &base_x, &base_y, &base_o);
    
    switch(base_x){        
        case 8:
            scanf("%o", &x);
            break;
        case 10:   
            scanf("%d", &x);
            break;
        case 16:
            scanf("%x", &x);
            break;}
        
    switch(base_y){
        case 8:
            scanf("%o", &y);
            break;
        case 10:
            scanf("%d", &y);
            break;
        case 16:
            scanf("%x", &y);
            break;
    }

    
    

    switch(base_o){
        case 8:
            printf("%o", x+y);
            break;
        case 10:
            printf("%d", x+y);
            break;
        case 16:
            printf("%x", x+y);
            break;    
    }
    return 0;
}
    
