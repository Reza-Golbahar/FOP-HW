#include <stdio.h>

int main() {
    unsigned long long int FirstForm, LastForm;
    unsigned long long int m1, m2, m3;
    scanf("%llu %llu %llu %llu %llu", &FirstForm, &LastForm, &m1, &m2, &m3);
    int Min_changes = 0; 

    for (int i=0;i<32;i++){
        if((FirstForm%2) != (LastForm%2))
            Min_changes += 1;
        FirstForm/=2;
        LastForm/=2;}
    
    
    if((m1>=Min_changes)&((m1-Min_changes)%2==0))
        printf("YES\n");
    else
        printf("NO\n");
    if((m2>=Min_changes)&((m2-Min_changes)%2==0))
        printf("YES\n");
    else
        printf("NO\n");
    if((m3>=Min_changes)&((m3-Min_changes)%2==0))
        printf("YES\n");
    else
        printf("NO\n");

    return 0;
}