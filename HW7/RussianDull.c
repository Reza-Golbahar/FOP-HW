#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct doll doll;


struct doll {
    int id;
    doll** children;  
    int child_count;
    int capacity;     
};


doll* dolls[1001];
int main_dolls_count = 0;


doll* create_doll(int index) {
    doll* new_doll = (doll*)malloc(sizeof(doll));
    if (new_doll == NULL) return NULL;
    
    new_doll->id = index;
    new_doll->children = NULL;
    new_doll->child_count = 0;
    new_doll->capacity = 0;
    return new_doll;
}


void put(int how_many_added, int index, int indexes[]) {
    doll* parent = dolls[index];
    if (parent == NULL) return;
    

    if (parent->children == NULL) {
        parent->children = (doll**)malloc(how_many_added * sizeof(doll*));
        parent->capacity = how_many_added;
    }
    else if (parent->capacity < parent->child_count + how_many_added) {
        int new_capacity = parent->child_count + how_many_added;
        doll** new_children = (doll**)realloc(parent->children, 
                                             new_capacity * sizeof(doll*));
        if (new_children == NULL) return;
        
        parent->children = new_children;
        parent->capacity = new_capacity;
    }
    
    for (int i = 0; i < how_many_added; i++) {
        if (dolls[indexes[i]] != NULL) {
            parent->children[parent->child_count + i] = dolls[indexes[i]];
            dolls[indexes[i]] = NULL;  // Remove from main array
        }
    }
    parent->child_count += how_many_added;

    for (int i=1;i<=main_dolls_count;i++){
        if (dolls[i]==NULL)
            for (int j=i+1;j<=main_dolls_count;j++){
                if (dolls[j] != NULL){
                    dolls[i] = dolls[j];
                    dolls[j] = NULL;
                    break;
                }
            }
    }
            
            
    main_dolls_count-=how_many_added;
}


void empty(int index) {
    doll* parent = dolls[index];
    if (parent == NULL || parent->child_count == 0) return;

    for (int i=main_dolls_count;i>=index+1;i--){
        dolls[i+parent -> child_count] = dolls[i];
        //printf("a%d %d  ", i+parent ->child_count, i);
    }
    
    for (int i=0;i<parent->child_count;i++){
        for (int j=i+1;j<parent -> child_count;j++){
            if (parent->children[i]->id > parent->children[j]->id){
                struct doll* temp = parent->children[i];
                parent->children[i] = parent->children[j];
                parent->children[j] = temp;
            }
        }
    }
    
    // Place children back in main array
    for (int i = 0; i < parent->child_count; i++) {
        dolls[index+1+i] = parent->children[i];
        main_dolls_count++;
    }
    

    parent->child_count = 0;
    free(parent->children);
    parent->children = NULL;
    parent->capacity = 0;
}


int count_recursive(doll* d) {
    if (d == NULL) return 0;
    
    int total = 1;  
    for (int i = 0; i < d->child_count; i++) {
        total += count_recursive(d->children[i]);
    }
    return total;
}


void get_id(int index) {
    if (dolls[index] != NULL) {
        printf("%d\n", dolls[index]->id);
    }
}

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    
    
    main_dolls_count = n;
    for (int i = 1; i <= n; i++) {
        dolls[i] = create_doll(i);  
    }
    
    
    for (int i = n + 1; i < 1001; i++) {
        dolls[i] = NULL;
    }
    
    
    for (int i = 0; i < q; i++) {
        char command[20];
        scanf("%s", command);
        
        if (strcmp(command, "put") == 0) {
            int k, index;
            scanf("%d %d", &k, &index);
            int indexes[1001];
            for (int j = 0; j < k; j++) {
                scanf("%d", &indexes[j]);
            }
            put(k, index, indexes);
        }
        else if (strcmp(command, "empty") == 0) {
            int index;
            scanf("%d", &index);
            empty(index);
        }
        else if (strcmp(command, "main_dolls_count") == 0) {
            printf("%d\n", main_dolls_count);
        }
        else if (strcmp(command, "count") == 0) {
            int index;
            scanf("%d", &index);
            printf("%d\n", count_recursive(dolls[index]));
        }
        else if (strcmp(command, "get_id") == 0) {
            int index;
            scanf("%d", &index);
            get_id(index);
        }
    }
    
    
    for (int i = 0; i < n; i++) {
        if (dolls[i] != NULL) {
            free(dolls[i]->children);
            free(dolls[i]);
        }
    }
    
    return 0;
}
