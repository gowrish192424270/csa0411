#include <stdio.h>
#include <pthread.h>

void* func(void* arg) {
    printf("Inside the thread\n");
    pthread_exit(NULL);
}

void fun() {
    pthread_t ptid;
    pthread_create(&ptid, NULL, func, NULL);

    printf("This line may be printed before thread terminates\n");

    if (pthread_equal(ptid, pthread_self())) {
        printf("Threads are equal\n");
    } else {
        printf("Threads are not equal\n");
    }

    // Since the thread was not detached, join it to wait for termination
    pthread_join(ptid, NULL);

    printf("This line will be printed after thread ends\n");

    // No need for pthread_exit here, main thread will return naturally
}

int main() {
    fun();
    return 0;
}
