#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_KEYWORDS 100
#define MAX_KEYWORD_LENGTH 40
#define MAX_LINE_LENGTH 1024
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_FILE_LENGTH 10000
#define MAX_CATEGORIES 10

struct category {
    int keyword_count;
    char categoryName[MAX_CATEGORY_NAME_LENGTH];
    char keywords[MAX_KEYWORDS][MAX_KEYWORD_LENGTH];
    double coefficients[MAX_KEYWORDS];
};


void to_lowercase(char *str) {
    for(; *str; ++str) *str = tolower(*str);
}


double get_coefficient(const char current_word[], struct category* current_category){
    for(int i = 0; i < current_category->keyword_count; i++){
        if(strcmp(current_category->keywords[i], current_word) == 0)
            return current_category->coefficients[i];
    }
    return 0.0;
}

int main(int argc, char* argv[]) {
    if(argc < 2){
        fprintf(stderr, "Usage: %s <categories_file> <text_file1> <text_file2> ...\n", argv[0]);
        return EXIT_FAILURE;
    }


    FILE* categoryFile = fopen(argv[1], "r");
    if (categoryFile == NULL) {
        perror("Error opening categories file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    struct category* categories[MAX_CATEGORIES];
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i] = (struct category*)malloc(sizeof(struct category));
        if (categories[i] == NULL) {
            perror("Memory allocation failed");

            for (int j = 0; j < i; j++) {
                free(categories[j]);
            }
            fclose(categoryFile);
            return EXIT_FAILURE;
        }
    }

    int category_count = 0;


    while (fgets(line, sizeof(line), categoryFile) != NULL && category_count < MAX_CATEGORIES) {

        line[strcspn(line, "\r\n")] = '\0';


        char* token = strtok(line, ":");
        if (token == NULL) {
            continue; 
        }

        
        strncpy(categories[category_count]->categoryName, token, sizeof(categories[category_count]->categoryName) - 1);
        categories[category_count]->categoryName[sizeof(categories[category_count]->categoryName) - 1] = '\0';

        int keyword_count = 0;

        
        while ((token = strtok(NULL, ":")) != NULL) {
            if (keyword_count >= MAX_KEYWORDS) {
                fprintf(stderr, "Maximum number of keywords exceeded for category %s\n", categories[category_count]->categoryName);
                break;
            }

        
            strncpy(categories[category_count]->keywords[keyword_count], token, MAX_KEYWORD_LENGTH - 1);
            categories[category_count]->keywords[keyword_count][MAX_KEYWORD_LENGTH - 1] = '\0';

        
            token = strtok(NULL, ":");
            if (token == NULL) {
                fprintf(stderr, "Missing coefficient for keyword %s in category %s\n", 
                        categories[category_count]->keywords[keyword_count], 
                        categories[category_count]->categoryName);
                categories[category_count]->coefficients[keyword_count] = 0.0; // Default value
            } else {
                categories[category_count]->coefficients[keyword_count] = atof(token);
            }

            keyword_count++;
        }

        categories[category_count]->keyword_count = keyword_count;
        category_count++;
    }

    fclose(categoryFile);

    
    for(int file_idx = 2; file_idx < argc; file_idx++){
        FILE* inputFile = fopen(argv[file_idx], "r");
        if (inputFile == NULL) {
            perror("Error opening input file");
            continue; 
        }

        char text[MAX_FILE_LENGTH];
        
        size_t bytesRead = fread(text, 1, sizeof(text) - 1, inputFile);
        if (bytesRead == 0 && ferror(inputFile)) {
            perror("Error reading input file");
            fclose(inputFile);
            continue; // Skip to the next file
        }
        text[bytesRead] = '\0'; // Null-terminate the string

        fclose(inputFile);

        
        double category_weights[MAX_CATEGORIES];
        for(int j = 0; j < category_count; j++){
            category_weights[j] = 0.0;
        }

        
        const char delimiters[] = "\t\n.,;!?\"'()[]{}:- ";

        
        char* word = strtok(text, delimiters);
        while(word != NULL){
            
            to_lowercase(word);

            
            for(int j = 0; j < category_count; j++){
                double coeff = get_coefficient(word, categories[j]);
                category_weights[j] += coeff;
            }
            word = strtok(NULL, delimiters);
        }

        
        double max_weight = -1.0;
        int max_index = -1;
        for(int j = 0; j < category_count; j++){
            if(category_weights[j] > max_weight){
                max_weight = category_weights[j];
                max_index = j;
            }
        }

        
        int max_count = 0;
        for(int j = 0; j < category_count; j++){
            if(category_weights[j] == max_weight){
                max_count++;
            }
        }

        
        if(max_count > 1 || max_index == -1 || max_weight == 0.0){
            printf("Unknown\n");
        }
        else{
            printf("%s\n", categories[max_index]->categoryName);
        }
    }

    
    for (int i = 0; i < category_count; i++) {
        free(categories[i]);
    }

    return 0;
}
