#include <stdio.h>

// Function to perform best fit allocation
void bestfit(int mp[], int p[], int m, int n) {
    int j = 0;
    for (int i = 0; i < m && j < n; i++) {
        if (p[j] <= mp[i]) {  // If partition mp[i] can fit process p[j]
            printf("\nProcess %d fits in partition %d", p[j], mp[i]);
            mp[i] = mp[i] - p[j];
            j++;
            i = -1;  // Restart search for next process from beginning
        }
    }
    if (j < n) {
        printf("\nProcesses not allocated: ");
        for (int k = j; k < n; k++) {
            printf("%d ", p[k]);
        }
    }
}

// Simple bubble sort function
void sort(int a[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (a[j] > a[j+1]) {
                int t = a[j];
                a[j] = a[j+1];
                a[j+1] = t;
            }
        }
    }
}

int main() {
    int mp[] = {100, 500, 200, 300, 600};  // Memory partitions
    int p[] = {212, 417, 112, 426};        // Process sizes
    int m = sizeof(mp) / sizeof(mp[0]);
    int n = sizeof(p) / sizeof(p[0]);

    printf("Before allocation:\n");
    for (int i = 0; i < m; i++) {
        printf("Partition %d: %d\n", i+1, mp[i]);
    }

    bestfit(mp, p, m, n);

    printf("\nAfter allocation:\n");
    for (int i = 0; i < m; i++) {
        printf("Partition %d: %d\n", i+1, mp[i]);
    }

    return 0;
}
