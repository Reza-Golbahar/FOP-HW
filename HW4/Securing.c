#include <stdio.h>
#define MAX_SIZE 5000
char password[MAX_SIZE];

int check_permutation(char password[], int i, int length){
    char homelanderandstarlight[] = "homelanderandstarlight"; //22 characters
    for(int j=i;j<i+22;j++){
        int flag=0;
        for (int j1=0;j1<22;j1++){
            if (homelanderandstarlight[j1]==password[j]){
                flag=1;
                homelanderandstarlight[j1]=0; //this algorithm even deals with repetitive
                break;}
            if (j1==21 && flag==0)
                return 0;
                }
        }
        return 1;
    }

int check_upper(int length){
    for (int i=0;i<length;i++){
        if (password[i]>=65 && password[i]<=90)
            return 1;
    }
    return 0;
}

int check_digit(int length){
    for (int i=0;i<length;i++){
        if (password[i]>=48 && password[i]<=57)
            return 1;
    }
    return 0;
}

int check_vowel(int length){
    for (int i=0;i<length;i++){
        if (password[i]==65 || password[i]==69 || password[i]==73 || password[i]==79 ||\
            password[i]==85 || password[i]==97 || password[i]==101 || password[i]==105 ||\
            password[i]==111 || password[i]==117)
            return 1;
    }
    return 0;
}

char punctuation[33] = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~"; //it contains 34 characters, but two of them are '\\', '\"' counting as one character.
int check_punctuation(int length){
    for (int i=0;i<length;i++){
        for (int j=0;j<32;j++){
            if (password[i]==punctuation[j])
                return 1;
        }
    }
    return 0;
}


int main() {
    int length=0;
    unsigned long long int Total=0;
    unsigned long long int num = 0;
    int digit_count=0;

    for(int i=0;;i++){
        scanf("%c", &password[i]);
        char ch = password[i];
        if (ch>=48 && ch<=57){
            digit_count++;
            num*=10;
            num+=ch-48;}
        else{
            if (password[i-digit_count-1]==45) //for calculating the sum of all numbers inside the password
                    num *= -1;
                Total += num; 
                num=0;
                digit_count=0;
                if (ch==32)
                    break;}
           
        length += 1;
    }
    int length10=0;
        if(length>=10)
            length10=1;
    
    int Totalscore=0;
    if (Total==10)
        Totalscore+=1;

    int permutation=0;
    for (int i=0;i<length-21;i++){
        if (permutation==1)
            break;
        permutation = check_permutation(password, i, length);}
    

    int haspunctuation=check_punctuation(length);
    int upper=check_upper(length);
    int digit=check_digit(length);
    int vowel=check_vowel(length);
    Totalscore = Totalscore + haspunctuation + digit + upper + length10 + vowel + permutation;
    printf("%d", Totalscore);
    
    return 0;
}
