#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_EXPRESSIONS 100

struct Expression {
    char lhs[10];  
    char op[3];    
    char rhs1[10]; 
    char rhs2[10]; 
};

int findCommonSubexpression(struct Expression exp[], int n, struct Expression current) {
    for (int i = 0; i < n; i++) {
        if (strcmp(exp[i].op, current.op) == 0 &&
            strcmp(exp[i].rhs1, current.rhs1) == 0 &&
            strcmp(exp[i].rhs2, current.rhs2) == 0) {
            return i; 
        }
    }
    return -1; 
}

void replaceOccurrences(struct Expression exp[], int n, const char *oldVar, const char *newVar) {
    for (int i = 0; i < n; i++) {
        if (strcmp(exp[i].rhs1, oldVar) == 0) {
            strcpy(exp[i].rhs1, newVar);
        }
        if (strcmp(exp[i].rhs2, oldVar) == 0) {
            strcpy(exp[i].rhs2, newVar);
        }
    }
}

void eliminateCommonSubexpressions(struct Expression exp[], int *n) {
    for (int i = 0; i < *n; i++) {
        int index = findCommonSubexpression(exp, i, exp[i]);
        if (index != -1) {
            printf("Common subexpression found: %s = %s %s %s and %s = %s %s %s\n",
                   exp[index].lhs, exp[index].rhs1, exp[index].op, exp[index].rhs2,
                   exp[i].lhs, exp[i].rhs1, exp[i].op, exp[i].rhs2);
            printf("Eliminating %s = %s %s %s and using %s instead\n",
                   exp[i].lhs, exp[i].rhs1, exp[i].op, exp[i].rhs2, exp[index].lhs);
            replaceOccurrences(exp, *n, exp[i].lhs, exp[index].lhs);
            for (int j = i; j < *n - 1; j++) {
                    exp[j] = exp[j + 1];
            }
            (*n)--;
            i--;   
            }
        }
    printf("\nOptimized expressions:\n");
    printf("\nOP\tO1\tO2\tRES\n");
    for (int i = 0; i < *n; i++) {
        printf("%s\t%s\t%s\t%s\n", exp[i].op, exp[i].rhs1, exp[i].rhs2, exp[i].lhs);
    }
}

int main() {
    FILE *file;
    char filename[100];
    struct Expression exp[MAX_EXPRESSIONS];
    int n = 0;
    char line[100];
    printf("Enter the filename: ");
    scanf("%s", filename);
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file %s\n", filename);
        return 1;
    }
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, " %s = %s %s %s", exp[n].lhs, exp[n].rhs1, exp[n].op, exp[n].rhs2) == 4) {
            n++;  
            if (n >= MAX_EXPRESSIONS) {
                printf("Warning: Maximum number of expressions reached.\n");
                break;
            }
        }
    }
    fclose(file);
    if (n == 0) {
        printf("No expressions found in the file.\n");
        return 1;
    }
    eliminateCommonSubexpressions(exp, &n);
    return 0;
}

