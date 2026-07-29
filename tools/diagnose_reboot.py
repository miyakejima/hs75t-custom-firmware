#!/usr/bin/env python3
import sys
import time
import subprocess
import os

try:
    import hid
except ImportError:
    print("ERROR: 'hid' module not installed.")
    sys.exit(1)

VID = 0x05AC
PID = 0x0256

HANDSHAKE_PAYLOAD = [0x21, 0x0A, 0x00, 0x03, 0x00]
HFD_MAGIC = [0xAA, 0x42, 0x89, 0x5A, 0xFF, 0x71, 0x62, 0xCC]
REPORT_SIZE = 64

def get_usb_devices_ps():
    cmd = [
        "powershell",
        "-NoProfile",
        "-Command",
        "Get-PnpDevice -PresentOnly | Where-Object { $_.InstanceId -like '*USB*' } | ForEach-Object { 'Name: ' + $_.FriendlyName + ' , Class: ' + $_.Class + ' , ID: ' + $_.InstanceId }"
    ]
    try:
        out = subprocess.check_output(cmd).decode('utf-8', errors='ignore')
        return out
    except Exception as e:
        return str(e)

print("Capturing USB devices BEFORE reboot...")
before = get_usb_devices_ps()

found = False
for d in hid.enumerate(VID, PID):
    if d['interface_number'] == 0 and d['usage_page'] == 0x0001 and d['usage'] == 0x0006:
        found = True
        path = d['path']
        print("Found keyboard interface. Sending reboot sequence...")
        dev = hid.device()
        try:
            dev.open_path(path)
            # Handshake
            dev.send_feature_report([0x00] + HANDSHAKE_PAYLOAD + [0x00]*(REPORT_SIZE - len(HANDSHAKE_PAYLOAD)))
            time.sleep(0.05)
            # Magic
            dev.send_feature_report([0x00] + HFD_MAGIC + [0x00]*(REPORT_SIZE - len(HFD_MAGIC)))
            dev.close()
            print("Sequence sent successfully.")
        except Exception as e:
            print("Failed to send: %s" % e)
            sys.exit(1)

if not found:
    print("ERROR: Keyboard not found! Make sure it is connected in wired mode.")
    sys.exit(1)

print("Waiting 4 seconds for USB re-enumeration...")
time.sleep(4.0)

print("Capturing USB devices AFTER reboot...")
after = get_usb_devices_ps()

diag_file = os.path.join(os.path.dirname(__file__), "reboot_diagnostics.txt")
with open(diag_file, "w", encoding="utf-8") as f:
    f.write("=== USB DEVICES BEFORE REBOOT ===\n")
    f.write(before)
    f.write("\n\n=== USB DEVICES AFTER REBOOT ===\n")
    f.write(after)

print()
print("Diagnostics complete!")
print("Results saved to: %s" % diag_file)
print("You can now unplug and replug your keyboard to restore normal mode.")
