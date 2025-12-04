#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    char name[30];
    char type[20];
    int size;
    int scope;
} Symbol;

Symbol symbolTable[MAX];
int count = 0;

void insertSymbol() {
    if(count >= MAX) {
        printf("Symbol table is full!\n");
        return;
    }
    
    printf("Enter symbol name: ");
    scanf("%s", symbolTable[count].name);
    printf("Enter data type: ");
    scanf("%s", symbolTable[count].type);
    printf("Enter size: ");
    scanf("%d", &symbolTable[count].size);
    printf("Enter scope: ");
    scanf("%d", &symbolTable[count].scope);
    
    count++;
    printf("Symbol inserted successfully!\n");
}

void deleteSymbol() {
    char name[30];
    int found = 0;
    
    printf("Enter symbol name to delete: ");
    scanf("%s", name);
    
    for(int i = 0; i < count; i++) {
        if(strcmp(symbolTable[i].name, name) == 0) {
            for(int j = i; j < count - 1; j++) {
                symbolTable[j] = symbolTable[j + 1];
            }
            count--;
            found = 1;
            printf("Symbol deleted successfully!\n");
            break;
        }
    }
    
    if(!found) {
        printf("Symbol not found!\n");
    }
}

void displaySymbols() {
    if(count == 0) {
        printf("Symbol table is empty!\n");
        return;
    }
    
    printf("\nSymbol Table:\n");
    printf("-------------------------------------------------\n");
    printf("Name\t\tType\t\tSize\tScope\n");
    printf("-------------------------------------------------\n");
    
    for(int i = 0; i < count; i++) {
        printf("%s\t\t%s\t\t%d\t%d\n", 
               symbolTable[i].name, 
               symbolTable[i].type, 
               symbolTable[i].size, 
               symbolTable[i].scope);
    }
}

int main() {
    int choice;
    
    while(1) {
        printf("\nSymbol Table Operations\n");
        printf("1. Insert Symbol\n");
        printf("2. Delete Symbol\n");
        printf("3. Display Symbols\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                insertSymbol();
                break;
            case 2:
                deleteSymbol();
                break;
            case 3:
                displaySymbols();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    
    return 0;
}