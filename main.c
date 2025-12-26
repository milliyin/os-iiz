#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "os_sim.h"

// Global memory algorithm (default to FIRST_FIT)
MemoryAlgorithm current_mem_algo = FIRST_FIT;

void showMainMenu() {
    printHeader("OS SIMULATOR - MAIN MENU");
    printf("    1. Create & Manage Processes\n");
    printf("    2. View Process Table\n");
    printf("    3. Run CPU Scheduler\n");
    printf("    4. View Memory Map\n");
    printf("    5. Exit\n");
    printf("\n    Enter choice: ");
}

void showSchedulerMenu() {
    printf("\n    SELECT SCHEDULING ALGORITHM:\n");
    printf("       1. FCFS (First Come First Serve)\n");
    printf("       2. SJF (Shortest Job First)\n");
    printf("       3. Priority Scheduling\n");
    printf("       4. Round Robin\n");
    printf("\n    Enter choice: ");
}

void showMemoryMenu() {
    printf("\n    SELECT MEMORY ALLOCATION ALGORITHM:\n");
    printf("       1. First Fit\n");
    printf("       2. Best Fit\n");
    printf("       3. Worst Fit\n");
    printf("\n    Enter choice: ");
}

void addProcesses(Process p[], int* n, MemoryBlock blocks[], int* block_count) {
    int num;
    
    clearScreen();
    printHeader("ADD NEW PROCESSES");
    
    printf("How many processes to add? ");
    scanf("%d", &num);
    
    if(*n + num > MAX_PROCESSES) {
        printf("\n[!] Cannot add %d processes. Maximum is %d total.\n", num, MAX_PROCESSES);
        printf("Press Enter to continue...");
        getchar();
        getchar();
        return;
    }
    
    printf("\n");
    showMemoryMenu();
    int mem_algo;
    scanf("%d", &mem_algo);
    
    if(mem_algo < 1 || mem_algo > 3) {
        mem_algo = 1;
    }
    
    // Store the memory algorithm globally
    current_mem_algo = (MemoryAlgorithm)(mem_algo - 1);
    
    for(int i = 0; i < num; i++) {
        int idx = *n;
        p[idx].pid = idx + 1;
        p[idx].state = NEW;
        
        printf("\n--------- Process P%d ---------\n", p[idx].pid);
        printf("Name: ");
        scanf("%s", p[idx].name);
        printf("Arrival Time: ");
        scanf("%d", &p[idx].arrival_time);
        printf("Burst Time: ");
        scanf("%d", &p[idx].burst_time);
        printf("Priority (lower = higher): ");
        scanf("%d", &p[idx].priority);
        printf("Memory Required (KB): ");
        scanf("%d", &p[idx].memory_required);
        
        p[idx].remaining_time = p[idx].burst_time;
        p[idx].waiting_time = 0;
        p[idx].turnaround_time = 0;
        p[idx].completion_time = 0;
        p[idx].response_time = 0;
        p[idx].memory_allocated = 0;
        
        if(allocateMemory(&p[idx], blocks, block_count, (MemoryAlgorithm)(mem_algo - 1))) {
            printf("[+] Memory allocated at location %d\n", p[idx].memory_start);
            p[idx].state = READY;
        } else {
            printf("[!] Failed to allocate memory! Process in NEW state.\n");
        }
        
        (*n)++;
    }
    
    printf("\n[+] %d process(es) added successfully!\n", num);
    printf("Press Enter to continue...");
    getchar();
    getchar();
}

void runScheduler(Process p[], int n, MemoryBlock blocks[], int* block_count) {
    if(n == 0) {
        clearScreen();
        printHeader("CPU SCHEDULER");
        printf("[!] No processes available! Please add processes first.\n\n");
        printf("Press Enter to continue...");
        getchar();
        getchar();
        return;
    }
    
    clearScreen();
    printHeader("CPU SCHEDULER");
    showSchedulerMenu();
    
    int choice;
    scanf("%d", &choice);
    
    int time_quantum = 2;
    if(choice == 4) {
        printf("\nEnter Time Quantum: ");
        scanf("%d", &time_quantum);
    }
    
    clearScreen();
    const char* algo_names[] = {"", "FCFS SCHEDULING", "SJF SCHEDULING", 
                                "PRIORITY SCHEDULING", "ROUND ROBIN SCHEDULING"};
    
    if(choice >= 1 && choice <= 4) {
        printHeader(algo_names[choice]);
        
        printf("[>] Starting execution...\n");
        sleep(1);
        
        switch(choice) {
            case 1:
                fcfs(p, n, blocks, block_count, current_mem_algo);
                break;
            case 2:
                sjf(p, n, blocks, block_count, current_mem_algo);
                break;
            case 3:
                priorityScheduling(p, n, blocks, block_count, current_mem_algo);
                break;
            case 4:
                roundRobin(p, n, time_quantum, blocks, block_count, current_mem_algo);
                break;
        }
        
        printf("\n[+] Execution completed!\n\n");
        
        drawGanttChart(p, n);
        printProcessTable(p, n);
        
        float total_wt = 0, total_tat = 0;
        for(int i = 0; i < n; i++) {
            total_wt += p[i].waiting_time;
            total_tat += p[i].turnaround_time;
        }
        
        printf("\n+--------------------- PERFORMANCE METRICS ---------------------+\n");
        printf("| Average Waiting Time:      %6.2f ms                       |\n", total_wt / n);
        printf("| Average Turnaround Time:   %6.2f ms                       |\n", total_tat / n);
        printf("+---------------------------------------------------------------+\n");
    } else {
        printf("\n[!] Invalid choice!\n");
    }
    
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

int main() {
    Process processes[MAX_PROCESSES];
    MemoryBlock memory_blocks[MAX_PROCESSES * 2];
    int process_count = 0;
    int block_count = 0;
    
    initializeMemory(memory_blocks, &block_count);
    
    int choice;
    
    do {
        clearScreen();
        showMainMenu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                addProcesses(processes, &process_count, memory_blocks, &block_count);
                break;
                
            case 2:
                clearScreen();
                printHeader("PROCESS TABLE");
                if(process_count == 0) {
                    printf("[!] No processes available!\n\n");
                } else {
                    printProcessTable(processes, process_count);
                }
                printf("\nPress Enter to continue...");
                getchar();
                getchar();
                break;
                
            case 3:
                runScheduler(processes, process_count, memory_blocks, &block_count);
                break;
                
            case 4:
                clearScreen();
                printHeader("MEMORY MAP");
                printMemoryMap(memory_blocks, block_count);
                printf("\nPress Enter to continue...");
                getchar();
                getchar();
                break;
                
            case 5:
                clearScreen();
                printHeader("THANK YOU!");
                printf("    [BYE] Exiting OS Simulator...\n\n");
                break;
                
            default:
                printf("\n[!] Invalid choice! Please try again.\n");
                sleep(1);
        }
        
    } while(choice != 5);
    
    return 0;
}