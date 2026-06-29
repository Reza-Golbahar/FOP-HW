#include <stdio.h>
#define MAX_SIZE 1024
#include <math.h>

int create_matrix(int i, int j){ //i:number of column, j:number of row
    if (i<=1 && j<=1){
        //0 1
        //2 3
        if(i==0 && j==0)
            return 0;
        else if(i==1 && j==0)
            return 1;
        else if(i==0 && j==1)
            return 2;
        else
            return 3;
    }
    int degree = 0; //the biggest matrix we need to calculate is 2**degree * 2**degree
    int n=i;
    if (i<j)
        n=j; //n=max(i, j)
    for (;n>0;){
        degree ++;
        n/=2;}
    if (degree==0)//for the time i=j=0
        degree++;
    //It is impossible for the i, j to get inside the District 1
    //District 2
    if(i<pow(2, degree-1) && j>=pow(2, degree-1)){
        return create_matrix(i, pow(2, degree)-j-1)-1;}
    //District 3
    else if(i>=pow(2, degree-1) && j<pow(2, degree-1)){
        return create_matrix(pow(2, degree)-i-1, j)+1;}
    //District 4
    else{
        return create_matrix(pow(2, degree)-i-1, pow(2, degree)-j-1);}
}


int main() {
    int n;
    scanf("%d", &n);
    int question_count;
    scanf("%d", &question_count);
    int queryi[question_count]; //number of row
    int queryj[question_count]; //number of column
    for(int i=0;i<question_count;i++)
        scanf("%d %d", &queryi[i], &queryj[i]);
    
    for (int i=0;i<question_count;i++){
        printf("%d ", create_matrix(queryj[i], queryi[i]));}

   
    return 0;
}