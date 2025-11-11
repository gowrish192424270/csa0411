#include <stdio.h>
#include <stdlib.h>

// Structure to represent a data block
struct Block {
    int blockNumber;
    char data[256];  // Adjust size as needed
};

int main() {
    FILE *file;
    struct Block block;
    int blockNumber;

    // In-memory index block: array of file offsets for each block number
    // Initialize to -1 to indicate unassigned
    long indexBlock[100];
    for (int i = 0; i < 100; i++) {
        indexBlock[i] = -1;
    }

    // Open or create file in binary write mode to store blocks
    file = fopen("indexed_file.bin", "wb+");
    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    printf("Enter blocks (Enter '0' as block number to exit):\n");

    while (1) {
        printf("Block Number: ");
        scanf("%d", &block.blockNumber);
        if (block.blockNumber == 0) {
            break;
        }
        if (block.blockNumber < 0 || block.blockNumber >= 100) {
            printf("Block number must be between 1 and 99.\n");
            continue;
        }
        printf("Data: ");
        getchar(); // consume newline leftover
        fgets(block.data, sizeof(block.data), stdin);
        // Remove trailing newline if present
        size_t len = strlen(block.data);
        if (len > 0 && block.data[len-1] == '\n')
            block.data[len-1] = '\0';

        // Move to end before writing block
        fseek(file, 0, SEEK_END);
        long pos = ftell(file);
        fwrite(&block, sizeof(struct Block), 1, file);
        fflush(file);

        // Update indexBlock with file offset of this block
        indexBlock[block.blockNumber] = pos;
    }

    // Reopen file for reading from beginning
    rewind(file);

    // Read specific blocks by using the index
    while (1) {
        printf("Enter the block number to read (0 to exit): ");
        scanf("%d", &blockNumber);
        if (blockNumber == 0) {
            break;
        }
        if (blockNumber < 0 || blockNumber >= 100) {
            printf("Invalid block number. Choose between 1 and 99.\n");
            continue;
        }

        if (indexBlock[blockNumber] == -1) {
            printf("Block %d not found.\n", blockNumber);
        } else {
            // Seek and read the block from file
            fseek(file, indexBlock[blockNumber], SEEK_SET);
            fread(&block, sizeof(struct Block), 1, file);
            printf("Block Number: %d\n", block.blockNumber);
            printf("Data: %s\n", block.data);
        }
    }

    fclose(file);
    return 0;
}
