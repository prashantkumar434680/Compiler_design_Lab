#include <stdio.h>
#include <string.h>
#include <ctype.h>

int stringsEqual(char *str1, char *str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return 0;
        }
        i++;
    }
    return (str1[i] == '\0' && str2[i] == '\0');
}

int isOperator(char *str) {
    char operators[][4] = {
        "+", "-", "*", "/", "%", "=", "==", "!=", "<", ">", "<=", ">=",
        "&&", "||", "!", "&", "|", "^", "~", "<<", ">>", "++", "--",
        "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="
    };
    
    for(int i = 0; i < 33; i++) {
        if(stringsEqual(operators[i], str)) {
            return 1;
        }
    }
    return 0;
}

int main() {
    FILE *file;
    char filename[100], ch, op[4];
    int operatorCount = 0;
    
    printf("Enter filename: ");
    scanf("%s", filename);
    
    file = fopen(filename, "r");
    
    if(file == NULL) {
        printf("Could not open file %s\n", filename);
        return 1;
    }
    
    while((ch = fgetc(file)) != EOF) {
        if(strchr("+-*/%=!&|^<>", ch) != NULL) {
            op[0] = ch;
            op[1] = '\0';
            
            char nextCh = fgetc(file);
            if(nextCh != EOF) {
                op[1] = nextCh;
                op[2] = '\0';
                if(isOperator(op)) {
                    operatorCount++;
                } else {
                    op[1] = '\0';
                    ungetc(nextCh, file); // push char at end
                    if(isOperator(op)) {
                        operatorCount++;
                    }
                }
            } else {
                if(isOperator(op)) {
                    operatorCount++;
                }
            }
        }
    }
    
    fclose(file);
    
    printf("Total operators in file: %d\n", operatorCount);
    
    return 0;
}