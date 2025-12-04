#include <stdio.h>
#include <stdbool.h>

bool stringsEqual(char *str1, char *str2) {
    int i = 0;

    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return false;
        }
        i++;
    }

    return (str1[i] == '\0' && str2[i] == '\0');
}

bool isKeyword(char *str) {
    char keywords[32][10] = {
        "auto", "break", "case", "char", "const", "continue", "default",
        "do", "double", "else", "enum", "extern", "float", "for", "goto",
        "if", "int", "long", "register", "return", "short", "signed",
        "sizeof", "static", "struct", "switch", "typedef", "union",
        "unsigned", "void", "volatile", "while"
    };
    
    for(int i = 0; i < 32; i++) {
        if(stringsEqual(keywords[i], str)) {
            return true;
        }
    }
    return false;
}

int main() {
    char str[20];
    printf("Enter a string: ");
    scanf("%s", str);
    
    if(isKeyword(str)) {
        printf("%s is a keyword\n", str);
    } else {
        printf("%s is not a keyword\n", str);
    }
    
    return 0;
}