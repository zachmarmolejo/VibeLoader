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

// MAC deobfuscation
LOADER_ERROR DeobfuscateMACAddresses(
    const unsigned char* macData,
    SIZE_T macDataSize,
    unsigned char** shellcode,
    SIZE_T* shellcodeSize
);

// File validation
BOOL ValidateShellcodeFile(const char* filename, SIZE_T* fileSize);
void DisplayShellcodeInfo(const unsigned char* buffer, SIZE_T size);
double CalculateEntropy(const unsigned char* buffer, SIZE_T size);

#endif // FILE_OPS_H