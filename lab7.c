#include <stdio.h>

int main() {
    int at[10], bt[10], pr[10]; // Arrival times, burst times, priorities
    int n, i, j, temp;
    int time = 0, count = 0, over = 0;
    int sum_wait = 0, sum_turnaround = 0, start;
    float avgwait, avgturn;

    printf("Enter the number of processes\n");
    scanf("%d", &n);

    // Input arrival time, burst time, and priority for each process
    for (i = 0; i < n; i++) {
        printf("Enter arrival time, burst time, and priority for process %d: ", i + 1);
        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
    }

    // Sort processes by arrival time
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (at[i] > at[j]) {
                // Swap arrival time
                temp = at[i]; at[i] = at[j]; at[j] = temp;
                // Swap burst time
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                // Swap priority
                temp = pr[i]; pr[i] = pr[j]; pr[j] = temp;
            }
        }
    }

    printf("\nProcess | Arrival Time | Burst Time | Start Time | End Time | Waiting Time | Turnaround Time\n");
    printf("------------------------------------------------------------------------------------------\n");

    while (over < n) {
        // Find process with highest priority which has arrived
        int idx = -1;
        int highest_priority = -1;
        for (i = 0; i < n; i++) {
            if (at[i] <= time && bt[i] > 0) {
                if (pr[i] > highest_priority) {
                    highest_priority = pr[i];
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // If no process has arrived, increment time
            time++;
            continue;
        }

        // Start time is current time
        start = time;

        // Execute process for 1 unit (preemptive)
        bt[idx] -= 1;
        time++;

        if (bt[idx] == 0) {
            // Process finished
            over++;

            int end_time = time;
            int turnaround_time = end_time - at[idx];
            int waiting_time = turnaround_time - (start - at[idx] + 1);

            sum_wait += waiting_time;
            sum_turnaround += turnaround_time;

            printf("P[%d]\t| %d\t\t| %d\t\t| %d\t\t| %d\t| %d\t\t| %d\n", idx + 1, at[idx], pr[idx], start, end_time, waiting_time, turnaround_time);
        }
    }

    avgwait = (float)sum_wait / n;
    avgturn = (float)sum_turnaround / n;

    printf("\nAverage waiting time is %f\n", avgwait);
    printf("Average turnaround time is %f\n", avgturn);

    return 0;
}
