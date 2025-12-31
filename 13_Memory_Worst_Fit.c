#include <stdio.h>

void worstFit(int blockSize[], int m, int processSize[], int n);

int main() {
    int m, n;
    
    printf("===== Worst Fit Memory Allocation Algorithm =====\n\n");
    
    printf("Enter number of memory blocks: ");
    scanf("%d", &m);
    
    int blockSize[m], originalBlockSize[m];
    
    printf("\nEnter size of each block:\n");
    for(int i = 0; i < m; i++) {
        printf("Block %d: ", i + 1);
        scanf("%d", &blockSize[i]);
        originalBlockSize[i] = blockSize[i];
    }
    
    printf("\nEnter number of processes: ");
    scanf("%d", &n);
    
    int processSize[n];
    
    printf("\nEnter size of each process:\n");
    for(int i = 0; i < n; i++) {
        printf("Process %d: ", i + 1);
        scanf("%d", &processSize[i]);
    }
    
    worstFit(blockSize, m, processSize, n);
    
    return 0;
}

void worstFit(int blockSize[], int m, int processSize[], int n) {
    int allocation[n];
    int originalBlockSize[m];
    
    // Copy original block sizes
    for(int i = 0; i < m; i++) {
        originalBlockSize[i] = blockSize[i];
    }
    
    // Initialize allocation array
    for(int i = 0; i < n; i++) {
        allocation[i] = -1;
    }
    
    printf("\n\n===== Worst Fit Allocation =====\n\n");
    
    // Worst Fit Algorithm
    for(int i = 0; i < n; i++) {
        int worstIdx = -1;
        int maxDifference = -1;
        
        // Find the worst fit block
        for(int j = 0; j < m; j++) {
            if(blockSize[j] >= processSize[i]) {
                int difference = blockSize[j] - processSize[i];
                if(difference > maxDifference) {
                    maxDifference = difference;
                    worstIdx = j;
                }
            }
        }
        
        if(worstIdx != -1) {
            allocation[i] = worstIdx;
            blockSize[worstIdx] -= processSize[i];
            
            printf("Process %d (Size: %d) -> Block %d (Remaining: %d, Fragmentation: %d)\n",
                   i + 1, processSize[i], worstIdx + 1, blockSize[worstIdx], maxDifference);
        } else {
            printf("Process %d (Size: %d) -> Not Allocated\n", i + 1, processSize[i]);
        }
    }
    
    // Display Results
    printf("\n\n===== Allocation Results =====\n\n");
    printf("Process\tSize\tBlock\tBlock Size\tFragmentation\n");
    printf("-------\t----\t-----\t----------\t-------------\n");
    
    int totalFragmentation = 0;
    int allocatedProcesses = 0;
    
    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t", i + 1, processSize[i]);
        
        if(allocation[i] != -1) {
            int fragmentation = originalBlockSize[allocation[i]] - processSize[i];
            
            // Check if this is the first allocation to this block
            int isFirstAllocation = 1;
            for(int k = 0; k < i; k++) {
                if(allocation[k] == allocation[i]) {
                    isFirstAllocation = 0;
                    break;
                }
            }
            
            printf("B%d\t%d\t\t", allocation[i] + 1, originalBlockSize[allocation[i]]);
            if(isFirstAllocation) {
                printf("%d\n", fragmentation);
                totalFragmentation += fragmentation;
            } else {
                printf("Shared\n");
            }
            allocatedProcesses++;
        } else {
            printf("N/A\tN/A\t\tN/A\n");
        }
    }
    
    printf("\n---------------------------------------\n");
    printf("Total Processes: %d\n", n);
    printf("Allocated: %d\n", allocatedProcesses);
    printf("Not Allocated: %d\n", n - allocatedProcesses);
    printf("Total Internal Fragmentation: %d\n", totalFragmentation);
    
    printf("\n===== Remaining Block Sizes =====\n");
    for(int i = 0; i < m; i++) {
        printf("Block %d: %d / %d\n", i + 1, blockSize[i], originalBlockSize[i]);
    }
    printf("\n");
}
