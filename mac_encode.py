#!/usr/bin/env python3
"""
MAC Address Encoder
Converts binary payload to MAC addresses for obfuscation

Each MAC address stores 6 bytes of payload data.
Format: AA:BB:CC:DD:EE:FF or AA-BB-CC-DD-EE-FF
"""

import sys
import os

def bytes_to_mac(data, separator=':'):
    """Convert 6 bytes to MAC address format"""
    if len(data) != 6:
        raise ValueError("Need exactly 6 bytes for MAC address")
    return separator.join(f'{b:02X}' for b in data)

def encode_to_mac_addresses(data, separator=':'):
    """
    Encode binary data as MAC addresses

    Args:
        data: Binary data to encode
        separator: MAC address separator (: or -)

    Returns:
        List of MAC address strings
    """
    mac_addresses = []

    # Process data in 6-byte chunks
    for i in range(0, len(data), 6):
        chunk = data[i:i+6]

        # Pad last chunk if needed
        if len(chunk) < 6:
            chunk = chunk + b'\x00' * (6 - len(chunk))

        mac_addr = bytes_to_mac(chunk, separator)
        mac_addresses.append(mac_addr)

    return mac_addresses

def print_banner():
    print()
    print("=" * 64)
    print("  MAC Address Encoder")
    print("  Payload Obfuscation Tool")
    print()
    print("  AUTHORIZED TESTING ONLY")
    print("=" * 64)
    print()

def print_usage():
    print("Usage: python3 mac_encode.py <input.bin> <output.txt> [separator]")
    print()
    print("Arguments:")
    print("  input.bin   - Binary payload file")
    print("  output.txt  - Output file with MAC addresses")
    print("  separator   - Optional: ':' (default) or '-'")
    print()
    print("Examples:")
    print("  python3 mac_encode.py payload.bin macs.txt")
    print("  python3 mac_encode.py calc.bin calc_macs.txt :")
    print("  python3 mac_encode.py beacon.bin beacon_macs.txt -")
    print()

def main():
    print_banner()

    if len(sys.argv) < 3:
        print("[-] Error: Invalid arguments")
        print()
        print_usage()
        return 1

    input_file = sys.argv[1]
    output_file = sys.argv[2]
    separator = sys.argv[3] if len(sys.argv) > 3 else ':'

    if separator not in [':', '-']:
        print(f"[-] Invalid separator: {separator}")
        print("[!] Use ':' or '-'")
        return 1

    # Read input file
    if not os.path.exists(input_file):
        print(f"[-] Input file not found: {input_file}")
        return 1

    print(f"[*] Reading input file: {input_file}")
    with open(input_file, 'rb') as f:
        data = f.read()

    if len(data) == 0:
        print("[-] Input file is empty")
        return 1

    print(f"[+] Read {len(data)} bytes")

    # Encode to MAC addresses
    print("[*] Encoding to MAC addresses...")
    mac_addresses = encode_to_mac_addresses(data, separator)

    print(f"[+] Generated {len(mac_addresses)} MAC addresses")
    print(f"[+] Each MAC address stores 6 bytes")

    # Write output
    print(f"[*] Writing to: {output_file}")
    with open(output_file, 'w') as f:
        for mac in mac_addresses:
            f.write(mac + '\n')

    print(f"[+] Wrote {len(mac_addresses)} MAC addresses")

    # Show first few MACs
    print("\n[*] First 5 MAC addresses:")
    for i, mac in enumerate(mac_addresses[:5]):
        print(f"    {i+1}. {mac}")

    if len(mac_addresses) > 5:
        print(f"    ... ({len(mac_addresses) - 5} more)")

    # Statistics
    print("\n" + "=" * 64)
    print("  Encoding Summary")
    print("=" * 64)
    print(f"  Original size:     {len(data)} bytes")
    print(f"  MAC addresses:     {len(mac_addresses)}")
    print(f"  Bytes per MAC:     6")
    print(f"  Total encoded:     {len(mac_addresses) * 6} bytes")
    print(f"  Padding added:     {len(mac_addresses) * 6 - len(data)} bytes")
    print(f"  Separator:         '{separator}'")
    print(f"  Output file:       {output_file}")
    print("=" * 64)

    print("\n[+] Encoding complete!")
    print(f"\n[*] To use with loader:")
    print(f"    loader.exe -mac {output_file}")
    print()

    return 0

if __name__ == '__main__':
    sys.exit(main())
