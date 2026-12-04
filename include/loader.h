/*
 * loader.h - Main header file
 * 
 * OPSEC-Focused Shellcode Loader
 * Dead Orbit LLC - Authorized Testing Only
 */

#ifndef LOADER_H
#define LOADER_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Version information
#define LOADER_VERSION "1.0.0"
#define LOADER_NAME "OPSEC Shellcode Loader"

// Configuration
#define MAX_SHELLCODE_SIZE (10 * 1024 * 1024)  // 10MB max
#define MIN_SHELLCODE_SIZE 4                    // Minimum viable size

// Default staging URL (set to NULL to disable)
// Change this to your test server for purple team exercises
#define DEFAULT_STAGING_URL NULL

// Execution methods
typedef enum _EXECUTION_METHOD {
    METHOD_APC = 1,
    METHOD_FIBER = 2,
    METHOD_MODULE_STOMP = 3
} EXECUTION_METHOD;

// Error codes
typedef enum _LOADER_ERROR {
    LOADER_SUCCESS = 0,
    LOADER_ERROR_FILE_NOT_FOUND = 1,
    LOADER_ERROR_FILE_TOO_LARGE = 2,
    LOADER_ERROR_ALLOCATION_FAILED = 3,
    LOADER_ERROR_PROTECTION_FAILED = 4,
    LOADER_ERROR_EXECUTION_FAILED = 5,
    LOADER_ERROR_INVALID_PARAMETER = 6,
    LOADER_ERROR_NETWORK_FAILED = 7,
    LOADER_ERROR_HTTP_FAILED = 8
} LOADER_ERROR;

// Configuration structure
typedef struct _LOADER_CONFIG {
    char filename[MAX_PATH];
    char stomp_dll[MAX_PATH];    // Target DLL for module stomping
    BOOL use_mac;                // TRUE = decode from MAC addresses
    EXECUTION_METHOD method;
    BOOL verbose;
    BOOL pause_before_exec;
    BOOL cleanup_on_exit;
} LOADER_CONFIG, *PLOADER_CONFIG;

// Shellcode context
typedef struct _SHELLCODE_CONTEXT {
    unsigned char* buffer;
    SIZE_T size;
    LPVOID execMemory;
    BOOL isAllocated;
} SHELLCODE_CONTEXT, *PSHELLCODE_CONTEXT;

#endif // LOADER_H