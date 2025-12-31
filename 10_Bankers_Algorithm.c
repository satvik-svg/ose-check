#include <stdio.h>
#include <stdbool.h>

#define MAX 10

void inputMatrices(int n, int m, int allocation[][MAX], int max[][MAX], int available[]);
void calculateNeed(int n, int m, int allocation[][MAX], int max[][MAX], int need[][MAX]);
void printMatrix(int matrix[][MAX], int n, int m, char* name);
bool isSafe(int n, int m, int allocation[][MAX], int need[][MAX], int available[], int safeSeq[]);
void checkRequest(int process, int request[], int n, int m, int need[][MAX], 
                  int allocation[][MAX], int available[]);

int main() {
    int n, m;
    int allocation[MAX][MAX], max[MAX][MAX], need[MAX][MAX];
    int available[MAX];
    int safeSeq[MAX];
    
    printf("===== Banker's Algorithm for Deadlock Avoidance =====\n\n");
    
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    printf("Enter number of resource types: ");
    scanf("%d", &m);
    
    inputMatrices(n, m, allocation, max, available);
    calculateNeed(n, m, allocation, max, need);
    
    printf("\n\n===== Current System State =====\n\n");
    printMatrix(allocation, n, m, "Allocation");
    printMatrix(max, n, m, "Maximum");
    printMatrix(need, n, m, "Need");
    
    printf("\nAvailable Resources: ");
    for(int i = 0; i < m; i++) {
        printf("%d ", available[i]);
    }
    printf("\n");
    
    if(isSafe(n, m, allocation, need, available, safeSeq)) {
        printf("\n\n===== Result =====\n");
        printf("System is in SAFE state!\n");
        printf("Safe Sequence: ");
        for(int i = 0; i < n; i++) {
            printf("P%d", safeSeq[i]);
            if(i < n - 1) printf(" -> ");
        }
        printf("\n\n");
        
        // Resource Request
        int choice;
        printf("\n===== Resource Request =====\n");
        printf("Do you want to check a resource request? (1=Yes, 0=No): ");
        scanf("%d", &choice);
        
        if(choice == 1) {
            int processNum;
            int request[MAX];
            
            printf("Enter process number (0 to %d): ", n - 1);
            scanf("%d", &processNum);
            
            printf("Enter request for process P%d:\n", processNum);
            for(int i = 0; i < m; i++) {
                printf("  Resource R%d: ", i);
                scanf("%d", &request[i]);
            }
            
            checkRequest(processNum, request, n, m, need, allocation, available);
        }
    } else {
        printf("\n\nSystem is in UNSAFE state!\n");
        printf("Deadlock may occur!\n\n");
    }
    
    return 0;
}

void inputMatrices(int n, int m, int allocation[][MAX], int max[][MAX], int available[]) {
    printf("\nEnter Allocation Matrix:\n");
    for(int i = 0; i < n; i++) {
        printf("Process P%d:\n", i);
        for(int j = 0; j < m; j++) {
            printf("  Resource R%d: ", j);
            scanf("%d", &allocation[i][j]);
        }
    }
    
    printf("\nEnter Maximum Matrix:\n");
    for(int i = 0; i < n; i++) {
        printf("Process P%d:\n", i);
        for(int j = 0; j < m; j++) {
            printf("  Resource R%d: ", j);
            scanf("%d", &max[i][j]);
        }
    }
    
    printf("\nEnter Available Resources:\n");
    for(int i = 0; i < m; i++) {
        printf("Resource R%d: ", i);
        scanf("%d", &available[i]);
    }
}

void calculateNeed(int n, int m, int allocation[][MAX], int max[][MAX], int need[][MAX]) {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }
}

void printMatrix(int matrix[][MAX], int n, int m, char* name) {
    printf("\n%s Matrix:\n", name);
    printf("      ");
    for(int i = 0; i < m; i++) {
        printf("R%d  ", i);
    }
    printf("\n");
    
    for(int i = 0; i < n; i++) {
        printf("P%d    ", i);
        for(int j = 0; j < m; j++) {
            printf("%d   ", matrix[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int n, int m, int allocation[][MAX], int need[][MAX], int available[], int safeSeq[]) {
    bool finished[MAX] = {false};
    int work[MAX];
    int count = 0;
    
    for(int i = 0; i < m; i++) {
        work[i] = available[i];
    }
    
    printf("\n===== Safety Algorithm =====\n\n");
    
    while(count < n) {
        bool found = false;
        
        for(int i = 0; i < n; i++) {
            if(!finished[i]) {
                bool canAllocate = true;
                
                for(int j = 0; j < m; j++) {
                    if(need[i][j] > work[j]) {
                        canAllocate = false;
                        break;
                    }
                }
                
                if(canAllocate) {
                    printf("Process P%d can be allocated. Work: [", i);
                    for(int j = 0; j < m; j++) {
                        work[j] += allocation[i][j];
                        printf("%d", work[j]);
                        if(j < m - 1) printf(", ");
                    }
                    printf("]\n");
                    
                    safeSeq[count++] = i;
                    finished[i] = true;
                    found = true;
                }
            }
        }
        
        if(!found) {
            return false;
        }
    }
    
    return true;
}

void checkRequest(int process, int request[], int n, int m, int need[][MAX], 
                  int allocation[][MAX], int available[]) {
    // Check if request <= need
    for(int i = 0; i < m; i++) {
        if(request[i] > need[process][i]) {
            printf("\nError: Request exceeds maximum need!\n");
            return;
        }
    }
    
    // Check if request <= available
    for(int i = 0; i < m; i++) {
        if(request[i] > available[i]) {
            printf("\nProcess must wait. Resources not available!\n");
            return;
        }
    }
    
    printf("\nRequest can be granted!\n");
}
