/*
 * utils.h - Utility functions header
 */

#ifndef UTILS_H
#define UTILS_H

#include "loader.h"

// Logging
void PrintBanner(void);
void PrintUsage(const char* programName);
void PrintError(const char* function, DWORD errorCode);
void PrintSuccess(const char* message);
void PrintInfo(const char* message);
void PrintWarning(const char* message);

// Configuration
LOADER_ERROR ParseCommandLine(int argc, char* argv[], PLOADER_CONFIG config);
void PrintConfig(PLOADER_CONFIG config);

// Utility
const char* GetMethodName(EXECUTION_METHOD method);
const char* GetErrorString(LOADER_ERROR error);
void HexDump(const unsigned char* data, SIZE_T size, SIZE_T maxBytes);

#endif // UTILS_H