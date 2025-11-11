#include <stdio.h>
#include <direct.h>  // for _mkdir

int main() {
    char mainDirectory[] = "C:/Users/itssk/OneDrive/Desktop";
    char subDirectory[] = "os";
    char fileName[] = "example.txt";
    char filePath[200];
    char mainDirPath[200];

    // Create full directory path
    snprintf(mainDirPath, sizeof(mainDirPath), "%s/%s", mainDirectory, subDirectory);

    // Create the subdirectory if it doesn't exist
    if (_mkdir(mainDirPath) == 0) {
        printf("Directory created: %s\n", mainDirPath);
    } // else directory might already exist, so ignore error

    // Create the full file path
    snprintf(filePath, sizeof(filePath), "%s/%s", mainDirPath, fileName);

    // Open file for writing
    FILE *file = fopen(filePath, "w");
    if (file == NULL) {
        perror("Error creating file");
        return 1;
    }

    fprintf(file, "This is an example file content.");
    fclose(file);

    printf("File created successfully: %s\n", filePath);

    return 0;
}
