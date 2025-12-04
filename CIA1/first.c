#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 10

char production[MAX][MAX];
char first[MAX][MAX];
int n;

void findFirst(char nonTerminal) {
    int index = nonTerminal - 'A';
    
    if(first[index][0] != '\0') {
        return; // Already calculated
    }
    
    for(int i = 0; i < n; i++) {
        if(production[i][0] == nonTerminal) {
            if(!isupper(production[i][2])) {
                // If it's a terminal, add to FIRST
                char temp[2] = {production[i][2], '\0'};
                if(strstr(first[index], temp) == NULL) {
                    strcat(first[index], temp);
                }
            } else {
                // If it's a non-terminal, find its FIRST
                findFirst(production[i][2]);
                int nextIndex = production[i][2] - 'A';
                
                // Add all elements of the non-terminal's FIRST
                for(int j = 0; first[nextIndex][j] != '\0'; j++) {
                    if(first[nextIndex][j] != 'e') { // 'e' represents epsilon
                        char temp[2] = {first[nextIndex][j], '\0'};
                        if(strstr(first[index], temp) == NULL) {
                            strcat(first[index], temp);
                        }
                    }
                }
                
                // Check for epsilon and continue to next symbol if exists
                int k = 2;
                while(strchr(first[nextIndex], 'e') != NULL && production[i][k+1] != '\0') {
                    k++;
                    if(!isupper(production[i][k])) {
                        char temp[2] = {production[i][k], '\0'};
                        if(strstr(first[index], temp) == NULL) {
                            strcat(first[index], temp);
                        }
                        break;
                    } else {
                        findFirst(production[i][k]);
                        nextIndex = production[i][k] - 'A';
                        for(int j = 0; first[nextIndex][j] != '\0'; j++) {
                            if(first[nextIndex][j] != 'e') {
                                char temp[2] = {first[nextIndex][j], '\0'};
                                if(strstr(first[index], temp) == NULL) {
                                    strcat(first[index], temp);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

int main() {
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter productions (format: A=α, use 'e' for epsilon):\n");
    
    for(int i = 0; i < n; i++) {
        scanf("%s", production[i]);
    }
    
    // Initialize FIRST sets
    for(int i = 0; i < MAX; i++) {
        first[i][0] = '\0';
    }
    
    // Calculate FIRST for all non-terminals
    for(int i = 0; i < n; i++) {
        findFirst(production[i][0]);
    }
    
    // Display FIRST sets
    printf("\nFIRST sets:\n");
    for(int i = 0; i < n; i++) {
        char nonTerminal = production[i][0];
        int index = nonTerminal - 'A';
        printf("FIRST(%c) = { ", nonTerminal);
        for(int j = 0; first[index][j] != '\0'; j++) {
            printf("%c ", first[index][j]);
        }
        printf("}\n");
    }
    
    return 0;
}