/*
 * utils.c - Utility functions implementation
 */

#include "../include/utils.h"

void PrintBanner(void) {
#ifdef DEBUG
    printf("\n");
    printf("================================================================\n");
    printf("                                                                \n");
    printf("     OPSEC-Focused Shellcode Loader v%s                   \n", LOADER_VERSION);
    printf("     Production-Grade PoC                                      \n");
    printf("                                                                \n");
    printf("     AUTHORIZED TESTING ONLY - Dead Orbit LLC                  \n");
    printf("     Educational & Red Team Purposes                           \n");
    printf("                                                                \n");
    printf("================================================================\n");
#endif
}

void PrintUsage(const char* programName) {
#ifdef DEBUG
    printf("\nUsage: %s [options] <payload.bin>\n\n", programName);
    printf("Options:\n");
    printf("  -m <method>    Execution method (1-3)\n");
    printf("                 1 = APC Queue (default)\n");
    printf("                 2 = Fiber-Based\n");
    printf("                 3 = Module Stomping (highest evasion)\n");
    printf("  -mac <file>    Load payload from MAC addresses file\n");
    printf("  -d <dll>       Target DLL for module stomping (default: mshtml.dll)\n");
    printf("  -v             Verbose output\n");
    printf("  -p             Pause before execution\n");
    printf("  -n             No cleanup on exit\n");
    printf("  -h             Show this help\n\n");
    printf("Examples:\n");
    printf("  %s payload.bin\n", programName);
    printf("  %s -m 3 -v payload.bin\n", programName);
    printf("  %s -mac macs.txt -m 2 -v\n\n", programName);
#endif
}

void PrintError(const char* function, DWORD errorCode) {
#ifdef DEBUG
    if (errorCode != 0) {
        printf("[-] %s failed with error code: %lu (0x%08X)\n",
               function, errorCode, errorCode);
    } else {
        printf("[-] %s failed\n", function);
    }
#endif
}

void PrintSuccess(const char* message) {
#ifdef DEBUG
    printf("[+] %s\n", message);
#endif
}

void PrintInfo(const char* message) {
#ifdef DEBUG
    printf("[*] %s\n", message);
#endif
}

void PrintWarning(const char* message) {
#ifdef DEBUG
    printf("[!] %s\n", message);
#endif
}

LOADER_ERROR ParseCommandLine(int argc, char* argv[], PLOADER_CONFIG config) {
    // Set defaults
    config->method = METHOD_APC;
    config->verbose = FALSE;
    config->pause_before_exec = FALSE;
    config->cleanup_on_exit = TRUE;
    config->filename[0] = '\0';
    config->use_mac = FALSE;
    strncpy_s(config->stomp_dll, MAX_PATH, "mshtml.dll", _TRUNCATE);

    if (argc < 2) {
        return LOADER_ERROR_INVALID_PARAMETER;
    }

    // Parse arguments
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-' || argv[i][0] == '/') {
            // Check for -mac option (multi-character)
            if ((argv[i][1] == 'm' || argv[i][1] == 'M') &&
                (argv[i][2] == 'a' || argv[i][2] == 'A') &&
                (argv[i][3] == 'c' || argv[i][3] == 'C') &&
                argv[i][4] == '\0') {
                if (i + 1 < argc) {
                    strncpy_s(config->filename, MAX_PATH, argv[++i], _TRUNCATE);
                    config->use_mac = TRUE;
                }
                continue;
            }

            switch (argv[i][1]) {
                case 'm':
                case 'M':
                    if (i + 1 < argc) {
                        int method = atoi(argv[++i]);
                        if (method < 1 || method > 3) {
#ifdef DEBUG
                            printf("[-] Invalid method: %d\n", method);
#endif
                            return LOADER_ERROR_INVALID_PARAMETER;
                        }
                        config->method = (EXECUTION_METHOD)method;
                    }
                    break;
                case 'd':
                case 'D':
                    if (i + 1 < argc) {
                        strncpy_s(config->stomp_dll, MAX_PATH, argv[++i], _TRUNCATE);
                    }
                    break;
                case 'v':
                case 'V':
                    config->verbose = TRUE;
                    break;
                case 'p':
                case 'P':
                    config->pause_before_exec = TRUE;
                    break;
                case 'n':
                case 'N':
                    config->cleanup_on_exit = FALSE;
                    break;
                case 'h':
                case 'H':
                case '?':
                    return LOADER_ERROR_INVALID_PARAMETER;
                default:
#ifdef DEBUG
                    printf("[-] Unknown option: %s\n", argv[i]);
#endif
                    return LOADER_ERROR_INVALID_PARAMETER;
            }
        } else {
            // Assume it's the filename
            strncpy_s(config->filename, MAX_PATH, argv[i], _TRUNCATE);
        }
    }

    // Validate we have either file or MAC file
    if (!config->use_mac && config->filename[0] == '\0') {
#ifdef DEBUG
        printf("[-] No payload file or MAC file specified\n");
#endif
        return LOADER_ERROR_INVALID_PARAMETER;
    }

    return LOADER_SUCCESS;
}

void PrintConfig(PLOADER_CONFIG config) {
#ifdef DEBUG
    printf("\n[*] Configuration:\n");
    if (config->use_mac) {
        printf("    MAC file: %s\n", config->filename);
        printf("    Obfuscation: MAC Address Encoding\n");
    } else {
        printf("    Payload file: %s\n", config->filename);
    }
    printf("    Execution method: %s\n", GetMethodName(config->method));
    printf("    Module stomp DLL: %s\n", config->stomp_dll);
    printf("    Verbose: %s\n", config->verbose ? "Yes" : "No");
    printf("    Pause before execution: %s\n", config->pause_before_exec ? "Yes" : "No");
    printf("    Cleanup on exit: %s\n", config->cleanup_on_exit ? "Yes" : "No");
#endif
}

const char* GetMethodName(EXECUTION_METHOD method) {
    switch (method) {
        case METHOD_APC: return "APC Queue";
        case METHOD_FIBER: return "Fiber-Based";
        case METHOD_MODULE_STOMP: return "Module Stomping";
        default: return "Unknown";
    }
}

const char* GetErrorString(LOADER_ERROR error) {
    switch (error) {
        case LOADER_SUCCESS: return "Success";
        case LOADER_ERROR_FILE_NOT_FOUND: return "File not found";
        case LOADER_ERROR_FILE_TOO_LARGE: return "File too large";
        case LOADER_ERROR_ALLOCATION_FAILED: return "Memory allocation failed";
        case LOADER_ERROR_PROTECTION_FAILED: return "Memory protection failed";
        case LOADER_ERROR_EXECUTION_FAILED: return "Execution failed";
        case LOADER_ERROR_INVALID_PARAMETER: return "Invalid parameter";
        case LOADER_ERROR_NETWORK_FAILED: return "Network connection failed";
        case LOADER_ERROR_HTTP_FAILED: return "HTTP request failed";
        default: return "Unknown error";
    }
}

void HexDump(const unsigned char* data, SIZE_T size, SIZE_T maxBytes) {
#ifdef DEBUG
    SIZE_T bytesToShow = min(size, maxBytes);

    for (SIZE_T i = 0; i < bytesToShow; i++) {
        printf("%02X ", data[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n    ");
        }
    }

    if (size > maxBytes) {
        printf("... (%zu more bytes)\n", size - maxBytes);
    } else {
        printf("\n");
    }
#endif
}
