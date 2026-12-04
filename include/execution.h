/*
 * execution.h - Execution methods header
 */

#ifndef EXECUTION_H
#define EXECUTION_H

#include "loader.h"

// Execution method functions
LOADER_ERROR ExecuteShellcode(
    PSHELLCODE_CONTEXT ctx,
    EXECUTION_METHOD method,
    const char* stomp_dll
);

LOADER_ERROR Execute_APC(unsigned char* shellcode, SIZE_T size);
LOADER_ERROR Execute_Fiber(unsigned char* shellcode, SIZE_T size);
LOADER_ERROR Execute_ModuleStomp(unsigned char* shellcode, SIZE_T size, const char* targetDll);

// Memory preparation
LOADER_ERROR PrepareExecutableMemory(
    unsigned char* shellcode,
    SIZE_T size,
    LPVOID* execMemory
);

void CleanupExecutableMemory(LPVOID execMemory, SIZE_T size);

#endif // EXECUTION_H