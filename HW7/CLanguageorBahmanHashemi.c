#include <stdio.h>
#include <string.h>

struct complex {
    long long int a;
    long long int b;
};

struct complex numbers[1001];
int non_empty_indexes[1001];
int non_empty_indexes_count = 0;

void print_complex(int index){
    printf("(%lld, %lld)\n", numbers[index].a, numbers[index].b);
}

void delete(int index){
    for (int i = 0; i < non_empty_indexes_count; i++){
        if (index == non_empty_indexes[i]){
            print_complex(index);
            for (int j = i; j < non_empty_indexes_count - 1; j++){
                non_empty_indexes[j] = non_empty_indexes[j + 1];
            }
            non_empty_indexes_count--;
            return;
        }
    }
    printf("no number in %d!\n", index);
}

void add(int index, long long int a, long long int b){
    for (int i = 0; i < non_empty_indexes_count; i++){
        if (index == non_empty_indexes[i]){
            printf("number currently exists in %d!\n", index);
            return;
        }
    }
    numbers[index].a = a;
    numbers[index].b = b;
    non_empty_indexes[non_empty_indexes_count] = index;
    non_empty_indexes_count++;   
    printf("added successfully!\n");
}

void operation(int index1, char operand, int index2, int destination){
    int flag1 = 0, flag2 = 0;
    for (int i = 0; i < non_empty_indexes_count; i++){
        if (index1 == non_empty_indexes[i])
            flag1++;
        if (index2 == non_empty_indexes[i])
            flag1++;
        if (destination == non_empty_indexes[i])
            flag2 = 1;
    }
    if (flag1<2){
        printf("not enough operands!\n");
        return;
    }
    if (flag2){
        printf("destination currently full!\n");
        return;
    }

    switch (operand){
        case '+':
            numbers[destination].a = numbers[index1].a + numbers[index2].a;
            numbers[destination].b = numbers[index1].b + numbers[index2].b;
            break;
        case '-':
            numbers[destination].a = numbers[index1].a - numbers[index2].a;
            numbers[destination].b = numbers[index1].b - numbers[index2].b;
            break;
        case '*':
            numbers[destination].a = numbers[index1].a * numbers[index2].a - numbers[index1].b * numbers[index2].b;
            numbers[destination].b = numbers[index1].a * numbers[index2].b + numbers[index1].b * numbers[index2].a;
            break;
    }
    non_empty_indexes[non_empty_indexes_count] = destination;
    non_empty_indexes_count++;
    print_complex(destination);
}

void quadrant_count(int quadrant){
    int temp = 0;
    for (int i = 0; i < non_empty_indexes_count; i++){
        switch (quadrant){
            case 1:
                if (numbers[non_empty_indexes[i]].a > 0  && numbers[non_empty_indexes[i]].b > 0)
                    temp++;
                break;
            case 2:
                if (numbers[non_empty_indexes[i]].a < 0  && numbers[non_empty_indexes[i]].b > 0)
                    temp++;
                break;
            case 3:
                if (numbers[non_empty_indexes[i]].a < 0  && numbers[non_empty_indexes[i]].b < 0)
                    temp++;
                break;
            case 4:
                if (numbers[non_empty_indexes[i]].a > 0  && numbers[non_empty_indexes[i]].b < 0)
                    temp++;
                break;
        }
    }
    printf("%d\n", temp);
}

void quadrant_point(int index){
    int found = 0;
    for (int i = 0; i < non_empty_indexes_count; i++){
        if (non_empty_indexes[i] == index){
            found = 1;
            break;
        }
    }
    if (!found){
        printf("no number in %d!\n", index);
        return;
    }
    if (numbers[index].a > 0  && numbers[index].b > 0)
        printf("1\n");
    else if (numbers[index].a < 0  && numbers[index].b > 0)
        printf("2\n");
    else if (numbers[index].a < 0  && numbers[index].b < 0)
        printf("3\n");
    else if (numbers[index].a > 0  && numbers[index].b < 0)
        printf("4\n");
    else 
        printf("in no quadrant!\n");
}

void conjugate(int index){
    int found = 0;
    for (int i = 0; i < non_empty_indexes_count; i++){
        if (non_empty_indexes[i] == index){
            found = 1;
            break;
        }
    }
    if (!found){
        printf("no number in %d!\n", index);
        return;
    }
    numbers[index].b *= -1;
    print_complex(index);
}

void rotate(int index, char direction[]){
    int found = 0;
    for (int i = 0; i < non_empty_indexes_count; i++){
        if (non_empty_indexes[i] == index){
            found = 1;
            break;
        }
    }
    if (!found){
        printf("no number in %d!\n", index);
        return;
    }
    if (strcmp(direction, "clockwise") == 0){
        long long int temp = numbers[index].a;
        numbers[index].a = numbers[index].b;
        numbers[index].b = -temp;
    }
    else if (strcmp(direction, "counterclockwise") == 0){
        long long int temp = numbers[index].a;
        numbers[index].a = -numbers[index].b;
        numbers[index].b = temp;
    }
    print_complex(index);
}

int main(){
    int question_count, t, max_index;
    scanf("%d %d %d", &max_index, &t, &question_count);
    for (int i = 0; i < t; i++){
        struct complex temp;
        int index;
        long long int a, b;
        scanf("%d %lld %lld", &index, &a, &b);
        temp.a = a;
        temp.b = b;
        numbers[index] = temp;
        non_empty_indexes[non_empty_indexes_count] = index;
        non_empty_indexes_count++;
    }
    for (int i = 0; i < question_count; i++){
        char command[50];
        scanf("%s", command);
        if (strcmp(command, "delete") == 0){
            int index;
            scanf("%d", &index);
            delete(index);
        }
        else if (strcmp(command, "add") == 0){
            int index;
            long long int a, b;
            scanf("%d %lld %lld", &index, &a, &b);
            add(index, a, b);            
        }
        else if (strcmp(command, "number") == 0){
            char subcommand[50];
            scanf("%s", subcommand);
            if (strcmp(subcommand, "count") == 0){
                printf("%d\n", non_empty_indexes_count);
            }
        }
        else if (strcmp(command, "operation") == 0){
            int index1, index2, destination;
            char operand;
            scanf("%d %c %d -> %d", &index1, &operand, &index2, &destination);
            operation(index1, operand, index2, destination);
        }
        else if (strcmp(command, "count") == 0){
            char subcommand[50];
            int quadrant;
            scanf("%s %d", subcommand, &quadrant);
            if (strcmp(subcommand, "quadrant") == 0){
                quadrant_count(quadrant);
            }
        }
        else if (strcmp(command, "quadrant") == 0){
            char subcommand[50];
            int index;
            scanf("%s %d", subcommand, &index);
            if (strcmp(subcommand, "point") == 0){
                quadrant_point(index);
            }
        }
        else if (strcmp(command, "conjugate") == 0){
            int index;
            scanf("%d", &index);
            conjugate(index);
        }
        else if (strcmp(command, "rotate") == 0){
            int index;
            char direction[50];
            scanf("%d %s", &index, direction);
            rotate(index, direction);
        }
    }

    return 0;
}
