#include <stdio.h>
#include <ctype.h>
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
    FILE *file;
    char filename[100], ch, word[20];
    int i = 0, keywordCount = 0;
    
    printf("Enter filename: ");
    scanf("%s", filename);
    
    file = fopen(filename, "r");
    
    if(file == NULL) {
        printf("Could not open file %s\n", filename);
        return 1;
    }
    
    while((ch = fgetc(file)) != EOF) {
        if(isalnum(ch) || ch == '_') {
            if(i < 19) { // Prevent buffer overflow
                word[i++] = ch;
            }
        } else if(i > 0) {
            word[i] = '\0';
            if(isKeyword(word)) {
                keywordCount++;
                printf("Found keyword: %s\n", word); 
            }
            i = 0;
        }
    }
    
    // Check if there's a word at the end of file
    if(i > 0) {
        word[i] = '\0';
        if(isKeyword(word)) {
            keywordCount++;
            printf("Found keyword: %s\n", word);
        }
    }
    
    fclose(file);
    
    printf("Total keywords in file: %d\n", keywordCount);
    
    return 0;
}