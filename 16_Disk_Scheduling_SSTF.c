#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

void sstfDiskScheduling(int requests[], int n, int head, int diskSize);

int main() {
    int n, head, diskSize;
    
    printf("===== SSTF (Shortest Seek Time First) Disk Scheduling Algorithm =====\n\n");
    
    printf("Enter number of disk requests: ");
    scanf("%d", &n);
    
    int requests[n];
    
    printf("\nEnter the disk request queue:\n");
    for(int i = 0; i < n; i++) {
        printf("Request %d: ", i + 1);
        scanf("%d", &requests[i]);
    }
    
    printf("\nEnter initial head position: ");
    scanf("%d", &head);
    
    printf("Enter disk size (max cylinder): ");
    scanf("%d", &diskSize);
    
    sstfDiskScheduling(requests, n, head, diskSize);
    
    return 0;
}

void sstfDiskScheduling(int requests[], int n, int head, int diskSize) {
    bool visited[n];
    int sequence[n];
    int totalSeekTime = 0;
    int currentPosition = head;
    
    // Initialize visited array
    for(int i = 0; i < n; i++) {
        visited[i] = false;
    }
    
    printf("\n\n===== SSTF Disk Scheduling Process =====\n\n");
    printf("Step\tCurrent\tNext\tSeek Distance\n");
    printf("----\t-------\t----\t-------------\n");
    
    for(int i = 0; i < n; i++) {
        int minDistance = INT_MAX;
        int minIndex = -1;
        
        // Find the closest request
        for(int j = 0; j < n; j++) {
            if(!visited[j]) {
                int distance = abs(currentPosition - requests[j]);
                if(distance < minDistance) {
                    minDistance = distance;
                    minIndex = j;
                }
            }
        }
        
        // Service the closest request
        visited[minIndex] = true;
        sequence[i] = requests[minIndex];
        
        printf("%d\t%d\t%d\t%d\n", 
               i + 1, currentPosition, requests[minIndex], minDistance);
        
        totalSeekTime += minDistance;
        currentPosition = requests[minIndex];
    }
    
    // Display Results
    printf("\n\n===== SSTF Scheduling Results =====\n\n");
    
    printf("Request Sequence: %d", head);
    for(int i = 0; i < n; i++) {
        printf(" -> %d", sequence[i]);
    }
    printf("\n");
    
    printf("\nTotal Seek Time: %d\n", totalSeekTime);
    printf("Average Seek Time: %.2f\n", (double)totalSeekTime / n);
    
    // Graphical Representation
    printf("\n===== Graphical Representation =====\n\n");
    printf("Seek Pattern:\n");
    currentPosition = head;
    for(int i = 0; i < n; i++) {
        printf("%d ", currentPosition);
        if(sequence[i] > currentPosition) {
            printf(">>> ");
        } else if(sequence[i] < currentPosition) {
            printf("<<< ");
        } else {
            printf("=== ");
        }
        printf("%d\n", sequence[i]);
        currentPosition = sequence[i];
    }
    
    // Comparison with FCFS
    printf("\n===== Comparison with FCFS =====\n");
    int fcfsSeekTime = 0;
    int fcfsPosition = head;
    for(int i = 0; i < n; i++) {
        fcfsSeekTime += abs(fcfsPosition - requests[i]);
        fcfsPosition = requests[i];
    }
    
    printf("FCFS Total Seek Time: %d\n", fcfsSeekTime);
    printf("SSTF Total Seek Time: %d\n", totalSeekTime);
    printf("Improvement: %d (%.2f%%)\n\n", 
           fcfsSeekTime - totalSeekTime,
           ((fcfsSeekTime - totalSeekTime) * 100.0) / fcfsSeekTime);
}
