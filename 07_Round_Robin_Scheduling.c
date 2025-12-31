#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int pid;
    int at;  // arrival time
    int bt;  // burst time
    int rt;  // remaining time
    int ct;  // completion time
    int tat; // turnaround time
    int wt;  // waiting time
} Process;

void calculateRR(Process proc[], int n, int quantum);
void displayResults(Process proc[], int n, int quantum);

int main() {
    int n, quantum;
    
    printf("===== Round Robin Scheduling Algorithm =====\n\n");
    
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
    
    printf("\nEnter Time Quantum: ");
    scanf("%d", &quantum);
    
    // Calculate Round Robin
    calculateRR(proc, n, quantum);
    
    // Display results
    displayResults(proc, n, quantum);
    
    return 0;
}

void calculateRR(Process proc[], int n, int quantum) {
    int currentTime = 0;
    int completed = 0;
    int queue[100];
    int front = 0, rear = 0;
    bool inQueue[n];
    
    for(int i = 0; i < n; i++) {
        inQueue[i] = false;
    }
    
    // Sort by arrival time
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(proc[j].at > proc[j + 1].at) {
                Process temp = proc[j];
                proc[j] = proc[j + 1];
                proc[j + 1] = temp;
            }
        }
    }
    
    printf("\n===== Round Robin Execution =====\n\n");
    
    // Add first process to queue
    queue[rear++] = 0;
    inQueue[0] = true;
    int nextProcess = 1;
    
    while(completed < n) {
        if(front == rear) {
            if(nextProcess < n) {
                currentTime = proc[nextProcess].at;
                queue[rear++] = nextProcess;
                inQueue[nextProcess] = true;
                nextProcess++;
            }
            continue;
        }
        
        int idx = queue[front++];
        
        if(proc[idx].rt <= 0) continue;
        
        int executeTime = (proc[idx].rt > quantum) ? quantum : proc[idx].rt;
        
        printf("P%d executes from %d to %d\n", 
               proc[idx].pid, currentTime, currentTime + executeTime);
        
        currentTime += executeTime;
        proc[idx].rt -= executeTime;
        
        // Add newly arrived processes
        while(nextProcess < n && proc[nextProcess].at <= currentTime) {
            if(!inQueue[nextProcess]) {
                queue[rear++] = nextProcess;
                inQueue[nextProcess] = true;
            }
            nextProcess++;
        }
        
        if(proc[idx].rt == 0) {
            proc[idx].ct = currentTime;
            proc[idx].tat = proc[idx].ct - proc[idx].at;
            proc[idx].wt = proc[idx].tat - proc[idx].bt;
            completed++;
        } else {
            queue[rear++] = idx;
        }
    }
}

void displayResults(Process proc[], int n, int quantum) {
    float totalTAT = 0, totalWT = 0;
    
    printf("\n\n===== Round Robin Scheduling Results =====\n");
    printf("Time Quantum: %d\n\n", quantum);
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
