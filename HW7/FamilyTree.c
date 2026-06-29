#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

int add_element(long long int id, char name[100], long long int parent_id, double height, char eye_color[100]);

int compare_by_id(const void *a, const void *b);

void print_elements(long long int id, int first_weight);

void switch_two_elements(long long int first_id, long long int second_id);

void predict(long long int id);

int calc_weight(int id);

long long int indexs = 0;

typedef struct element element;

element *least_common_ancestor(long long int first_id, long long int second_id);

void sort_children_by_id(element *parent);

struct element {
    long long int id;
    char name[100];
    long long int parent_id;
    char eye_color[100];
    double height;
    element **children;
    int child_num;
    int w_root;
};
element *roots[1001];

element *check_parent_of_element(int parent_id);

element *find_element(long long int id, element *start_elem);

int main(void) {
    while (1) {
        char a[10];
        char order[1000];
        fgets(order, sizeof(order), stdin);
        char operation[20];
        sscanf(order, "%s", operation);
        if (!strcmp(operation, "add")) {
            long long int id;
            char name[100];
            long long int parent_id;
            char eye_color[100];
            double height;
            sscanf(order, "%s %lld %s %lld %lf %s", a, &id, name, &parent_id, &height, eye_color);
            add_element(id, name, parent_id, height, eye_color);
        } else if (!strcmp(operation, "print")) {
            long long int id;
            sscanf(order, "%s %lld", a, &id);
            int first_weight = calc_weight(id);
            print_elements(id, first_weight);
        } else if (!strcmp(operation, "lca")) {
            long long int first_id, second_id;
            sscanf(order, "%s %lld %lld", a, &first_id, &second_id);
            element *result = least_common_ancestor(first_id, second_id);
            if (result == NULL) {
                printf("No common ancestor exists!\n");
            } else {
                printf("ID: %lld NAME: %s\n", result->id, result->name);
            }
        } else if (!strcmp(operation, "switch")) {
            long long int first_id, second_id;
            sscanf(order, "%s %lld %lld", a, &first_id, &second_id);
            switch_two_elements(first_id, second_id);
        } else if (!strcmp(operation, "predict")) {
            long long int id;
            sscanf(order, "%s %lld", a, &id);
            predict(id);
        } else if (!strcmp(operation, "end")) {
            break;
        }
    }
    return 0;
}

int add_element(long long int id, char name[100], long long int parent_id, double height, char eye_color[100]) {
    if (parent_id == -1) {
        element *my_elem = (element *) malloc(sizeof(element));
        roots[indexs] = my_elem;
        roots[indexs]->parent_id = -1;
        roots[indexs]->id = id;
        roots[indexs]->height = height;
        roots[indexs]->child_num = 0;
        roots[indexs]->children = NULL;
        roots[indexs]->w_root = indexs;
        strcpy(roots[indexs]->eye_color, eye_color);
        strcpy(roots[indexs]->name, name);
        indexs++;
    } else {
        element *result = check_parent_of_element(parent_id);
        if (result != NULL) {
            int k = result->child_num;
            element *my_elem = (element *) malloc(sizeof(element));
            my_elem->id = id;
            my_elem->parent_id = parent_id;
            my_elem->height = height;
            my_elem->child_num = 0;
            my_elem->children = NULL;
            my_elem->w_root = result->w_root;
            strcpy(my_elem->eye_color, eye_color);
            strcpy(my_elem->name, name);
            result->children = (element **) realloc(result->children, (k + 1) * sizeof(element *));
            result->children[k] = my_elem;
            result->child_num++;
        } else {
            printf("Parent doesn't exist!\n");
            return 0;
        }
    }
    return 1;
}

element *find_element(long long int id, element *start_elem) {
    if (start_elem->id == id) {
        return start_elem;
    }
    int k = start_elem->child_num;
    for (int j = 0; j < k; ++j) {
        if (start_elem->children[j]->id == id) {
            return start_elem->children[j];
        } else {
            element *tmp = find_element(id, start_elem->children[j]);
            if (tmp != NULL) {
                return tmp;
            }
        }
    }
    return NULL;
}

element *check_parent_of_element(int parent_id) {
    for (int i = 0; i < indexs; ++i) {
        element *tmp = find_element(parent_id, roots[i]);
        if (tmp != NULL)
            return tmp;

    }
    return NULL;
}

element *least_common_ancestor(long long int first_id, long long int second_id) {
    element *first = check_parent_of_element(first_id);
    element *result = find_element(second_id, first);
    if (result != NULL) {
        return first;
    }
    while (first->parent_id != -1) {
        first = check_parent_of_element(first->parent_id);
        element *result = find_element(second_id, first);
        if (result != NULL) {
            return first;
        }
    }
    return NULL;
}

void print_elements(long long int id, int first_weight) {
    element *tmp = check_parent_of_element(id);
    sort_children_by_id(tmp);
    for (int i = 0; i < calc_weight(id) - first_weight; ++i) {
        printf("\t");
    }
    printf("%s", tmp->name);
    printf("\n");
    for (int i = 0; i < tmp->child_num; ++i) {
        print_elements(tmp->children[i]->id, first_weight);
    }
}

void switch_two_elements(long long int first_id, long long int second_id) {
    element *first = check_parent_of_element(first_id);
    element *second = check_parent_of_element(second_id);
    if (first->parent_id == -1 && second->parent_id == -1) {
        printf("The given IDs are both roots!\n");
        return;
    }
    if (first->parent_id == second->parent_id) {
        printf("The given IDs are already siblings!\n");
        return;
    }
    if (find_element(first_id, second) != NULL || find_element(second_id, first) != NULL) {
        printf("You can't switch with an ancestor!\n");
        return;
    }
    if (first->parent_id == -1) {
        element *second_parent = check_parent_of_element(second->parent_id);
        for (int i = 0; i < second_parent->child_num; ++i) {
            if (second_parent->children[i]->id == second_id) {
                second_parent->children[i] = first;
            }
        }
        roots[first->w_root] = second;
        first->parent_id = second->parent_id;
        second->parent_id = -1;

        long long int tmp_w_root = first->w_root;
        first->w_root = second->w_root;
        second->w_root = tmp_w_root;
        return;
    } else if (second->parent_id == -1) {
        element *first_parent = check_parent_of_element(first->parent_id);
        for (int i = 0; i < first_parent->child_num; ++i) {
            if (first_parent->children[i]->id == first_id) {
                first_parent->children[i] = second;
            }
        }
        roots[second->w_root] = first;
        second->parent_id = first->parent_id;
        first->parent_id = -1;

        long long int tmp_w_root = first->w_root;
        first->w_root = second->w_root;
        second->w_root = tmp_w_root;
        return;
    }
    element *first_parent = check_parent_of_element(first->parent_id);
    element *second_parent = check_parent_of_element(second->parent_id);
    for (int i = 0; i < first_parent->child_num; ++i) {
        if (first_parent->children[i]->id == first_id) {
            first_parent->children[i] = second;
        }
    }
    for (int i = 0; i < second_parent->child_num; ++i) {
        if (second_parent->children[i]->id == second_id) {
            second_parent->children[i] = first;
        }
    }
    long long int tmp_parent_id = first->parent_id;
    first->parent_id = second->parent_id;
    second->parent_id = tmp_parent_id;
    long long int tmp_w_root = first->w_root;
    first->w_root = second->w_root;
    second->w_root = tmp_w_root;

}

int calc_weight(int id) {
    int res = 0;
    element *tmp = check_parent_of_element(id);
    while (tmp->parent_id != -1) {
        tmp = check_parent_of_element(tmp->parent_id);
        res++;
    }
    return res;
}

void predict(long long int id) {
    char unique_colors[100][100];
    int color_count[100] = {0};
    int unique_count = 0;
    double height = 0;
    int weight = calc_weight(id);
    weight++;
    int weight_copy = weight;
    element *tmp = check_parent_of_element(id);
    height += weight * tmp->height;
    strcpy(unique_colors[unique_count], tmp->eye_color);
    color_count[unique_count] += weight;
    unique_count++;
    while (tmp->parent_id != -1) {
        weight--;
        tmp = check_parent_of_element(tmp->parent_id);
        int found = 0;
        for (int j = 0; j < unique_count; j++) {
            if (!strcmp(tmp->eye_color, unique_colors[j])) {
                color_count[j] += weight;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(unique_colors[unique_count], tmp->eye_color);
            color_count[unique_count] += weight;
            unique_count++;
        }
        height += (weight * tmp->height);
    }
//    int max_count = 0;
//    int max_index = -1;
//    for (int i = 0; i < unique_count; i++) {
//        if (color_count[i] > max_count) {
//            max_count = color_count[i];
//            max_index = i;
//        }
//    }
    int max_count = 0;
    int max_index = -1;
    for (int i = 0; i < unique_count; i++) {
        if (color_count[i] > max_count ||
            (color_count[i] == max_count && strcmp(unique_colors[i], unique_colors[max_index]) < 0)) {
            max_count = color_count[i];
            max_index = i;
        }
    }

    height = height / ((weight_copy + 1) * weight_copy / 2);
    height = floor(height * 100) / 100;
    double eye_color_max_count = (double) max_count * 100 / (double) ((weight_copy + 1) * weight_copy / 2);
    eye_color_max_count = floor(eye_color_max_count * 100) / 100;
    printf("eye color: %s %.2lf%\n", unique_colors[max_index], eye_color_max_count);
    printf("height: %.2lf\n", height);

}


int compare_by_id(const void *a, const void *b) {
    element *child_a = *(element **) a;
    element *child_b = *(element **) b;
    return (child_a->id > child_b->id) - (child_a->id < child_b->id);
}

void sort_children_by_id(element *parent) {
    if (parent == NULL && parent->children == NULL && parent->child_num <= 0) {
        return;
    }
    qsort(parent->children, parent->child_num, sizeof(element *), compare_by_id);
}
