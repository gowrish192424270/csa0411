#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, head;
    int seek_time = 0;

    printf("Enter the number of disk requests: ");
    scanf("%d", &n);

    int request_queue[n];
    printf("Enter the disk request queue:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &request_queue[i]);
    }

    printf("Enter the initial position of the disk head: ");
    scanf("%d", &head);

    // Sort the request queue
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (request_queue[i] > request_queue[j]) {
                int temp = request_queue[i];
                request_queue[i] = request_queue[j];
                request_queue[j] = temp;
            }
        }
    }

    printf("\nSCAN (Elevator) Disk Scheduling:\n");
    printf("Head movement sequence: %d ", head);

    // Find the index of first request greater than or equal to head
    int idx = 0;
    while (idx < n && request_queue[idx] < head) {
        idx++;
    }

    // Move right servicing requests >= head
    for (int i = idx; i < n; i++) {
        seek_time += abs(head - request_queue[i]);
        head = request_queue[i];
        printf("-> %d ", head);
    }

    // If move to the end of the disk (assuming max disk size), you can uncomment below
    // int max_disk = 199;  // example max disk size
    // seek_time += abs(head - max_disk);
    // head = max_disk;
    // printf("-> %d ", head);

    // Then move left servicing requests < initial position
    for (int i = idx - 1; i >= 0; i--) {
        seek_time += abs(head - request_queue[i]);
        head = request_queue[i];
        printf("-> %d ", head);
    }

    printf("\nTotal Seek Time: %d\n", seek_time);
    printf("Average Seek Time: %.2f\n", (float)seek_time / n);

    return 0;
}
