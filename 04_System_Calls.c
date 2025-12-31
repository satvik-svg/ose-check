#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

void displayMenu();
void createChildProcess();
void getProcessId();
void executeCommand();
void waitForChild();
void pipeDemo();

int main() {
    int choice;
    
    while(1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline
        
        switch(choice) {
            case 1:
                createChildProcess();
                break;
            case 2:
                getProcessId();
                break;
            case 3:
                executeCommand();
                break;
            case 4:
                waitForChild();
                break;
            case 5:
                pipeDemo();
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

void displayMenu() {
    printf("\n===== System Calls Menu =====\n");
    printf("1. Create a child process (fork)\n");
    printf("2. getpid() - Display Process ID\n");
    printf("3. exec() - Execute external command\n");
    printf("4. wait() - Parent waits for child\n");
    printf("5. pipe() - Inter-process communication\n");
    printf("6. Exit\n");
}

// Create a child process using fork()
void createChildProcess() {
    printf("\n--- Creating Child Process using fork() ---\n");
    
    pid_t pid = fork();
    
    if(pid < 0) {
        perror("Fork failed");
        return;
    }
    else if(pid == 0) {
        // Child process
        printf("Child Process:\n");
        printf("  Child PID: %d\n", getpid());
        printf("  Parent PID: %d\n", getppid());
        printf("  Child process executing...\n");
        sleep(1);
        printf("  Child process completed!\n");
        exit(0);
    }
    else {
        // Parent process
        printf("Parent Process:\n");
        printf("  Parent PID: %d\n", getpid());
        printf("  Created child with PID: %d\n", pid);
        wait(NULL); // Wait for child to complete
        printf("  Child process has terminated.\n");
    }
}

// Display process ID using getpid()
void getProcessId() {
    printf("\n--- Process Information ---\n");
    printf("Current Process ID (PID): %d\n", getpid());
    printf("Parent Process ID (PPID): %d\n", getppid());
    printf("Process Group ID (PGID): %d\n", getpgid(0));
    printf("User ID (UID): %d\n", getuid());
    printf("Effective User ID (EUID): %d\n", geteuid());
}

// Execute external command using exec()
void executeCommand() {
    printf("\n--- Execute Command using exec() ---\n");
    printf("Enter command to execute: ");
    
    char command[256];
    fgets(command, sizeof(command), stdin);
    command[strcspn(command, "\n")] = 0; // Remove newline
    
    pid_t pid = fork();
    
    if(pid < 0) {
        perror("Fork failed");
        return;
    }
    else if(pid == 0) {
        // Child process
        printf("\nExecuting command: %s\n", command);
        printf("Process ID: %d\n\n", getpid());
        
        // Parse command into arguments
        char *args[10];
        int i = 0;
        args[i] = strtok(command, " ");
        
        while(args[i] != NULL && i < 9) {
            i++;
            args[i] = strtok(NULL, " ");
        }
        
        // Execute command
        execvp(args[0], args);
        
        // If exec fails
        perror("Execution failed");
        exit(1);
    }
    else {
        // Parent process
        int status;
        wait(&status);
        
        if(WIFEXITED(status)) {
            printf("\nCommand exited with code: %d\n", WEXITSTATUS(status));
        }
    }
}

// Demonstrate wait() system call
void waitForChild() {
    printf("\n--- Wait for Child Process ---\n");
    printf("Parent process starting...\n");
    printf("Parent PID: %d\n", getpid());
    
    pid_t pid = fork();
    
    if(pid < 0) {
        perror("Fork failed");
        return;
    }
    else if(pid == 0) {
        // Child process
        printf("\nChild process created with PID: %d\n", getpid());
        printf("Child is working...\n");
        sleep(2); // Simulate work
        printf("Child process completed!\n");
        exit(42); // Exit with code 42
    }
    else {
        // Parent process
        printf("Parent waiting for child to complete...\n");
        
        int status;
        pid_t child_pid = wait(&status);
        
        printf("\nChild process (PID: %d) completed!\n", child_pid);
        
        if(WIFEXITED(status)) {
            printf("Exit code: %d\n", WEXITSTATUS(status));
        }
        
        printf("Parent process resuming...\n");
    }
}

// Demonstrate pipe() for inter-process communication
void pipeDemo() {
    printf("\n--- Pipe Communication Demo ---\n");
    
    int fd[2]; // File descriptors for pipe
    pid_t pid;
    char write_msg[100];
    char read_msg[100];
    
    // Create pipe
    if(pipe(fd) == -1) {
        perror("Pipe failed");
        return;
    }
    
    printf("Enter message to send through pipe: ");
    fgets(write_msg, sizeof(write_msg), stdin);
    write_msg[strcspn(write_msg, "\n")] = 0; // Remove newline
    
    pid = fork();
    
    if(pid < 0) {
        perror("Fork failed");
        return;
    }
    else if(pid == 0) {
        // Child process - Reader
        close(fd[1]); // Close write end
        
        printf("\nChild Process (Reader):\n");
        printf("  Waiting to receive data from pipe...\n");
        
        read(fd[0], read_msg, sizeof(read_msg));
        
        printf("  Received: \"%s\"\n", read_msg);
        printf("  Child PID: %d\n", getpid());
        
        close(fd[0]); // Close read end
        exit(0);
    }
    else {
        // Parent process - Writer
        close(fd[0]); // Close read end
        
        printf("\nParent Process (Writer):\n");
        printf("  Sending: \"%s\"\n", write_msg);
        
        write(fd[1], write_msg, strlen(write_msg) + 1);
        
        printf("  Data sent successfully!\n");
        printf("  Parent PID: %d\n", getpid());
        
        close(fd[1]); // Close write end
        wait(NULL); // Wait for child
        
        printf("\nPipe communication completed successfully!\n");
    }
}
