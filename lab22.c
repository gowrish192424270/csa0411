#include <stdio.h>

#define MAX_MEMORY 1000
int memory[MAX_MEMORY];

// Function to initialize memory
void initializeMemory() {
    for (int i = 0; i < MAX_MEMORY; i++) {
        memory[i] = -1; // -1 indicates that the memory is unallocated
    }
}

// Function to display memory status
void displayMemory() {
    int count = 0;
    printf("Memory Status:\n");
    for (int i = 0; i < MAX_MEMORY;) {
        if (memory[i] == -1) {
            int j = i;
            while (j < MAX_MEMORY && memory[j] == -1) {
                j++;
            }
            printf("Free memory block %d-%d\n", i, j - 1);
            i = j;
            count++;
        } else {
            i++;
        }
    }
    if (count == 0) {
        printf("No free memory available.\n");
    }
}

// Function to allocate memory using best-fit algorithm
void allocateMemory(int processId, int size) {
    int bestStart = -1;
    int bestSize = MAX_MEMORY + 1; // start with max size possible + 1
    int currentStart = -1;
    int currentSize = 0;

    for (int i = 0; i <= MAX_MEMORY; i++) {
        if (i < MAX_MEMORY && memory[i] == -1) {
            if (currentSize == 0) {
                currentStart = i;
            }
            currentSize++;
        } else {
            if (currentSize >= size && currentSize < bestSize) {
                bestSize = currentSize;
                bestStart = currentStart;
            }
            currentSize = 0;
        }
    }

    if (bestStart != -1) {
        for (int i = bestStart; i < bestStart + size; i++) {
            memory[i] = processId;
        }
        printf("Allocated memory block %d-%d to Process %d\n", bestStart, bestStart + size - 1, processId);
    } else {
        printf("Memory allocation for Process %d failed (not enough contiguous memory).\n", processId);
    }
}

// Function to deallocate memory of a process
void deallocateMemory(int processId) {
    for (int i = 0; i < MAX_MEMORY; i++) {
        if (memory[i] == processId) {
            memory[i] = -1;
        }
    }
    printf("Memory released by Process %d\n", processId);
}

int main() {
    initializeMemory();
    displayMemory();

    allocateMemory(1, 200);
    displayMemory();

    allocateMemory(2, 300);
    displayMemory();

    deallocateMemory(1);
    displayMemory();

    allocateMemory(3, 400);
    displayMemory();

    return 0;
}
