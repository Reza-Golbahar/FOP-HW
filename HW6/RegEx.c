#include <stdio.h>
#include <string.h>

int is_digit(char c) {
    return c >= '0' && c <= '9';
}

int match_start(char *regex, int *j) {
    if (regex[*j] == '^') {
        (*j)++;
        return 1;
    }
    return 0;
}

int match_digit(char *string, int *i) {
    if (string[*i] < '0' || string[*i] > '9') {
        return 0;
    }
    (*i)++;
    return 1;
}

int handle_quantifier(char *string, char current, char quantifier, int *i) {
    int count = 0;
    int start_i = *i;

    while (string[*i] == current) {
        count++;
        (*i)++;
    }

    if (quantifier == '*' || quantifier == '?') {
        return 1;
    }

    if (quantifier == '+' && count == 0) {
        *i = start_i;
        return 0;
    }
    return 1;
}

int match_regex(char *string, char *regex) {
    int i = 0, j = 0;
    int valid = 1;

    if (!match_start(regex, &j)) {
        return 0;
    }

    while (regex[j] != '$' && regex[j] != '\0' && valid) {
        char current = regex[j];
        char quantifier = (j + 1 < strlen(regex)) ? regex[j + 1] : '\0';

        if (current == '\\') {
            j++;
            current = regex[j];
            if (current == 'd') {
                valid = match_digit(string, &i);
                j++;
                continue;
            }
        }

        if (quantifier == '*' || quantifier == '+' || quantifier == '?') {
            valid = handle_quantifier(string, current, quantifier, &i);
            j += 2;
        } else {
            if (string[i] != current) {
                valid = 0;
            } else {
                i++;
                j++;
            }
        }
    }

    return valid && regex[j] == '$' && regex[j + 1] == '\0' && string[i] == '\0';
}

int main() {
    char string[1000] = {0};
    char regex[1000] = {0};

    if (fgets(string, sizeof(string), stdin) == NULL) {
        return 1;
    }
    string[strcspn(string, "\n")] = 0;

    if (fgets(regex, sizeof(regex), stdin) == NULL) {
        return 1;
    }
    regex[strcspn(regex, "\n")] = 0;

    if (match_regex(string, regex)) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }

    return 0;
}
