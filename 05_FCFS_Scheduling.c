#include <stdio.h>

typedef struct {
    int pid;
    int at;  // arrival time
    int bt;  // burst time
    int ct;  // completion time
    int tat; // turnaround time
    int wt;  // waiting time
} Process;

void sortByArrival(Process proc[], int n);
void calculateTimes(Process proc[], int n);
void displayResults(Process proc[], int n);
void displayGanttChart(Process proc[], int n);

int main() {
    int n;
    
    printf("===== FCFS (First Come First Serve) Scheduling Algorithm =====\n\n");
    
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
    
    // Sort by arrival time
    sortByArrival(proc, n);
    
    // Calculate times
    calculateTimes(proc, n);
    
    // Display results
    displayResults(proc, n);
    
    // Display Gantt chart
    displayGanttChart(proc, n);
    
    return 0;
}

void sortByArrival(Process proc[], int n) {
    Process temp;
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(proc[j].at > proc[j + 1].at) {
                temp = proc[j];
                proc[j] = proc[j + 1];
                proc[j + 1] = temp;
            }
        }
    }
}

void calculateTimes(Process proc[], int n) {
    int currentTime = 0;
    float totalTAT = 0, totalWT = 0;
    
    for(int i = 0; i < n; i++) {
        if(currentTime < proc[i].at) {
            currentTime = proc[i].at;
        }
        currentTime += proc[i].bt;
        proc[i].ct = currentTime;
        proc[i].tat = proc[i].ct - proc[i].at;
        proc[i].wt = proc[i].tat - proc[i].bt;
        
        totalTAT += proc[i].tat;
        totalWT += proc[i].wt;
    }
}

void displayResults(Process proc[], int n) {
    float totalTAT = 0, totalWT = 0;
    
    printf("\n\n===== FCFS Scheduling Results =====\n\n");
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
}

void displayGanttChart(Process proc[], int n) {
    int currentTime = 0;
    
    printf("\n===== Gantt Chart =====\n");
    printf("|");
    for(int i = 0; i < n; i++) {
        printf(" P%d |", proc[i].pid);
    }
    printf("\n");
    
    printf("0");
    for(int i = 0; i < n; i++) {
        if(currentTime < proc[i].at) {
            currentTime = proc[i].at;
        }
        currentTime += proc[i].bt;
        printf("    %d", currentTime);
    }
    printf("\n\n");
}
