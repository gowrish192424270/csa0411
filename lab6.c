#include <stdio.h>
#define MAX 10

int main() {
    int at[MAX], bt[MAX], temp_bt[MAX];
    int n, quantum, remain, i;
    int wt[MAX] = {0}, tat[MAX] = {0};
    int total_wt = 0, total_tat = 0;

    printf("Total number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Time and Burst Time for each process:\n");
    for (i = 0; i < n; i++) {
        printf("Process[%d] Arrival Time: ", i + 1);
        scanf("%d", &at[i]);
        printf("Process[%d] Burst Time: ", i + 1);
        scanf("%d", &bt[i]);
        temp_bt[i] = bt[i]; // Store burst times for calculations
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    remain = n; // Remaining processes
    int t = 0;  // Current time

    while (remain != 0) {
        for (i = 0; i < n; i++) {
            if (temp_bt[i] > 0) {
                if (temp_bt[i] > quantum) {
                    t += quantum;
                    temp_bt[i] -= quantum;
                } else {
                    t += temp_bt[i];
                    wt[i] = t - bt[i] - at[i]; // Waiting time
                    tat[i] = t - at[i];        // Turnaround time
                    temp_bt[i] = 0;
                    remain--;
                }
            }
        }
    }

    printf("\nProcess\t Arrival\t Burst\t Waiting\t Turnaround\n");
    for (i = 0; i < n; i++) {
        total_wt += wt[i];
        total_tat += tat[i];
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", i + 1, at[i], bt[i], wt[i], tat[i]);
    }

    printf("Average Waiting Time: %.2f\n", (float)total_wt / n);
    printf("Average Turnaround Time: %.2f\n", (float)total_tat / n);

    return 0;
}
