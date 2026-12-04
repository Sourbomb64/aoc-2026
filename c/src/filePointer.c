#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

fileBuffer makeFilePointer(const char *filePath) {
    FILE *filePtr = fopen(filePath, "rb");
    if (!filePtr) {
        printf("Failed to open %s\n", filePath);
    }

    fseek(filePtr, 0, SEEK_END);
    size_t fileLen = (size_t)ftell(filePtr);
    fseek(filePtr, 0L, SEEK_SET);

    char *fileBufPtr = malloc(fileLen + 1);
    fread(fileBufPtr, 1, fileLen, filePtr);
    fileBufPtr[fileLen] = '\0';
    fclose(filePtr);
    fileBuffer val = {fileBufPtr, fileLen};
    return val;
}
