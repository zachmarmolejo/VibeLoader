# Shellcode Loader

POC loader with multiple execution methods optimized for EDR evasion.

## ⚠️ LEGAL NOTICE

**AUTHORIZED USE ONLY**

This tool is for:
- Authorized penetration testing with written permission
- Purple team exercises
- Security research in isolated environments
- Educational purposes

Unauthorized use is illegal and unethical.

## Features

### Execution Methods

1. **APC Queue** (Default)
   - Uses Windows APC mechanism
   - No new thread creation
   - Medium evasion

2. **Fiber-Based**
   - User-mode scheduling
   - Rarely monitored by EDR
   - High evasion

3. **Module Stomping** (Highest Evasion)
   - Executes from legitimate DLL memory
   - Call stacks point to real modules
   - Very high evasion

### OPSEC

- Never uses RWX memory pages (always RW → RX)
- Memory-mapped file I/O
- MAC address payload obfuscation
- Secure memory cleanup
- Entropy analysis

## Building

### Linux (MinGW Cross-Compile)
```bash
make
```

Output: `build/loader.exe`

### Windows (Visual Studio)
```cmd
build.bat
```

Requires: x64 Native Tools Command Prompt for VS 2022+

## Usage

```cmd
loader.exe [options] <payload.bin>

Options:
  -m <method>    Execution method (1-3)
                 1 = APC Queue (default)
                 2 = Fiber-Based
                 3 = Module Stomping (highest evasion)
  -mac <file>    Load payload from MAC addresses file
  -v             Verbose output
  -p             Pause before execution
  -n             No cleanup on exit
  -h             Show help
```

### Examples

**Binary payload loading:**
```cmd
# Basic usage (APC method)
loader.exe payload.bin

# Module stomping with verbose output
loader.exe -m 3 -v payload.bin

# Fiber method with pause
loader.exe -m 2 -p calc.bin
```

**MAC address obfuscation:**
```cmd
# Load from MAC addresses file
loader.exe -mac macs.txt

# With specific execution method
loader.exe -mac macs.txt -m 2 -v
```

## MAC Address Encoding

Converts shellcode into MAC address format (6 bytes per line) to evade signature-based detection.

```bash
# Encode a payload
python3 mac_encode.py payload.bin macs.txt

# With dash separator
python3 mac_encode.py payload.bin macs.txt -
```

Output format:
```
FC:48:83:E4:F0:E8
C0:00:00:00:41:51
41:50:52:51:56:48
```

The loader decodes at runtime, supports both `:` and `-` separators, and strips null-byte padding.

## Creating Test Payloads

```bash
# MessageBox
msfvenom -p windows/x64/messagebox TEXT="Test" TITLE="PoC" -f raw -o payload.bin

# Calc launcher
msfvenom -p windows/x64/exec CMD=calc.exe -f raw -o calc.bin
```

## Project Structure

```
VibeLoader/
├── include/              # Header files
│   ├── loader.h
│   ├── file_ops.h
│   ├── execution.h
│   └── utils.h
├── src/                  # Source files
│   ├── main.c
│   ├── file_operations.c
│   ├── execution_methods.c
│   └── utils.c
├── payloads/             # Test payloads
│   ├── messagebox.bin
│   └── mac.txt
├── build/                # Build output
├── Makefile              # Linux/MinGW cross-compile
├── build.bat             # Windows VS build script
├── mac_encode.py         # MAC address encoder
└── README.md
```

## Disclaimer

Educational use only. No warranty. The authors are not responsible for misuse.
