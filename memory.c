#include <stdio.h>
#include <stdlib.h>
#include "os_sim.h"

void initializeMemory(MemoryBlock blocks[], int* block_count) {
    blocks[0].start = 0;
    blocks[0].size = MAX_MEMORY;
    blocks[0].pid = -1;
    blocks[0].allocated = 0;
    *block_count = 1;
}

int allocateMemory(Process* p, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo) {
    int selected_block = -1;
    int best_size = MAX_MEMORY + 1;
    int worst_size = -1;
    
    for(int i = 0; i < *block_count; i++) {
        if(!blocks[i].allocated && blocks[i].size >= p->memory_required) {
            
            if(algo == FIRST_FIT) {
                selected_block = i;
                break;
            }
            else if(algo == BEST_FIT) {
                if(blocks[i].size < best_size) {
                    best_size = blocks[i].size;
                    selected_block = i;
                }
            }
            else if(algo == WORST_FIT) {
                if(blocks[i].size > worst_size) {
                    worst_size = blocks[i].size;
                    selected_block = i;
                }
            }
        }
    }
    
    if(selected_block == -1) {
        return 0;
    }
    
    MemoryBlock* block = &blocks[selected_block];
    
    p->memory_start = block->start;
    p->memory_allocated = 1;
    
    if(block->size > p->memory_required) {
        if(*block_count < MAX_PROCESSES * 2) {
            for(int i = *block_count; i > selected_block + 1; i--) {
                blocks[i] = blocks[i - 1];
            }
            
            blocks[selected_block + 1].start = block->start + p->memory_required;
            blocks[selected_block + 1].size = block->size - p->memory_required;
            blocks[selected_block + 1].pid = -1;
            blocks[selected_block + 1].allocated = 0;
            
            (*block_count)++;
        }
    }
    
    block->size = p->memory_required;
    block->pid = p->pid;
    block->allocated = 1;
    
    return 1;
}

void deallocateMemory(int pid, MemoryBlock blocks[], int* block_count) {
    for(int i = 0; i < *block_count; i++) {
        if(blocks[i].allocated && blocks[i].pid == pid) {
            blocks[i].allocated = 0;
            blocks[i].pid = -1;
            
            if(i > 0 && !blocks[i - 1].allocated) {
                blocks[i - 1].size += blocks[i].size;
                
                for(int j = i; j < *block_count - 1; j++) {
                    blocks[j] = blocks[j + 1];
                }
                (*block_count)--;
                i--;
            }
            
            if(i < *block_count - 1 && !blocks[i + 1].allocated) {
                blocks[i].size += blocks[i + 1].size;
                
                for(int j = i + 1; j < *block_count - 1; j++) {
                    blocks[j] = blocks[j + 1];
                }
                (*block_count)--;
            }
            
            break;
        }
    }
}

void tryAllocateWaitingProcesses(Process p[], int n, MemoryBlock blocks[], int* block_count, MemoryAlgorithm algo) {
    // Try to allocate memory to processes in NEW state
    for(int i = 0; i < n; i++) {
        if(p[i].state == NEW && !p[i].memory_allocated) {
            if(allocateMemory(&p[i], blocks, block_count, algo)) {
                p[i].state = READY;
                printf("[MEM] Memory allocated to %s (PID %d) at location %d\n", 
                       p[i].name, p[i].pid, p[i].memory_start);
            }
        }
    }
}
