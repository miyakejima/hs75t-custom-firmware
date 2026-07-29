import zipfile
import shutil

SOURCE_EXE = r"<path-to-file>"
TARGET_EXE = r"<path-to-file>"
PAYLOAD_BIN = r"<path-to-file>"
TEMP_ZIP = r"<path-to-file>"

SFX_STUB_SIZE = 175616

with open(SOURCE_EXE, 'rb') as f:
    exe_data = f.read()

sfx_stub = exe_data[:SFX_STUB_SIZE]
zip_data = exe_data[SFX_STUB_SIZE:]

with open(TEMP_ZIP, 'wb') as f:
    f.write(zip_data)

with zipfile.ZipFile(TEMP_ZIP, 'r') as zin:
    with zipfile.ZipFile(TEMP_ZIP + "_new.zip", 'w', zipfile.ZIP_DEFLATED) as zout:
        for item in zin.infolist():
            # NOTE: "SN32F240" below is the VENDOR'S own filename inside their SFX archive.
            # The actual chip is HFD2201KBA (= SONiX SN32F248B rebrand). Do NOT rename this string
            # or the script will fail to find the file in the vendor package.
            if item.filename == "SN32F240_DRY_HS75T_V115_20220927.bin":
                with open(PAYLOAD_BIN, 'rb') as pf:
                    zout.writestr(item, pf.read())
            else:
                zout.writestr(item, zin.read(item.filename))

with open(TEMP_ZIP + "_new.zip", 'rb') as f:
    new_zip_data = f.read()

with open(TARGET_EXE, 'wb') as f:
    f.write(sfx_stub)
    f.write(new_zip_data)

print("V2 Firmware Flasher built successfully!")

