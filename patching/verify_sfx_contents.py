# Verify the SFX exe we built is actually different from the vendor exe
import zipfile
import os

VENDOR_EXE = r'<path-to-file>'
PATCHED_V2 = r'<path-to-file>'

def extract_hex_from_sfx(path):
    with zipfile.ZipFile(path, 'r') as zf:
        names = zf.namelist()
        print(f'  ZIP entries: {names}')
        for n in names:
            # NOTE: "SN32F240" below is the VENDOR'S own naming inside their SFX archive.
            # The actual chip is HFD2201KBA (= SONiX SN32F248B rebrand). Do NOT change this
            # string or the search will fail to find the vendor's file.
            if 'SN32F240' in n and n.endswith('.hex'):
                data = zf.read(n)
                print(f'  {n}: {len(data)} bytes')
                return data, n
    return None, None

print('=== VENDOR EXE ===')
vendor_hex, vendor_name = extract_hex_from_sfx(VENDOR_EXE)

if os.path.exists(PATCHED_V2):
    print(f'\n=== PATCHED V2 EXE ===')
    patched_hex, patched_name = extract_hex_from_sfx(PATCHED_V2)
    
    if vendor_hex and patched_hex:
        if vendor_hex == patched_hex:
            print('\n*** CRITICAL: THE HEX FILES ARE IDENTICAL! ***')
            print('*** THE PATCH WAS NEVER WRITTEN INTO THE SFX! ***')
        else:
            print(f'\nHex files differ! Vendor={len(vendor_hex)}, Patched={len(patched_hex)}')
            # Find first difference
            min_len = min(len(vendor_hex), len(patched_hex))
            for i in range(min_len):
                if vendor_hex[i] != patched_hex[i]:
                    print(f'First difference at byte {i}:')
                    print(f'  Vendor:  {vendor_hex[max(0,i-5):i+20]}')
                    print(f'  Patched: {patched_hex[max(0,i-5):i+20]}')
                    break
else:
    print(f'\nPatched V2 exe not found at {PATCHED_V2}')
    # Check V3
    V3 = r'<path-to-file>'
    if os.path.exists(V3):
        print(f'\n=== PATCHED V3 EXE ===')
        patched_hex, patched_name = extract_hex_from_sfx(V3)
        if vendor_hex and patched_hex:
            if vendor_hex == patched_hex:
                print('\n*** CRITICAL: THE HEX FILES ARE IDENTICAL! ***')
            else:
                print(f'\nHex files differ! Vendor={len(vendor_hex)}, Patched={len(patched_hex)}')

