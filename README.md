# OPSEC-Focused Shellcode Loader

Production-grade proof-of-concept shellcode loader with multiple execution methods optimized for EDR evasion.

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

### OPSEC Features

- ✅ Never uses RWX memory pages
- ✅ Always RW → RX transitions
- ✅ Memory-mapped file I/O
- ✅ MAC address obfuscation
- ✅ Entropy analysis
- ✅ Secure memory cleanup
- ✅ Verbose logging option
- ✅ Multiple execution methods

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

## MAC Address Obfuscation

### Overview

The loader supports **MAC address obfuscation** for payload encoding. This technique converts raw shellcode into a text file of MAC addresses, which can evade signature-based detection and appears less suspicious.

### Encoding Payloads

Use the included `mac_encode.py` script:

```bash
# Basic usage (colon separator)
python3 mac_encode.py payload.bin macs.txt

# With dash separator
python3 mac_encode.py payload.bin macs.txt -

# Example: Encode calc shellcode
python3 mac_encode.py calc.bin calc_macs.txt
```

The script will:
1. Read the input payload (binary)
2. Convert every 6 bytes into a MAC address (AA:BB:CC:DD:EE:FF format)
3. Write MAC addresses to output file (one per line)

### Encoding Format

```
6 bytes of shellcode → AA:BB:CC:DD:EE:FF
Next 6 bytes        → 11:22:33:44:55:66
...
```

Example output file:
```
FC:48:83:E4:F0:E8
C0:00:00:00:41:51
41:50:52:51:56:48
```

### Loading Obfuscated Payloads

```cmd
# Basic usage
loader.exe -mac macs.txt

# With execution method
loader.exe -mac macs.txt -m 3 -v

# Full evasion chain
loader.exe -mac macs.txt -m 3 -v -p
```

The loader will:
1. Read the MAC addresses file
2. Parse each MAC address (supports : and - separators)
3. Convert back to binary shellcode
4. Remove null byte padding
5. Execute using selected method

### Detection Testing Scenarios

**Test 1: MAC Obfuscation Detection**
```cmd
# Test if EDR detects MAC deobfuscation routine
loader.exe -mac macs.txt -v
```

**Expected detections:**
- Reading text file with MAC-like patterns
- Conversion of text to binary data
- Execution from decoded buffer

**Test 2: Combined Obfuscation + Evasive Execution**
```cmd
# Test full evasion chain
loader.exe -mac macs.txt -m 3 -v
```

**Expected detections:**
- MAC parsing behavior
- Module stomping execution
- Call stack anomalies

### Compression Ratio Example

Typical encoding results:
```
Original size:    256 bytes
Encoded size:     774 bytes (43 MAC addresses × 18 chars)
Overhead:         ~202%
```

### Purple Team Workflow

1. **Create baseline payload** using msfvenom
2. **Encode with MAC addresses** using mac_encode.py
3. **Deploy in test environment**
4. **Execute with loader**
5. **Monitor EDR alerts** for:
   - Text file parsing
   - MAC address patterns
   - Binary conversion routines
   - Memory allocation patterns
6. **Tune detection rules** accordingly
7. **Document IOCs**

### MITRE ATT&CK Mapping

- **T1027**: Obfuscated Files or Information
- **T1140**: Deobfuscate/Decode Files or Information
- **T1027.002**: Obfuscated Files or Information: Software Packing

## Creating Test Payloads

### Safe MessageBox (msfvenom)
```bash
msfvenom -p windows/x64/messagebox \
    TEXT="Test" TITLE="PoC" \
    -f raw -o payload.bin
```

### Calc.exe Launcher
```bash
msfvenom -p windows/x64/exec \
    CMD=calc.exe \
    -f raw -o calc.bin
```

### Simple NOP Test
```python
# test_payload.py
with open('test.bin', 'wb') as f:
    f.write(b'\x90' * 100)  # NOP sled
    f.write(b'\xC3')        # RET
```

## Testing Methodology

1. **Isolated Environment**
   - Air-gapped VM
   - Snapshot before testing
   - No production data

2. **Baseline Testing**
   - Disable AV/EDR
   - Verify functionality
   - Enable procmon

3. **Detection Validation**
   - Enable EDR
   - Test all methods
   - Document IOCs

4. **Cleanup**
   - Revert snapshot
   - Analyze logs
   - Update defenses

## Detection Signatures

### Expected EDR Alerts

- Suspicious memory allocation
- VirtualProtect to executable
- Execution from non-module memory
- Module integrity violation (stomping)
- Unusual text file parsing
- Binary conversion from text data

### Sysmon Events

- Event ID 10: Process access
- Event ID 7: Image load
- Event ID 11: File create
- Event ID 1: Process creation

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

## License

Educational use only. No warranty provided.

## Disclaimer

The authors are not responsible for misuse of this tool. Use responsibly and legally.
