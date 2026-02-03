/*
 * file_ops.h - File operations header
 */

#ifndef FILE_OPS_H
#define FILE_OPS_H

#include "loader.h"

// File reading functions
LOADER_ERROR ReadShellcodeFromFile(
    const char* filename,
    PSHELLCODE_CONTEXT ctx
);

LOADER_ERROR ReadShellcodeFromMACFile(
    const char* filename,
    PSHELLCODE_CONTEXT ctx
);

LOADER_ERROR ReadShellcode_MemoryMapped(
    const char* filename,
    unsigned char** buffer,
    SIZE_T* size
);

LOADER_ERROR ReadShellcode_Standard(
    const char* filename,
    unsigned char** buffer,
    SIZE_T* size
);

// File validation
BOOL ValidateShellcodeFile(const char* filename, SIZE_T* fileSize);
void DisplayShellcodeInfo(const unsigned char* buffer, SIZE_T size);
double CalculateEntropy(const unsigned char* buffer, SIZE_T size);

#endif // FILE_OPS_H