#include <stdio.h>
#include <string.h>

int main(){
    int line_count;
    char output[1000][1000];
    char lower_case_output[1000][1000];
    int output_count = 0;
    scanf("%d", &line_count);
    for (int z=0;z<line_count;z++){
        char line[10000];
        scanf("%s", line);
        int current_directories = 0;
        for (int i=0;i<strlen(line);i++){
            if (line[i]=='/')
                current_directories++;
        }
        char * directory = strtok(line, "/");
        for (int i=0;i<current_directories-1;i++){
            int flag=0;
            for (int j=0;j<output_count;j++){
                if (strcmp(output[j],directory)==0)
                    flag=1;
            }
            if (flag==0){
                strcpy(output[output_count], directory);
                for (int j=0;j<strlen(directory);j++){
                    if(directory[j]<96)
                        directory[j] += 32;
                }
                strcpy(lower_case_output[output_count], directory);
                output_count++;
            }
            directory = strtok(NULL, "/");
        }
    }
    for (int i=0;i<output_count;i++){
        for (int j=i+1;j<output_count;j++){
            if (strcmp(lower_case_output[i], lower_case_output[j])>0){
                char temp[10000];
                strcpy(temp, output[i]);
                strcpy(output[i], output[j]);//output[i] = output[j];
                strcpy(output[j], temp);//output[j] = temp;
                strcpy(temp, lower_case_output[i]);
                strcpy(lower_case_output[i], lower_case_output[j]);
                strcpy(lower_case_output[j], temp);
            }
        }
    }
    for (int i=0;i<output_count;i++)
        printf("%s\n", output[i]);

    return 0;
}