#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

typedef struct {
    int pid;
    int at;  // arrival time
    int bt;  // burst time
    int ct;  // completion time
    int tat; // turnaround time
    int wt;  // waiting time
} Process;

void calculateSJF(Process proc[], int n);
void displayResults(Process proc[], int n);

int main() {
    int n;
    
    printf("===== SJF (Shortest Job First) Scheduling Algorithm =====\n\n");
    
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    Process proc[n];
    
    // Input process details
    for(int i = 0; i < n; i++) {
        printf("\nProcess %d:\n", i + 1);
        proc[i].pid = i + 1;
        printf("  Arrival Time: ");
        scanf("%d", &proc[i].at);
        printf("  Burst Time: ");
        scanf("%d", &proc[i].bt);
    }
    
    // Calculate SJF
    calculateSJF(proc, n);
    
    // Display results
    displayResults(proc, n);
    
    return 0;
}

void calculateSJF(Process proc[], int n) {
    bool completed[n];
    int currentTime = 0;
    int completedCount = 0;
    
    for(int i = 0; i < n; i++) {
        completed[i] = false;
    }
    
    printf("\n\n===== SJF Allocation =====\n\n");
    
    while(completedCount < n) {
        int minBurst = INT_MAX;
        int shortestJob = -1;
        
        // Find process with shortest burst time that has arrived
        for(int i = 0; i < n; i++) {
            if(!completed[i] && proc[i].at <= currentTime) {
                if(proc[i].bt < minBurst || 
                   (proc[i].bt == minBurst && proc[i].at < proc[shortestJob].at)) {
                    minBurst = proc[i].bt;
                    shortestJob = i;
                }
            }
        }
        
        if(shortestJob == -1) {
            currentTime++;
        } else {
            printf("Process P%d (Size: %d) -> Executed at time %d\n", 
                   proc[shortestJob].pid, proc[shortestJob].bt, currentTime);
            
            currentTime += proc[shortestJob].bt;
            proc[shortestJob].ct = currentTime;
            proc[shortestJob].tat = proc[shortestJob].ct - proc[shortestJob].at;
            proc[shortestJob].wt = proc[shortestJob].tat - proc[shortestJob].bt;
            completed[shortestJob] = true;
            completedCount++;
        }
    }
}

void displayResults(Process proc[], int n) {
    float totalTAT = 0, totalWT = 0;
    
    printf("\n\n===== SJF Scheduling Results =====\n\n");
    printf("Process\tAT\tBT\tCT\tTAT\tWT\n");
    printf("-------\t--\t--\t--\t---\t--\n");
    
    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", 
               proc[i].pid, proc[i].at, proc[i].bt, 
               proc[i].ct, proc[i].tat, proc[i].wt);
        totalTAT += proc[i].tat;
        totalWT += proc[i].wt;
    }
    
    printf("\n---------------------------------------\n");
    printf("Average Turnaround Time: %.2f\n", totalTAT / n);
    printf("Average Waiting Time: %.2f\n", totalWT / n);
    printf("\n");
}
