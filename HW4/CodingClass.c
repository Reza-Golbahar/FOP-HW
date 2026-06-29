#line 1000
// Add Your Code under this
#include <stdio.h>
#define end }  //macro
#define start int main() //macro
#define begin {  //macro
#define where_am_i printf("You are at %d\n", __LINE__) //very important macro
#define FOR(tests) for(int i=0;i<tests;i++) //macro
#define m 'm' //they all need to be characters, they mustn't be strings
#define u 'u'
#define l 'l'
#define n 'n'
#define s 's'
#define execute(a1,a2,a3,a,b) ((a1=='m' && a2=='u' && a3=='l') ? mul(a, b) : \
(a1=='m' && a2=='n' && a3=='s') ? mns(a, b) : \
(a1=='s' && a2=='u' && a3=='m') ? sum(a, b) : 0) //we don't have to specify the data type of the arguments in define clause
#define execute2(operand, a, b) ((a) operand (b))
// DO NOT CHANGE below
int sum(int a, int b) { return a + b; }
int mns(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }
start {
    int tests;
    scanf("%d\n", &tests);
    where_am_i;
    where_am_i;

    where_am_i;
    FOR(tests) begin 
        int a, b;
        scanf("%d%d", &a, &b);
        printf("first result is %d\n", execute(m,u,l, a, b));
        printf("second result is %d\n", execute(m,n,s, a, b));
        printf("third result is %d\n", execute(s,u,m, a, b));
        printf("fourth result is %d\n", execute2(*, execute2(+, a, b), execute2(-, a, b)));
    end
    where_am_i;
    return 0;
end
// int execute(char a1, char a2, char a3, int a, int b){
//     if (a1=='m' && a2=='u' && a3=='l')
//         mul(a, b);
//     else if(a1=='m' && a2=='n' && a3=='s')
//         mns(a, b);
//     else
//         sum(a, b);
// }
