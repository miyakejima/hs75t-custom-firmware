import sys
import time
import hid

VID = 0x05AC
PID = 0x0256

# Try both: 0x0A (corrected) and 0x00 (old) to compare
HANDSHAKE_CORRECTED = [0x21, 0x0A, 0x00, 0x03, 0x00]
HANDSHAKE_OLD = [0x21, 0x00, 0x00, 0x03, 0x00]
REPORT_SIZE = 64

def test_handshake(payload, name):
    print(f"\n--- Testing Handshake: {name} ---")
    found = False
    for d in hid.enumerate(VID, PID):
        if d['interface_number'] == 0 and d['usage_page'] == 0x0001 and d['usage'] == 0x0006:
            found = True
            path = d['path']
            dev = hid.device()
            try:
                dev.open_path(path)
                
                # Send Handshake
                report = [0x00] + payload + [0x00] * (REPORT_SIZE - len(payload))
                print("Sending Feature Report...")
                dev.send_feature_report(report)
                
                # Wait a short moment
                time.sleep(0.1)
                
                # Read response using Feature Report (get_feature_report) instead of raw read
                print("Reading Feature Report response...")
                res = dev.get_feature_report(0, REPORT_SIZE + 1)
                if res:
                    print(f"Response: {' '.join(f'{b:02x}' for b in res)}")
                else:
                    print("No response received.")
                dev.close()
            except Exception as e:
                print(f"Failed: {e}")
                try: dev.close()
                except: pass
    if not found:
        print("Keyboard not found!")

test_handshake(HANDSHAKE_CORRECTED, "Corrected (0x0A)")
test_handshake(HANDSHAKE_OLD, "Old (0x00)")
