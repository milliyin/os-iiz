#ifndef OS_SIM_H
#define OS_SIM_H

#define MAX_PROCESSES 10
#define MAX_MEMORY 1024
#define MAX_GANTT 100

typedef enum {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
} ProcessState;

typedef enum {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT
} MemoryAlgorithm;

typedef struct {
    int pid;
    char name[50];
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int memory_required;
    
    int waiting_time;
    int turnaround_time;
    int completion_time;
    int response_time;
    
    int memory_start;
    int memory_allocated;
    
    ProcessState state;
} Process;

typedef struct {
    int start;
    int size;
    int pid;
    int allocated;
} MemoryBlock;

extern int gantt_pid[MAX_GANTT];
extern int gantt_start[MAX_GANTT];
extern int gantt_end[MAX_GANTT];
extern int gantt_count;

void clearScreen();
void printHeader(const char* title);
void printProcessTable(Process p[], int n);
void printMemoryMap(MemoryBlock blocks[], int block_count);
void drawGanttChart(Process p[], int n);

void initializeMemory(MemoryBlock blocks[], int* block_count);
int allocateMemory(Process* p, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo);
void deallocateMemory(int pid, MemoryBlock blocks[], int* block_count);
void tryAllocateWaitingProcesses(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo);

void fcfs(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo);
void sjf(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo);
void priorityScheduling(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo);
void roundRobin(Process p[], int n, int time_quantum, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo);

#endif
