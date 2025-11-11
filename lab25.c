#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

extern int errno;

int main() {
    int fd = open("foo.txt", O_RDONLY | O_CREAT, 0644);
    printf("fd = %d\n", fd);

    if (fd == -1) {
        printf("Error Number %d\n", errno);
        perror("Program");
    } else {
        // Successfully opened or created, close it
        close(fd);
    }
    return 0;
}
