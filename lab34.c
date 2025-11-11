#include <stdio.h>

// Structure to represent a record
struct Record {
    int recordNumber;
    char data[256];  // Adjust size as needed
};

int main() {
    FILE *file;
    struct Record record;
    int recordNumber;

    // Open or create file for writing records
    file = fopen("sequential_file.txt", "wb");
    if (file == NULL) {
        printf("Error opening the file for writing.\n");
        return 1;
    }

    printf("Enter records (Enter '0' as record number to exit):\n");

    while (1) {
        printf("Record Number: ");
        scanf("%d", &record.recordNumber);
        if (record.recordNumber == 0) {
            break;
        }
        printf("Data: ");
        scanf(" %[^\n]", record.data);  // Read line including spaces until newline

        fwrite(&record, sizeof(struct Record), 1, file);
    }

    fclose(file);

    // Reopen file in read mode
    file = fopen("sequential_file.txt", "rb");
    if (file == NULL) {
        printf("Error opening the file for reading.\n");
        return 1;
    }

    while (1) {
        printf("Enter the record number to read (0 to exit): ");
        scanf("%d", &recordNumber);
        if (recordNumber == 0) {
            break;
        }

        rewind(file);  // Reset pointer to start

        int found = 0;
        while (fread(&record, sizeof(struct Record), 1, file)) {
            if (record.recordNumber == recordNumber) {
                printf("Record Number: %d\n", record.recordNumber);
                printf("Data: %s\n", record.data);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("Record %d not found.\n", recordNumber);
        }
    }

    fclose(file);
    return 0;
}
