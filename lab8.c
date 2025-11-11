#include <stdio.h>

int main() {
    int at[10], bt[10], temp[10];
    int n, i, time_quantum;
    int sum_time = 0, count = 0, current_time = 0;
    int wt = 0, tat = 0;
    float avg_wt, avg_tat;

    printf("Total number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Time and Burst Time for each process:\n");
    for(i = 0; i < n; i++) {
        printf("Process[%d] Arrival Time: ", i+1);
        scanf("%d", &at[i]);
        printf("Process[%d] Burst Time: ", i+1);
        scanf("%d", &bt[i]);
        temp[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &time_quantum);

    i = 0;
    while(count != n) {
        if(temp[i] > 0) {
            if(temp[i] > time_quantum) {
                current_time += time_quantum;
                temp[i] -= time_quantum;
            } else {
                current_time += temp[i];
                int turnaround_time = current_time - at[i];
                int waiting_time = turnaround_time - bt[i];
                printf("Process[%d]\t Burst time: %d\t Waiting time: %d\t Turnaround time: %d\n", i+1, bt[i], waiting_time, turnaround_time);
                wt += waiting_time;
                tat += turnaround_time;
                temp[i] = 0;
                count++;
            }
        }
        i++;
        if(i == n)
            i = 0;
    }

    avg_wt = (float)wt / n;
    avg_tat = (float)tat / n;

    printf("Average Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}
