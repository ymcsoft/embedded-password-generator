//
// Created by Yuri Moiseyenko on 2026-01-11.
//

#ifndef EMBEDDED_PASSWORD_GENERATOR_FILEUTIL_H
#define EMBEDDED_PASSWORD_GENERATOR_FILEUTIL_H
#include "FS.h"
//char* readFile(fs::FS &fs, const char *path, char* buffer);
//void writeFile(fs::FS &fs, const char *path, const char *message);

char* readFile(fs::FS &fs, const char *path, char* buffer) {
    printf("Reading file: %s\n", path);

    File file = fs.open(path);
    if (!file) {
        printf("Failed to open file for reading\n");
        return nullptr;
    }

    printf("Read from file: ");
    // convert stream to char* for display
    // Get the file size (Stream::available() also works for total size at start)
    size_t fileSize = file.size();
    //deallocate memory first so it does not leak it.
    if(buffer != nullptr) free(buffer);
    // Dynamically allocate memory for the file content PLUS a null terminator
    buffer = (char*)malloc(fileSize + 1);

    if (!buffer) {
        printf("Memory allocation failed (malloc)\n");
        file.close();
        return nullptr;
    }

    // Read the entire file into the buffer
    size_t bytesRead = file.read((uint8_t*)buffer, fileSize);

    if (bytesRead != fileSize) {
        printf("Error reading file into buffer\n");
        free(buffer); // Free memory if read fails
        file.close();
        return nullptr;
    }

    // Add the terminating null character to make it a valid C-style string
    buffer[fileSize] = '\0';
    file.close();

    return buffer;
}

void writeFile(fs::FS &fs, const char *path, const char *message) {
    printf("Writing file: %s\n", path);

    File file = fs.open(path, FILE_WRITE);
    if (!file) {
        printf("Failed to open file for writing\n");
        return;
    }
    if (file.print(message)) {
        printf("File written: %s\n", message);
    } else {
        printf("Write failed\n");
    }
    file.close();
}
#endif //EMBEDDED_PASSWORD_GENERATOR_FILEUTIL_H