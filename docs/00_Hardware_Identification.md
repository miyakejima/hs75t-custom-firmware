# HS75T Hardware Identification — Confirmed Facts

> **This document is the ground truth for all hardware identification.**
> All other files in this workspace must agree with this document.
> Any conflicting reference to "SN32F240" as the actual chip identity is incorrect.

---

## Keyboard

| Property | Value | Source |
|---|---|---|
| Brand / Model | HelloGanss HS75T | Physical label |
| USB Vendor ID | `0x373B` | Windows registry (`VID_373B`) |
| USB Vendor Name | Shenzhen Yizhita Technology Co., Ltd. | USB-IF VID database |
| USB Product ID (wired mode) | `0x1058` | Windows registry (`PID_1058`) |
| USB Revision | `REV_0001` | Windows registry |
| USB Interfaces | 3 (MI_00, MI_01, MI_02) | Windows registry |
| PCB Model | EPC-M80U2001 V1.5 | PCB silkscreen |
| PCB Date | 2022/09/28 | PCB silkscreen |
| PCB Reference | M80 HS75T/HFD | PCB silkscreen |

---

## Main MCU (Key Scanning, Macro Execution)

| Property | Value | Source |
|---|---|---|
| Chip marking | `HFD2201KBA` | Physical chip (large QFP, labeled U3 on PCB) |
| Actual equivalent | **SONiX SN32F248B** (rebrand) | SonixQMK documentation |
| Manufacturer | HFD (Huafenda) — rebrands Sonix SN32 family | SonixQMK documentation |
| Architecture | **ARM Cortex-M0** | Binary vector table analysis + SonixQMK |
| Instruction set | **Thumb / Thumb-2** | Binary analysis (odd reset vector = Thumb bit) |
| Package | **LQFP-64** (64 pins) | SonixQMK docs + photo |
| Flash size | **64 KB** | Binary file size = 65,536 bytes exactly |
| SRAM size | **8 KB** | MSP = `0x20001608` (above 4KB limit, below 8KB) |
| Flash base address | `0x00000000` | ARM Cortex-M vector table at offset 0 |
| SRAM base address | `0x20000000` | Initial Stack Pointer confirms |
| Initial SP (from binary) | `0x20001608` | Offset 0x00 of firmware binary |
| Reset vector (from binary) | `0x000058B5` (Thumb, code at `0x58B4`) | Offset 0x04 of firmware binary |

### Key Distinction: NOT SN32F240

| | **SN32F240** (wrong assumption) | **SN32F248B** (confirmed) |
|---|---|---|
| Package | LQFP-48 | **LQFP-64** |
| SRAM | 4 KB | **8 KB** |
| Flash | 64 KB | 64 KB (same) |
| Architecture | ARM Cortex-M0 | ARM Cortex-M0 (same) |

The firmware binary was originally mislabeled `SN32F240_dry_payload.bin` in this workspace.
It has been renamed to `HFD2201KBA_SN32F248B_dry_payload.bin`.

---

## Wireless Chip (Bluetooth / 2.4 GHz)

| Property | Value | Source |
|---|---|---|
| Chip marking | `HFD550HSFS` | Physical chip (small QFN near ANT2 antenna) |
| Function | Bluetooth + 2.4 GHz wireless radio | PCB position (near antenna) |
| Relevance to macro project | **None** — this chip is not involved in macro execution | — |

---

## Firmware Binary (Stock)

| Property | Value |
|---|---|
| Filename in workspace | `01_Stock_Firmware/HFD2201KBA_SN32F248B_dry_payload.bin` |
| Filename inside vendor SFX archive | `SN32F240_DRY_HS75T_V115_20220927.bin` *(vendor's own naming — do not change)* |
| Size | 65,536 bytes (64 KB) |
| Architecture confirmed | ARM Cortex-M0, Thumb mode |
| Ghidra decompilation | Valid — performed with correct ARM Cortex-M0 settings |

---

## How This Was Verified

1. **Physical inspection** — chip markings `HFD2201KBA` and `HFD550HSFS` read directly from the PCB
2. **USB registry** — `VID_373B & PID_1058` confirmed from Windows device registry
3. **VID lookup** — `0x373B` = Shenzhen Yizhita Technology Co., Ltd. (USB-IF database)
4. **SonixQMK docs** — explicitly lists `HFD2201KBA → SONiX SN32F248B, ARM Cortex-M0, LQFP-64`
5. **Binary vector table analysis** — MSP at `0x20001608` proves 8KB SRAM; reset vector `0x000058B5` (odd) proves ARM Thumb; file size = 64KB
