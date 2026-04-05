#include <stdio.h>
#include <ctype.h>
#include <string.h>

void process_string(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (i % 2 == 0) {
            str[i] = toupper(str[i]);
        } else {
            str[i] = tolower(str[i]);
        }
    }
}

int main() {
    char input[100];
    int variant = 1;

    printf("%d\n", variant);

    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0;
        
        process_string(input);
        printf("%s", input);
    }

    return 0;
}