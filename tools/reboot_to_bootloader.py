#!/usr/bin/env python3
"""
HS75T Bootloader Entry Tool
Sends the sequence of HID Feature Reports to put the keyboard into ROM bootloader mode.
  Bootloader: VID:0x0C45 PID:0x7040 (SN32F248B ROM ISP)

Sequence parsed from decompiled firmware:
  1. Handshake Report:
     - Byte 0: 0x21 ('!')
     - Byte 1: 0x0A (Command subtype index 10 to select FUN_000015e6)
     - Byte 3: 0x03 (Sub-command to select FUN_000015b2)
     - Byte 4: 0x00
     Transitions state machine to wait-state 1.
  2. Magic Report:
     - Bytes 0-7: HFD magic bytes (AA 42 89 5A FF 71 62 CC).
     Triggers system reset and jumps to ROM bootloader.

This script targets Interface 0 (Keyboard, UsagePage 0x0001, Usage 0x0006), which is the ONLY
interface on the HS75T that supports Feature Reports (MaxFeatureReportLength = 65).
"""

import sys
import time

try:
    import hid
except ImportError:
    print("ERROR: 'hid' module not installed.")
    print("Run: pip install hidapi")
    input("\nPress Enter to exit...")
    sys.exit(1)

VID = 0x05AC
PID = 0x0256

# Corrected Handshake: Byte 1 is 0x0A (switch index 10) to call FUN_000015e6
HANDSHAKE_PAYLOAD = [0x21, 0x0A, 0x00, 0x03, 0x00]

# Magic bytes (0x5A8942AA and 0xCC6271FF in little-endian)
HFD_MAGIC = [
    0xAA, 0x42, 0x89, 0x5A,   # 0x5A8942AA
    0xFF, 0x71, 0x62, 0xCC    # 0xCC6271FF
]

REPORT_SIZE = 64

def list_devices():
    print("  --- HID devices at VID 0x%04X PID 0x%04X ---" % (VID, PID))
    found = False
    for d in hid.enumerate(VID, PID):
        found = True
        print("  Iface:%d  UsagePage:0x%04X  Usage:0x%04X  %s" % (
            d['interface_number'], d['usage_page'], d['usage'], d['product_string']))
        print("    path: %s" % str(d['path']))
    if not found:
        print("  (none found — check USB connection)")

def send_hfd_reboot():
    list_devices()
    print()

    tried = 0
    for d in hid.enumerate(VID, PID):
        if d['interface_number'] == 0 and d['usage_page'] == 0x0001 and d['usage'] == 0x0006:
            tried += 1
            path = d['path']
            print("Targeting Keyboard interface (Iface 0)...")
            dev = hid.device()
            try:
                dev.open_path(path)
                
                # 1. Send Handshake Report
                print("Sending Handshake (Report 1 of 2)...")
                report1 = [0x00] + HANDSHAKE_PAYLOAD + [0x00] * (REPORT_SIZE - len(HANDSHAKE_PAYLOAD))
                dev.send_feature_report(report1)
                
                # Short delay for state transition in keyboard MCU
                time.sleep(0.05)
                
                # 2. Send Magic Report
                print("Sending Reboot Magic (Report 2 of 2)...")
                report2 = [0x00] + HFD_MAGIC + [0x00] * (REPORT_SIZE - len(HFD_MAGIC))
                dev.send_feature_report(report2)
                
                dev.close()
                print()
                print("SUCCESS - Reboot sequence sent!")
                print("Keyboard should now reboot and enter bootloader mode.")
                return True
            except Exception as e:
                print("  Failed: %s" % e)
                try: dev.close()
                except: pass

    print()
    if tried == 0:
        print("ERROR: Keyboard interface (Iface 0, UsagePage 0x0001, Usage 0x0006) not found!")
        print("Make sure the keyboard is connected in wired mode.")
    return False

if __name__ == '__main__':
    print("=" * 60)
    print("  HS75T Bootloader Entry Tool (Wired Mode)")
    print("=" * 60)
    print()
    send_hfd_reboot()
    print()
    input("Press Enter to exit...")
