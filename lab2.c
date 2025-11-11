#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *fptr1, *fptr2;
    char filename[100], c;

    // Open file for reading
    printf("Enter the filename to open for reading:\n");
    scanf("%s", filename);
    fptr1 = fopen(filename, "r");
    if (fptr1 == NULL) {
        printf("Cannot open file %s for reading\n", filename);
        exit(0);
    }

    // Open file for writing
    printf("Enter the filename to open for writing:\n");
    scanf("%s", filename);
    fptr2 = fopen(filename, "w");
    if (fptr2 == NULL) {
        printf("Cannot open file %s for writing\n", filename);
        fclose(fptr1);
        exit(0);
    }

    // Copy content from source file to destination file
    c = fgetc(fptr1);
    while (c != EOF) {
        fputc(c, fptr2);
        c = fgetc(fptr1);
    }

    printf("\nContents copied to %s\n", filename);

    // Close both files
    fclose(fptr1);
    fclose(fptr2);

    return 0;
}
