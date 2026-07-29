# Check if the vendor flasher does ANY verification/checksum of the hex file
# that might cause it to silently reject our modified file
import zipfile

VENDOR_EXE = r'<path-to-file>'

with zipfile.ZipFile(VENDOR_EXE) as z:
    ini = z.read('Settings/UISettings.ini')
    print('=== UISettings.ini ===')
    print(ini.decode('ascii', errors='replace'))

# Also check all DLL files in the extracted flasher directory
import os, glob
flasher_dirs = [
    r'<path-to-file>',
]
for d in flasher_dirs:
    if os.path.exists(d):
        print(f'\n=== Files in {d} ===')
        for f in os.listdir(d):
            fpath = os.path.join(d, f)
            if os.path.isfile(fpath):
                print(f'  {f}: {os.path.getsize(fpath)} bytes')

