#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

typedef struct {
    int pid;
    int at;       // arrival time
    int bt;       // burst time
    int priority; // priority (lower number = higher priority)
    int ct;       // completion time
    int tat;      // turnaround time
    int wt;       // waiting time
} Process;

void calculatePriority(Process proc[], int n);
void displayResults(Process proc[], int n);

int main() {
    int n;
    
    printf("===== Priority Scheduling Algorithm =====\n");
    printf("Note: Lower priority number = Higher priority\n\n");
    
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
        printf("  Priority: ");
        scanf("%d", &proc[i].priority);
    }
    
    // Calculate Priority Scheduling
    calculatePriority(proc, n);
    
    // Display results
    displayResults(proc, n);
    
    return 0;
}

void calculatePriority(Process proc[], int n) {
    bool completed[n];
    int currentTime = 0;
    int completedCount = 0;
    
    for(int i = 0; i < n; i++) {
        completed[i] = false;
    }
    
    printf("\n\n===== Priority Scheduling Execution =====\n\n");
    
    while(completedCount < n) {
        int highestPriority = INT_MAX;
        int selectedProcess = -1;
        
        // Find process with highest priority (lowest number) that has arrived
        for(int i = 0; i < n; i++) {
            if(!completed[i] && proc[i].at <= currentTime) {
                if(proc[i].priority < highestPriority || 
                   (proc[i].priority == highestPriority && proc[i].at < proc[selectedProcess].at)) {
                    highestPriority = proc[i].priority;
                    selectedProcess = i;
                }
            }
        }
        
        if(selectedProcess == -1) {
            currentTime++;
        } else {
            printf("Process P%d (Priority: %d) -> Executed at time %d\n", 
                   proc[selectedProcess].pid, proc[selectedProcess].priority, currentTime);
            
            currentTime += proc[selectedProcess].bt;
            proc[selectedProcess].ct = currentTime;
            proc[selectedProcess].tat = proc[selectedProcess].ct - proc[selectedProcess].at;
            proc[selectedProcess].wt = proc[selectedProcess].tat - proc[selectedProcess].bt;
            completed[selectedProcess] = true;
            completedCount++;
        }
    }
}

void displayResults(Process proc[], int n) {
    float totalTAT = 0, totalWT = 0;
    
    printf("\n\n===== Priority Scheduling Results =====\n\n");
    printf("Process\tAT\tBT\tPriority\tCT\tTAT\tWT\n");
    printf("-------\t--\t--\t--------\t--\t---\t--\n");
    
    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\t%d\n", 
               proc[i].pid, proc[i].at, proc[i].bt, proc[i].priority,
               proc[i].ct, proc[i].tat, proc[i].wt);
        totalTAT += proc[i].tat;
        totalWT += proc[i].wt;
    }
    
    printf("\n---------------------------------------\n");
    printf("Average Turnaround Time: %.2f\n", totalTAT / n);
    printf("Average Waiting Time: %.2f\n\n", totalWT / n);
}
