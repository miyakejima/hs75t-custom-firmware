"""
Check if the vendor flasher DLL sends a reboot-to-bootloader command.
Looking for USB HID output/feature report that triggers ISP mode.
"""
import struct
from pathlib import Path

# Look at the disassembly output files for ISP-related commands
files_to_check = [
    r"<path-to-file>",
    r"<path-to-file>",
]

for f in files_to_check:
    p = Path(f)
    if p.exists():
        text = p.read_text(errors='replace')
        print(f"=== {p.name} ({len(text)} bytes) ===")
        # Print first 2000 chars
        print(text[:3000])
        print("...")
    else:
        print(f"NOT FOUND: {f}")

