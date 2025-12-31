#include <stdio.h>
#include <limits.h>

typedef struct {
    int pid;
    int at;  // arrival time
    int bt;  // burst time
    int rt;  // remaining time
    int ct;  // completion time
    int tat; // turnaround time
    int wt;  // waiting time
} Process;

void calculateSRTF(Process proc[], int n);
void displayResults(Process proc[], int n);

int main() {
    int n;
    
    printf("===== SRTF (Shortest Remaining Time First) Scheduling Algorithm =====\n");
    printf("(Preemptive version of SJF)\n\n");
    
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
        proc[i].rt = proc[i].bt;
    }
    
    // Calculate SRTF
    calculateSRTF(proc, n);
    
    // Display results
    displayResults(proc, n);
    
    return 0;
}

void calculateSRTF(Process proc[], int n) {
    int currentTime = 0;
    int completed = 0;
    int minRemaining;
    int shortest = -1;
    int finishTime;
    
    printf("\n\n===== SRTF Scheduling Process =====\n\n");
    
    while(completed != n) {
        minRemaining = INT_MAX;
        shortest = -1;
        
        // Find process with minimum remaining time among arrived processes
        for(int i = 0; i < n; i++) {
            if(proc[i].at <= currentTime && proc[i].rt > 0) {
                if(proc[i].rt < minRemaining || 
                   (proc[i].rt == minRemaining && proc[i].at < proc[shortest].at)) {
                    minRemaining = proc[i].rt;
                    shortest = i;
                }
            }
        }
        
        if(shortest == -1) {
            currentTime++;
            continue;
        }
        
        // Execute the process for 1 time unit
        proc[shortest].rt--;
        currentTime++;
        
        // If process completes
        if(proc[shortest].rt == 0) {
            completed++;
            finishTime = currentTime;
            proc[shortest].ct = finishTime;
            proc[shortest].tat = proc[shortest].ct - proc[shortest].at;
            proc[shortest].wt = proc[shortest].tat - proc[shortest].bt;
            
            printf("Process P%d completed at time %d\n", proc[shortest].pid, finishTime);
        }
    }
}

void displayResults(Process proc[], int n) {
    float totalTAT = 0, totalWT = 0;
    
    printf("\n\n===== SRTF Scheduling Results =====\n\n");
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
    printf("Average Waiting Time: %.2f\n\n", totalWT / n);
}
