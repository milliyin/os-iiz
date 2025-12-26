#include <stdio.h>
#include <unistd.h>
#include "os_sim.h"

void fcfs(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo) {
    int time = 0;
    gantt_count = 0;
    int executed[MAX_PROCESSES] = {0};  // Track which processes have been executed
    
    while(1) {
        // Find next process to execute (not executed, has memory, earliest arrival)
        int idx = -1;
        int earliest_arrival = 999999;
        
        for(int i = 0; i < n; i++) {
            if(!executed[i] && p[i].memory_allocated && p[i].arrival_time < earliest_arrival) {
                earliest_arrival = p[i].arrival_time;
                idx = i;
            }
        }
        
        // If no process found, check if any processes are still waiting for memory
        if(idx == -1) {
            int waiting_for_memory = 0;
            for(int i = 0; i < n; i++) {
                if(!executed[i] && p[i].state == NEW) {
                    waiting_for_memory = 1;
                    break;
                }
            }
            
            if(!waiting_for_memory) {
                break;  // All done
            } else {
                // No process to execute but some are waiting - shouldn't happen in FCFS
                // since we execute in order, but let's be safe
                break;
            }
        }
        
        // Execute the selected process
        if(time < p[idx].arrival_time) {
            time = p[idx].arrival_time;
        }
        
        p[idx].state = RUNNING;
        
        clearScreen();
        printHeader("FCFS SCHEDULING");
        printf("CPU executing %s (PID %d)\n", p[idx].name, p[idx].pid);
        
        gantt_pid[gantt_count] = idx;
        gantt_start[gantt_count] = time;
        
        time += p[idx].burst_time;
        
        gantt_end[gantt_count] = time;
        gantt_count++;
        
        drawGanttChart(p, n);
        sleep(1);
        
        p[idx].completion_time = time;
        p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;
        p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
        p[idx].response_time = gantt_start[gantt_count - 1] - p[idx].arrival_time;
        p[idx].state = TERMINATED;
        executed[idx] = 1;
        
        // Deallocate memory and try to allocate to waiting processes
        deallocateMemory(p[idx].pid, blocks, block_count);
        tryAllocateWaitingProcesses(p, n, blocks, block_count, algo);
    }
}

void sjf(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo) {
    int time = 0;
    int visited[MAX_PROCESSES] = {0};
    gantt_count = 0;
    
    // Find earliest arrival time among ALL processes (even those without memory yet)
    int min_arrival = 999999;
    for(int i = 0; i < n; i++) {
        if(p[i].arrival_time < min_arrival) {
            min_arrival = p[i].arrival_time;
        }
    }
    
    // Start at earliest arrival
    if(min_arrival != 999999) {
        time = min_arrival;
    }
    
    while(1) {
        int idx = -1;
        int min_burst = 999999;
        
        // Find shortest job that has arrived and has memory
        for(int i = 0; i < n; i++) {
            if(!visited[i] && p[i].memory_allocated && p[i].arrival_time <= time && p[i].burst_time < min_burst) {
                min_burst = p[i].burst_time;
                idx = i;
            }
        }
        
        // If no process found
        if(idx == -1) {
            // Check if all processes are done or waiting for memory
            int all_done = 1;
            for(int i = 0; i < n; i++) {
                if(!visited[i]) {
                    all_done = 0;
                    // If process hasn't arrived yet or is waiting for memory, increment time
                    if(p[i].arrival_time > time || p[i].state == NEW) {
                        // Keep checking
                    }
                }
            }
            
            if(all_done) {
                break;  // All processes completed
            }
            
            // Check if there are processes that will arrive in the future
            int future_process = 0;
            for(int i = 0; i < n; i++) {
                if(!visited[i] && p[i].arrival_time > time) {
                    future_process = 1;
                    break;
                }
            }
            
            if(future_process) {
                time++;  // Wait for next arrival
                continue;
            } else {
                break;  // No more processes will execute
            }
        }
        
        visited[idx] = 1;
        p[idx].state = RUNNING;
        
        clearScreen();
        printHeader("SJF SCHEDULING");
        printf("CPU executing %s (PID %d)\n", p[idx].name, p[idx].pid);
        
        gantt_pid[gantt_count] = idx;
        gantt_start[gantt_count] = time;
        
        time += p[idx].burst_time;
        
        gantt_end[gantt_count] = time;
        gantt_count++;
        
        drawGanttChart(p, n);
        sleep(1);
        
        p[idx].completion_time = time;
        p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;
        p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
        p[idx].response_time = gantt_start[gantt_count - 1] - p[idx].arrival_time;
        p[idx].state = TERMINATED;
        
        // Deallocate memory and try to allocate to waiting processes
        deallocateMemory(p[idx].pid, blocks, block_count);
        tryAllocateWaitingProcesses(p, n, blocks, block_count, algo);
    }
}

void priorityScheduling(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo) {
    int time = 0;
    int visited[MAX_PROCESSES] = {0};
    gantt_count = 0;
    
    // Find earliest arrival time among ALL processes
    int min_arrival = 999999;
    for(int i = 0; i < n; i++) {
        if(p[i].arrival_time < min_arrival) {
            min_arrival = p[i].arrival_time;
        }
    }
    
    // Start at earliest arrival
    if(min_arrival != 999999) {
        time = min_arrival;
    }
    
    while(1) {
        int idx = -1;
        int highest_priority = 999999;
        
        // Find highest priority process that has arrived and has memory
        for(int i = 0; i < n; i++) {
            if(!visited[i] && p[i].memory_allocated && p[i].arrival_time <= time && p[i].priority < highest_priority) {
                highest_priority = p[i].priority;
                idx = i;
            }
        }
        
        // If no process found
        if(idx == -1) {
            // Check if all processes are done
            int all_done = 1;
            for(int i = 0; i < n; i++) {
                if(!visited[i]) {
                    all_done = 0;
                }
            }
            
            if(all_done) {
                break;  // All processes completed
            }
            
            // Check if there are processes that will arrive in the future
            int future_process = 0;
            for(int i = 0; i < n; i++) {
                if(!visited[i] && p[i].arrival_time > time) {
                    future_process = 1;
                    break;
                }
            }
            
            if(future_process) {
                time++;  // Wait for next arrival
                continue;
            } else {
                break;  // No more processes will execute
            }
        }
        
        visited[idx] = 1;
        p[idx].state = RUNNING;
        
        clearScreen();
        printHeader("PRIORITY SCHEDULING");
        printf("CPU executing %s (Priority %d)\n", p[idx].name, p[idx].priority);
        
        gantt_pid[gantt_count] = idx;
        gantt_start[gantt_count] = time;
        
        time += p[idx].burst_time;
        
        gantt_end[gantt_count] = time;
        gantt_count++;
        
        drawGanttChart(p, n);
        sleep(1);
        
        p[idx].completion_time = time;
        p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;
        p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
        p[idx].response_time = gantt_start[gantt_count - 1] - p[idx].arrival_time;
        p[idx].state = TERMINATED;
        
        // Deallocate memory and try to allocate to waiting processes
        deallocateMemory(p[idx].pid, blocks, block_count);
        tryAllocateWaitingProcesses(p, n, blocks, block_count, algo);
    }
}

void roundRobin(Process p[], int n, int time_quantum, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo) {
    int time = 0;
    int first_response[MAX_PROCESSES] = {0};
    gantt_count = 0;
    
    // Initialize remaining time for ALL processes
    for(int i = 0; i < n; i++) {
        p[i].remaining_time = p[i].burst_time;
        if(p[i].memory_allocated) {
            p[i].state = READY;
        }
    }
    
    int queue[MAX_PROCESSES];
    int front = 0, rear = 0;
    int in_queue[MAX_PROCESSES] = {0};
    
    // Find the earliest arrival time among ALL processes
    int min_arrival = 999999;
    for(int i = 0; i < n; i++) {
        if(p[i].arrival_time < min_arrival) {
            min_arrival = p[i].arrival_time;
        }
    }
    
    // Start time at earliest arrival
    time = min_arrival;
    
    // Add all processes that arrive at min_arrival time AND have memory
    for(int i = 0; i < n; i++) {
        if(p[i].arrival_time == min_arrival && p[i].memory_allocated) {
            queue[rear++] = i;
            in_queue[i] = 1;
        }
    }
    
    while(1) {
        // Check if we're done - all processes either TERMINATED or stuck in NEW without memory
        int all_done = 1;
        for(int i = 0; i < n; i++) {
            if(p[i].state != TERMINATED && p[i].state != NEW) {
                all_done = 0;
                break;
            }
            // Also check if there are NEW processes that might get memory later
            if(p[i].state == NEW && p[i].arrival_time <= time) {
                // Could potentially get memory, keep going
                all_done = 0;
                break;
            }
        }
        
        if(all_done && front == rear) {
            break;  // Nothing left to execute
        }
        
        if(front == rear) {
            time++;
            // Check for newly arrived processes with memory
            for(int i = 0; i < n; i++) {
                if(p[i].arrival_time <= time && p[i].memory_allocated && !in_queue[i] && p[i].remaining_time > 0) {
                    queue[rear++] = i;
                    in_queue[i] = 1;
                }
            }
            continue;
        }
        
        int idx = queue[front++];
        
        if(p[idx].remaining_time <= 0) continue;
        
        p[idx].state = RUNNING;
        
        if(!first_response[idx]) {
            p[idx].response_time = time - p[idx].arrival_time;
            first_response[idx] = 1;
        }
        
        clearScreen();
        printHeader("ROUND ROBIN SCHEDULING");
        printf("CPU executing %s (PID %d)\n", p[idx].name, p[idx].pid);
        
        gantt_pid[gantt_count] = idx;
        gantt_start[gantt_count] = time;
        
        int exec_time = (p[idx].remaining_time < time_quantum) ? p[idx].remaining_time : time_quantum;
        
        time += exec_time;
        p[idx].remaining_time -= exec_time;
        
        gantt_end[gantt_count] = time;
        gantt_count++;
        
        drawGanttChart(p, n);
        sleep(1);
        
        // Add newly arrived processes to queue
        for(int i = 0; i < n; i++) {
            if(i != idx && p[i].arrival_time <= time && p[i].memory_allocated && !in_queue[i] && p[i].remaining_time > 0) {
                queue[rear++] = i;
                in_queue[i] = 1;
            }
        }
        
        if(p[idx].remaining_time > 0) {
            queue[rear++] = idx;
            p[idx].state = READY;
        } else {
            p[idx].completion_time = time;
            p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;
            p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
            p[idx].state = TERMINATED;
            in_queue[idx] = 0;
            
            // Deallocate memory and try to allocate to waiting processes
            deallocateMemory(p[idx].pid, blocks, block_count);
            tryAllocateWaitingProcesses(p, n, blocks, block_count, algo);
            
            // Add newly allocated processes to the queue if they've arrived
            for(int i = 0; i < n; i++) {
                if(p[i].state == READY && p[i].arrival_time <= time && !in_queue[i] && p[i].remaining_time > 0) {
                    queue[rear++] = i;
                    in_queue[i] = 1;
                }
            }
        }
    }
}
