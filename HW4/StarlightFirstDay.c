#include <stdio.h>
#include <math.h>

int get_digit_count(unsigned long long int num){
    if (num==0) return 1; //if num=0
    unsigned long long int count = 0;
    while (num>0){
        num /=10;
        count ++;
    }
    return count;
}

int answer[1000];
int keys_found=0;
int find_key(unsigned long long int password, int query_count, int queries[], int password_digit_count){
    if (password==0){
        return 1;
    }
    for (int i=0;i<query_count;i++){
        int query_digit_count = get_digit_count(queries[i]);
        unsigned long long int exp10=1;
        for (int j=0;j<query_digit_count;j++)
            exp10 *=10;
        if (password%exp10==queries[i]){
            unsigned long long int password_copy = password/exp10; 
            answer[keys_found] = i;
            keys_found ++;
            int next_key_found = find_key(password_copy, query_count, queries, password_digit_count);
            if (next_key_found==1)
                return 1;
    }
    }
    if (keys_found==0){
        return -1;}
    keys_found--;
    answer[keys_found]=0;
    return -1;
}

int main() {
    unsigned long long int password;
    int query_count;
    scanf("%llu %d", &password, &query_count);
    int queries[query_count];
    for (int i=0;i<query_count;i++)
        scanf("%d", &queries[i]);
    int password_digit_count = get_digit_count(password);
    int answer_found = find_key(password, query_count, queries, password_digit_count);
    if (answer_found==-1){
        printf("-1");
        return 0;
    }
    for (int i=keys_found-1;i>=0;i--)
        printf("%d ", answer[i]);
    
    return 0;
}
