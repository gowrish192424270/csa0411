#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main() {
    int fd;
    char buffer[100];

    // Create a new file with read, write, execute permission for user
    fd = creat("sample.txt", S_IRWXU);
    if (fd == -1) {
        perror("create");
        exit(1);
    } else {
        printf("File 'sample.txt' created successfully.\n");
        close(fd);
    }

    // Open the existing file for writing (append mode)
    fd = open("sample.txt", O_WRONLY | O_APPEND);
    if (fd == -1) {
        perror("open");
        exit(1);
    } else {
        printf("File 'sample.txt' opened for writing.\n");
    }

    // Write data to the file
    if (write(fd, "Hello, World!\n", 14) == -1) {
        perror("write");
        close(fd);
        exit(1);
    }
    printf("Data written to 'sample.txt'.\n");
    close(fd);

    // Open the file for reading
    fd = open("sample.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    } else {
        printf("File 'sample.txt' opened for reading.\n");
    }

    // Read data from the file
    int bytesRead = read(fd, buffer, sizeof(buffer)-1);
    if (bytesRead == -1) {
        perror("read");
        close(fd);
        exit(1);
    } else {
        buffer[bytesRead] = '\0';  // Null-terminate the string
        printf("Data read from 'sample.txt':\n%s", buffer);
    }
    close(fd);

    // Delete the file
    if (remove("sample.txt") == -1) {
        perror("remove");
        exit(1);
    } else {
        printf("File 'sample.txt' deleted.\n");
    }

    return 0;
}
