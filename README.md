# Operating System Practicals

This repository contains 16 OS practicals implemented in various formats as per requirements.

## File Structure

### Practical 1: Basics of Operating Systems and Linux Commands
- **File:** `01_Basics_Of_OS_Linux_Commands.md`
- **Type:** Markdown documentation
- **Description:** Complete list of Linux commands with examples

### Practical 2: VI Editor
- **File:** `02_VI_Editor_Commands.md`
- **Type:** Markdown documentation
- **Description:** Comprehensive VI editor commands reference

### Practical 3: Shell Scripting
- **Files:**
  - `03_1_display_user_datetime.sh` - Display username and date/time
  - `03_2_read_user_input.sh` - Read and display user input
  - `03_3_calculator.sh` - Arithmetic calculator
- **Type:** Bash scripts
- **How to run:**
  ```bash
  chmod +x 03_*.sh
  ./03_1_display_user_datetime.sh
  ./03_2_read_user_input.sh
  ./03_3_calculator.sh
  ```

### Practical 4: System Calls
- **File:** `04_System_Calls.c`
- **Type:** C program
- **Description:** fork(), getpid(), exec(), wait(), pipe()
- **Compile & Run:**
  ```bash
  gcc 04_System_Calls.c -o 04_System_Calls
  ./04_System_Calls
  ```

### Practical 5: FCFS Scheduling
- **File:** `05_FCFS_Scheduling.c`
- **Compile & Run:**
  ```bash
  gcc 05_FCFS_Scheduling.c -o 05_FCFS_Scheduling
  ./05_FCFS_Scheduling
  ```

### Practical 6: SJF Scheduling
- **File:** `06_SJF_Scheduling.c`
- **Compile & Run:**
  ```bash
  gcc 06_SJF_Scheduling.c -o 06_SJF_Scheduling
  ./06_SJF_Scheduling
  ```

### Practical 7: Round Robin Scheduling
- **File:** `07_Round_Robin_Scheduling.c`
- **Compile & Run:**
  ```bash
  gcc 07_Round_Robin_Scheduling.c -o 07_Round_Robin_Scheduling
  ./07_Round_Robin_Scheduling
  ```

### Practical 8: Priority Scheduling
- **File:** `08_Priority_Scheduling.c`
- **Compile & Run:**
  ```bash
  gcc 08_Priority_Scheduling.c -o 08_Priority_Scheduling
  ./08_Priority_Scheduling
  ```

### Practical 9: SRTF Scheduling
- **File:** `09_SRTF_Scheduling.c`
- **Compile & Run:**
  ```bash
  gcc 09_SRTF_Scheduling.c -o 09_SRTF_Scheduling
  ./09_SRTF_Scheduling
  ```

### Practical 10: Banker's Algorithm (Deadlock Avoidance)
- **File:** `10_Bankers_Algorithm.c`
- **Compile & Run:**
  ```bash
  gcc 10_Bankers_Algorithm.c -o 10_Bankers_Algorithm
  ./10_Bankers_Algorithm
  ```

### Practical 11: Memory Allocation - First Fit
- **File:** `11_Memory_First_Fit.c`
- **Compile & Run:**
  ```bash
  gcc 11_Memory_First_Fit.c -o 11_Memory_First_Fit
  ./11_Memory_First_Fit
  ```

### Practical 12: Memory Allocation - Best Fit
- **File:** `12_Memory_Best_Fit.c`
- **Compile & Run:**
  ```bash
  gcc 12_Memory_Best_Fit.c -o 12_Memory_Best_Fit
  ./12_Memory_Best_Fit
  ```

### Practical 13: Memory Allocation - Worst Fit
- **File:** `13_Memory_Worst_Fit.c`
- **Compile & Run:**
  ```bash
  gcc 13_Memory_Worst_Fit.c -o 13_Memory_Worst_Fit
  ./13_Memory_Worst_Fit
  ```

### Practical 14: Page Replacement - FIFO
- **File:** `14_Page_Replacement_FIFO.c`
- **Compile & Run:**
  ```bash
  gcc 14_Page_Replacement_FIFO.c -o 14_Page_Replacement_FIFO
  ./14_Page_Replacement_FIFO
  ```

### Practical 15: Page Replacement - Optimal
- **File:** `15_Page_Replacement_Optimal.c`
- **Compile & Run:**
  ```bash
  gcc 15_Page_Replacement_Optimal.c -o 15_Page_Replacement_Optimal
  ./15_Page_Replacement_Optimal
  ```

### Practical 16: Disk Scheduling - SSTF
- **File:** `16_Disk_Scheduling_SSTF.c`
- **Compile & Run:**
  ```bash
  gcc 16_Disk_Scheduling_SSTF.c -o 16_Disk_Scheduling_SSTF
  ./16_Disk_Scheduling_SSTF
  ```

## Compile All C Programs at Once

```bash
# Compile all C programs
gcc 04_System_Calls.c -o 04_System_Calls
gcc 05_FCFS_Scheduling.c -o 05_FCFS_Scheduling
gcc 06_SJF_Scheduling.c -o 06_SJF_Scheduling
gcc 07_Round_Robin_Scheduling.c -o 07_Round_Robin_Scheduling
gcc 08_Priority_Scheduling.c -o 08_Priority_Scheduling
gcc 09_SRTF_Scheduling.c -o 09_SRTF_Scheduling
gcc 10_Bankers_Algorithm.c -o 10_Bankers_Algorithm
gcc 11_Memory_First_Fit.c -o 11_Memory_First_Fit
gcc 12_Memory_Best_Fit.c -o 12_Memory_Best_Fit
gcc 13_Memory_Worst_Fit.c -o 13_Memory_Worst_Fit
gcc 14_Page_Replacement_FIFO.c -o 14_Page_Replacement_FIFO
gcc 15_Page_Replacement_Optimal.c -o 15_Page_Replacement_Optimal
gcc 16_Disk_Scheduling_SSTF.c -o 16_Disk_Scheduling_SSTF
```

## Make Shell Scripts Executable

```bash
chmod +x 03_*.sh
```

## Notes

- All C programs are interactive and will prompt for input
- Bash scripts require `bc` calculator utility (usually pre-installed on Linux)
- For macOS users, ensure you have Xcode Command Line Tools installed for GCC compiler
- System Calls program requires Unix/Linux environment (may not work properly on Windows)

## Requirements

- **GCC Compiler** for C programs
- **Bash Shell** for shell scripts
- **bc** utility for calculator script
- **Unix/Linux environment** for system calls

## Sample Inputs

### FCFS Example:
```
Number of processes: 3
Process 1: AT=0, BT=4
Process 2: AT=1, BT=3
Process 3: AT=2, BT=1
```

### Banker's Algorithm Example:
```
Processes: 3
Resources: 3
Allocation: [[0,1,0],[2,0,0],[3,0,2]]
Maximum: [[7,5,3],[3,2,2],[9,0,2]]
Available: [3,3,2]
```

### Memory Allocation Example:
```
Blocks: 4
Block sizes: 100, 500, 200, 300
Processes: 4
Process sizes: 212, 417, 112, 426
```

## Author
Created for Operating System Practicals

## License
Free to use for educational purposes
