#include <stdio.h>
#include <string.h>
#include "os_sim.h"

int gantt_pid[MAX_GANTT];
int gantt_start[MAX_GANTT];
int gantt_end[MAX_GANTT];
int gantt_count = 0;

void clearScreen() {
    printf("\033[H\033[J");
    fflush(stdout);
}

void printHeader(const char* title) {
    printf("\n");
    printf("===============================================================\n");
    printf("           %s\n", title);
    printf("===============================================================\n\n");
}

const char* getStateName(ProcessState state) {
    switch(state) {
        case NEW: return "NEW";
        case READY: return "READY";
        case RUNNING: return "RUNNING";
        case WAITING: return "WAITING";
        case TERMINATED: return "DONE";
        default: return "UNKNOWN";
    }
}

void printProcessTable(Process p[], int n) {
    printf("\n+----------------------- PROCESS TABLE ------------------------+\n");
    printf("| PID |   Name   | State |  AT |  BT | Pri | Mem |  WT | TAT |  CT | Mem@ |\n");
    printf("+-----+----------+-------+-----+-----+-----+-----+-----+-----+-----+------+\n");
    
    for(int i = 0; i < n; i++) {
        printf("| %3d | %-8s | %-5s | %3d | %3d | %3d | %3d | %3d | %3d | %3d |",
               p[i].pid,
               p[i].name,
               getStateName(p[i].state),
               p[i].arrival_time,
               p[i].burst_time,
               p[i].priority,
               p[i].memory_required,
               p[i].waiting_time,
               p[i].turnaround_time,
               p[i].completion_time);
        
        if(p[i].memory_allocated) {
            printf(" %4d |\n", p[i].memory_start);
        } else {
            printf("  --  |\n");
        }
    }
    
    printf("+-----+----------+-------+-----+-----+-----+-----+-----+-----+-----+------+\n");
    printf("\nLegend: AT=Arrival, BT=Burst, Pri=Priority, Mem=Memory(KB), \n");
    printf("        WT=Wait, TAT=Turnaround, CT=Completion, Mem@=Location\n");
}

void printMemoryMap(MemoryBlock blocks[], int block_count) {
    printf("\n+---------------- MEMORY MAP (Total: %d KB) -----------------+\n", MAX_MEMORY);
    printf("| Block |  Start  |  Size   |  Status  | Process                  |\n");
    printf("+-------+---------+---------+----------+--------------------------+\n");
    
    for(int i = 0; i < block_count; i++) {
        printf("|  %2d   |  %4d   |  %4d   |", i + 1, blocks[i].start, blocks[i].size);
        
        if(blocks[i].allocated) {
            printf("   USED   | PID %d                    |\n", blocks[i].pid);
        } else {
            printf("   FREE   | --                       |\n");
        }
    }
    
    printf("+-------+---------+---------+----------+--------------------------+\n");
}

void drawGanttChart(Process p[], int n) {
    (void)n;
    
    printf("\n+==================== GANTT CHART ====================+\n");
    
    if(gantt_count == 0) {
        printf("|              No execution yet                       |\n");
        printf("+=====================================================+\n");
        return;
    }
    
    printf("| ");
    for(int i = 0; i < gantt_count; i++) {
        printf(" %s ", p[gantt_pid[i]].name);
        if(i < gantt_count - 1) printf("|");
    }
    printf(" |\n");
    
    printf("| ");
    for(int i = 0; i < gantt_count; i++) {
        printf("%d", gantt_start[i]);
        
        int spaces = strlen(p[gantt_pid[i]].name) + 2;
        int end_len = snprintf(NULL, 0, "%d", gantt_end[i]);
        
        for(int j = 0; j < spaces - end_len; j++) {
            printf(" ");
        }
        
        if(i == gantt_count - 1) {
            printf("%d", gantt_end[i]);
        }
    }
    printf(" |\n");
    
    printf("+=====================================================+\n");
}
