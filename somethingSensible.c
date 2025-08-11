/* 2025 by ash09wb */

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>

#define FILE_NOT_FOUND 1
#define FORMATTING_ERROR 2
#define EMPTY_FILE 3

//#include <string.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: Provide a file \n");
        return FORMATTING_ERROR;
    };

    const char* directoryName = argv[1]; 
    printf("Checking if %s is a file...\n", directoryName);
    if (access(directoryName, F_OK) == 0) {
        printf("Found %s!\n", directoryName);
        struct stat st;
        if (stat(directoryName, &st) != 0 || st.st_size == 0) {
            printf("Your file has no characters...\n");
            return EMPTY_FILE;
        } 
        printf("%ld\n", st.st_size);
        int goToByte = rand() % st.st_size;
        printf("0x%02X\n", goToByte);
        int randomNumber = rand() % 256;
        printf("%c\n", randomNumber);
        FILE* openedFile = fopen(directoryName, "r+b");
        if (!openedFile) {
            perror("Failed to open file");
            return FORMATTING_ERROR;
        };
        fseek(openedFile, goToByte, SEEK_SET);
        int originalByte = fgetc(openedFile);
        if (originalByte == EOF) {
            perror("Went to EOF");
        } else {
            printf("Original byte at offset %d: 0x%02X\n", goToByte, originalByte);
        }
        fseek(openedFile, goToByte, SEEK_SET);
        fputc(randomNumber, openedFile);
        fclose(openedFile);
        return 0;
    } else {
        printf("You lied to me....... die!\n");
        return FILE_NOT_FOUND; 
    };

    return 0;
};
