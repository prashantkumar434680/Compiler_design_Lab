#include <stdio.h>
#include <ctype.h>

int main() {
    FILE *file;
    char filename[100], ch;
    int charCount[256] = {0}; // ASCII characters
    
    printf("Enter filename: ");
    scanf("%s", filename);
    
    file = fopen(filename, "r");
    
    if(file == NULL) {
        printf("Could not open file %s\n", filename);
        return 1;
    }
    
    while((ch = fgetc(file)) != EOF) {
        charCount[(int)ch]++;
    }
    
    fclose(file);
    
    printf("Character occurrences:\n");
    for(int i = 0; i < 256; i++) {
        if(charCount[i] > 0 && isprint(i)) {
            printf("'%c': %d\n", i, charCount[i]);
        }
    }
    
    return 0;
}