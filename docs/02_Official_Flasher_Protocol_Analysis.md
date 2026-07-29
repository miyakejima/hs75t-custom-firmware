# Reverse-Engineered HelloGanss Flashing Protocol (SnxHidLib.DLL)

This document contains the low-level USB HID protocol analysis of the official HelloGanss flasher utility (`DeviceDriver.exe` / `SnxHidLib.DLL`). This knowledge is critical for understanding flasher behaviors and ensuring flashing operations do not brick your keyboard.

---

## 1. HID Packet Communication Basics

All flasher communication is encapsulated inside standard 64-byte USB HID feature reports. The Report ID (Byte 0) is always set to `0x00` in the buffer before sending to HIDAPI.

### Command Structure
Command headers are formatted as follows:
*   **Byte 0:** Command ID (e.g., `0x04` for Erase, `0x05` for Program)
*   **Bytes 1–2:** Command Base Magic (`0x55AA`, written as little-endian `AA 55`)
*   **Bytes 3–63:** Command-specific arguments (addresses, sizes, offsets)

---

## 2. Low-Level Commands Mapped

| Command ID | Macro Constant | Byte Sequence (Little-Endian) | Description |
| :--- | :--- | :--- | :--- |
| **`0x01`** | `CMD_GET_FW_VERSION` | `01 AA 55 00 00 00 00 00` | Handshake command to read the MCU's bootloader version and Chip ID. |
| **`0x04`** | `CMD_ENABLE_ERASE` | `04 AA 55 00 <start_page_2> 00 00 <end_page_2>` | Erases flash sectors between `start_page` and `end_page`. |
| **`0x05`** | `CMD_ENABLE_PROGRAM` | `05 AA 55 00 <offset_4> <packets_count_4>` | Sets the target write offset and initiates the programming stream. |
| **`0x07`** | `CMD_RETURN_USER_MODE` | `07 AA 55 00 00 ...` | Resets the MCU and reboots it back into user application mode. |

---

## 3. Flash Erase Behavior (Critical Finding)

During an update, the flasher executes:
```c
if (chip != SN240B && chip != SN260) {
    ok = erase_flash(handle, 0, USER_ROM_PAGES, BLANK_CHECKSUM);
}
```
### Implications for the HS75T (HFD2201KBA / SN32F248B equivalent)
1.  **Mass Erase:** The HS75T chip (`HFD2201KBA`, a rebranded SONiX `SN32F248B`) does not match either `SN240B` or `SN260`, so it falls into the `true` block. The flasher erases from page `0` to page `64` (the entire user ROM area).
2.  **Sector 0 Overwrite:** This means **any flash operation performed by the official Ganss flasher will completely wipe Sector 0**.
3.  **The Blank Boot Brick:** If you write a firmware offset binary (e.g., targeting `0x1000`) using a tool that wipes page 0, the first 4KB of flash remains blank. On boot, the CPU reads the empty reset vector at `0x0000` and immediately bricks.
