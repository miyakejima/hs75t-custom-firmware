import zipfile

VENDOR_EXE = r'<path-to-file>'

with zipfile.ZipFile(VENDOR_EXE) as z:
    ini = z.read('Settings/UISettings.ini')
    # write to file and read back
    with open('temp_ini.txt', 'wb') as f:
        f.write(ini)

with open('temp_ini.txt', 'rb') as f:
    for line in f:
        try:
            print(line.decode('utf-8', errors='replace').rstrip())
        except:
            print(repr(line))

