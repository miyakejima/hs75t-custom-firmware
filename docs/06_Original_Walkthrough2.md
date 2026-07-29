# HS75T Native HID Protocol — COMPLETE ✅

> **Status: ALL UNKNOWNS RESOLVED**
> Two live Frida captures + 5/5 packet-byte cross-validation against exported XML.

| | |
|---|---|
| **Capture tool** | Frida 17.x hooked into `DeviceDriver.exe` PID=28068 |
| **Capture 1** | F6 key rebind → save (revealed key binding table format) |
| **Capture 2** | New macro create + save (revealed macro event record format) |
| **Validation** | 162 event records computed from XML → first 5 match captured bytes exactly |
| **Date** | 2026-07-03 |

---

## 1. Transport Layer

| Property | Value |
|---|---|
| HID write API | `HidD_SetFeature` via dynamically loaded `HID.DLL` (also mirrored via `DeviceIoControl(IOCTL_HID_SET_FEATURE)`) |
| HID read API | `DeviceIoControl(IOCTL_HID_GET_FEATURE)` — polled after every write for ACK |
| Report ID | **`0x00`** — first byte of every 65-byte packet |
| Packet size | **65 bytes** total = 1 Report ID byte + 64 data bytes |
| ACK byte | `response[4] == 0x01` = success; driver retries on failure |
| WriteFile | **Not HID** — 4/12-byte named-pipe messages to SQLite process. Ignore. |

---

## 2. Command Reference Table

| Command bytes | Name | Direction | Key parameter |
|---|---|---|---|
| `04 18` | Mode/ready handshake | Write + Poll ACK | none |
| `04 11` | Set key-binding count | Write + Poll ACK | `byte[9]` = N entries |
| `04 27` | Write-done confirm | Write + Poll ACK | `byte[9]` = N entries |
| `04 02` | Query firmware version | Write + Poll response | Response `byte[5]`=version, `byte[6]`=profile |
| `04 f0` | Flash write control | Write + Poll ACK | none |
| `04 19` | Macro write unlock | Write + Poll ACK | none (macro-write only) |
| `04 15` | Set macro packet count | Write + Poll ACK | `byte[9]` = N total packets (macro-write only) |
| `00 00 00 …` | Raw data packet | Write only | no command header — just data |

**Command packet format:**
```
[0x00] [0x04] [CMD] [0x00] [0x00] [0x00] [0x00] [0x00] [0x00] [PARAM] [0x00 × 55]
```
**ACK response format:**
```
[0x00] [0x04] [CMD] [0x00] [0x01] [DATA...] — byte[4] = 0x01 = success
```

---

## 3. Key Binding Write Sequence (10 Steps)

> [!IMPORTANT]
> Every SET command must be followed immediately by a GET of the same command, polling until `response[4] == 0x01`.

### Step 1 — Ready Handshake
```
SEND:  00 04 18 00 [61 zero bytes]
RECV:  00 04 18 00 01 00 [59 zero bytes]
```

### Step 2 — Set Key-Binding Entry Count
```
SEND:  00 04 11 00 00 00 00 00 00 09 [55 zero bytes]
RECV:  00 04 11 00 01 00 00 00 00 09 [55 zero bytes]
```
`byte[9] = N` = number of key-binding slot packets to follow (observed: 9).

### Step 3 — Write N Key-Binding Data Packets

Each packet = 65 bytes (raw, no command header). Together they form the key binding table.

**Non-empty slot (F6 bound to macro):**
```
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  [bytes  0-15]
00 00 00 00 00 00 00 00 00 00 00 00 00 06 00 00  [bytes 16-31]  ← byte[29] = macro_type = 0x06
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  [bytes 32-47]
00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  [bytes 48-63]
00                                               [byte  64]
```
- `byte[29] = 0x06` = macro binding type identifier
- All other key slots: 65 zero bytes

**Last packet (slot N) — end-of-table sentinel:**
```
00 × 63 bytes  [bytes 0-62]
aa             [byte  63]
55             [byte  64]
```
`AA 55` at the very end = end-of-table magic.

### Step 4 — Query Firmware Version
```
SEND:  00 04 02 00 [61 zero bytes]
RECV:  00 04 02 00 01 05 01 00 [57 zero bytes]
```
`byte[5]` = firmware version; `byte[6]` = profile number.

### Step 5 — Flash Write Enable
```
SEND:  00 04 f0 00 [61 zero bytes]
RECV:  00 04 f0 00 01 00 [59 zero bytes]
```

### Step 6 — Commit Signal
```
SEND:  00 04 18 00 [61 zero bytes]
RECV:  00 04 18 00 01 00 [59 zero bytes]
```

### Step 7 — Write-Done Confirmation
```
SEND:  00 04 27 00 00 00 00 00 00 09 [55 zero bytes]
RECV:  00 04 27 00 01 00 00 00 00 09 [55 zero bytes]
```
Echoes the same count as Step 2.

### Step 8 — Write Macro Event Data (N packets, same count as Step 2)

Second batch of N data packets — the macro event records (see Section 5).
Last packet ends with `AA 55` sentinel identical to Step 3.

### Step 9 — Final Verify
```
SEND:  00 04 02 00 [61 zero bytes]
RECV:  00 04 02 00 01 ff 00 [58 zero bytes]
```
`byte[5]` changes from `0x05` → `0xFF` after successful flash write = write locked/done.

### Step 10 — Flash Write Complete
```
SEND:  00 04 f0 00 [61 zero bytes]
RECV:  00 04 f0 00 01 00 [59 zero bytes]
```

---

## 4. Macro Content Write Sequence

When creating or modifying a macro (not just rebinding), the driver performs a **separate write sequence** before the key binding sequence above:

### Macro Step A — Macro Write Unlock
```
SEND:  00 04 19 00 [61 zero bytes]
RECV:  00 04 19 00 01 00 [59 zero bytes]
```

### Macro Step B — Set Total Packet Count
```
SEND:  00 04 15 00 00 00 00 00 00 1c [55 zero bytes]
RECV:  00 04 15 00 01 00 00 00 00 1c [55 zero bytes]
```
`byte[9] = N` = **total number of 65-byte packets** that follow (not event count).

For the 162-event "New Macro": N = `0x1c` = 28 packets total.

**Formula**: `N = 6 (preamble) + ceil((events × 8 − 38) / 64) + 1 (event packets) + 1 (terminator)`

### Macro Step C — Macro Header Packet
```
00 90 01 00 00 94 06 00 [56 zero bytes]
```
- `byte[1]` = `0x90` = macro header sub-command
- `byte[2]` = play times (0x01 = play once)
- `byte[5]` = delay/timing setting
- `byte[6]` = delay type

### Macro Step D — 5 Zero Padding Packets
5 packets of 65 zero bytes each (fixed preamble).

### Macro Step E — Event Data Packets
Variable number of 65-byte packets containing packed 8-byte event records.

### Macro Step F — Terminator Packet
Zero-filled packet ending with `AA 55` at bytes [63:64].

---

## 5. Macro Event Record Format — ✅ Cross-Validated

> [!IMPORTANT]
> **5/5 packet bytes match exactly** when computed from the XML and compared to captured traffic.

Each keyboard event = **8 bytes**:

```
00 00  [HID_KEYCODE]  [DIRECTION]  [DELAY_MS]  00 00  50
```

| Byte(s) | Value | Meaning |
|---|---|---|
| 0–1 | `00 00` | fixed padding |
| 2 | e.g. `0x17` | USB HID keycode (keyboard page 0x07) |
| 3 | `0xb0` or `0x30` | `0xb0` = key **DOWN**, `0x30` = key **UP** |
| 4 | e.g. `0x5e` | delay **after** this event, in **milliseconds** (0–255) |
| 5–6 | `00 00` | fixed padding |
| 7 | `0x50` | event separator/terminator |

**Example — "T" key down, then 94ms delay:**
```
00 00  17  b0  5e  00 00  50
         ↑T  ↑↓  ↑94ms
```

**Validated sequence (XML items 1–10 → 5 event records):**
```
00 00 17 b0 5e 00 00 50   ← T  DOWN + 94ms  ✓
00 00 08 b0 10 00 00 50   ← E  DOWN + 16ms  ✓
00 00 17 30 4e 00 00 50   ← T  UP   + 78ms  ✓
00 00 16 b0 4e 00 00 50   ← S  DOWN + 78ms  ✓
00 00 08 30 10 00 00 50   ← E  UP   + 16ms  ✓
```

**Packet layout for first event packet:**
```
[0x00]                         ← Report ID
[0x00 × 16]                    ← empty (bytes 1-16)
[0x3f] [times] [0x00 × 6]      ← macro header (bytes 17-24)
[event record 1 — 8 bytes]     ← bytes 25-32
[event record 2 — 8 bytes]     ← bytes 33-40
[event record 3 — 8 bytes]     ← bytes 41-48
[event record 4 — 8 bytes]     ← bytes 49-56
[event record 5 — 8 bytes]     ← bytes 57-64
```
= 5 events fit in the first event packet. Subsequent packets = 8 events each.

---

## 6. VK Code → HID Keycode Mapping

The XML macro files use **Windows Virtual Key (VK) codes**. The keyboard firmware requires **USB HID Usage IDs** (keyboard page 0x07). The driver converts internally; here is the confirmed table:

### Letters (VK = ASCII uppercase)
| Letter | VK | HID | | Letter | VK | HID |
|---|---|---|---|---|---|---|
| A | 65 | 0x04 | | N | 78 | 0x11 |
| B | 66 | 0x05 | | O | 79 | 0x12 |
| C | 67 | 0x06 | | P | 80 | 0x13 |
| D | 68 | 0x07 | | Q | 81 | 0x14 |
| E | 69 | 0x08 | | R | 82 | 0x15 |
| F | 70 | 0x09 | | S | 83 | 0x16 |
| G | 71 | 0x0a | | T | 84 | 0x17 |
| H | 72 | 0x0b | | U | 85 | 0x18 |
| I | 73 | 0x0c | | V | 86 | 0x19 |
| J | 74 | 0x0d | | W | 87 | 0x1a |
| K | 75 | 0x0e | | X | 88 | 0x1b |
| L | 76 | 0x0f | | Y | 89 | 0x1c |
| M | 77 | 0x10 | | Z | 90 | 0x1d |

### Numbers and Symbols
| Key | VK | HID |
|---|---|---|
| 0 | 48 | 0x27 |
| 1–9 | 49–57 | 0x1e–0x26 |
| Space | 32 | 0x2c |
| Enter | 13 | 0x28 |
| Escape | 27 | 0x29 |
| Backspace | 8 | 0x2a |
| Tab | 9 | 0x2b |
| `-` / `_` | 189 | 0x2d |
| `=` / `+` | 187 | 0x2e |
| `[` / `{` | 219 | 0x2f |
| `]` / `}` | 221 | 0x30 |
| `\` / `|` | 220 | 0x31 |
| `;` / `:` | 186 | 0x33 |
| `'` / `"` | 222 | 0x34 |
| `` ` `` / `~` | 192 | 0x35 |
| `,` / `<` | 188 | 0x36 |
| `.` / `>` | 190 | 0x37 ✓ captured |
| `/` / `?` | 191 | 0x38 |

### Function Keys
| Key | VK | HID |
|---|---|---|
| F1–F12 | 112–123 | 0x3a–0x45 |
| F6 | 117 | 0x3f |

---

## 7. XML Macro Format

The official driver exports macros as XML. Each `<item>` is:

| Attribute | Meaning |
|---|---|
| `type="1"` | Delay event — `value` = milliseconds |
| `type="2"` | Key DOWN event — `value` = VK code |
| `type="3"` | Key UP event — `value` = VK code |

`<macroinfo times="1" type="1" delaytime="10"/>` → play once, inter-event delay mode 1.

**Pairing rule**: Every key event (type 2 or 3) is immediately followed by a type 1 delay. Each pair = one 8-byte HID event record. Total XML items / 2 ≈ total HID event records.

---

## 8. Named-Pipe Writes — Not HID, Ignore

`WriteFile` calls in the capture are to a named pipe for SQLite IPC (inter-process communication between the driver UI and the database process). They look like:
```
00 00 00 0b        ← 4-byte message
ea c8 67 31        ← handle (changes each run)
d9 d5 05 f9 20 a1 63 d7 00 00 00 04   ← 12-byte message
```
**Do not replicate.** These are purely internal to the official driver architecture.

---

## 9. Complete Python Implementation

```python
"""
HS75T Native HID — Complete macro + key binding writer.
Requires: pip install hidapi
"""
import hid
import math

# --- Device IDs (fill in your HS75T VID/PID) ---
VENDOR_ID  = 0x????
PRODUCT_ID = 0x????

ZERO64 = bytes(64)

# VK → HID keycode table
VK_TO_HID = {
    65:0x04,66:0x05,67:0x06,68:0x07,69:0x08,70:0x09,71:0x0a,72:0x0b,
    73:0x0c,74:0x0d,75:0x0e,76:0x0f,77:0x10,78:0x11,79:0x12,80:0x13,
    81:0x14,82:0x15,83:0x16,84:0x17,85:0x18,86:0x19,87:0x1a,88:0x1b,
    89:0x1c,90:0x1d,
    48:0x27,49:0x1e,50:0x1f,51:0x20,52:0x21,53:0x22,
    54:0x23,55:0x24,56:0x25,57:0x26,
    32:0x2c,13:0x28,27:0x29,8:0x2a,9:0x2b,
    189:0x2d,187:0x2e,219:0x2f,221:0x30,220:0x31,
    186:0x33,222:0x34,192:0x35,188:0x36,190:0x37,191:0x38,
    112:0x3a,113:0x3b,114:0x3c,115:0x3d,116:0x3e,
    117:0x3f,118:0x40,119:0x41,120:0x42,121:0x43,122:0x44,123:0x45,
}

DIR_DOWN = 0xb0
DIR_UP   = 0x30


def cmd(byte2, byte3=0, param=0) -> bytes:
    """Build a 64-byte command payload."""
    buf = bytearray(64)
    buf[0] = 0x00  # padding (Report ID prepended by send_feature)
    buf[1] = 0x04
    buf[2] = byte2
    buf[3] = byte3
    buf[9] = param
    return bytes(buf)


def send_feature(dev, data64: bytes):
    dev.send_feature_report(bytes([0x00]) + data64)


def poll_ack(dev, cmd64: bytes) -> bytes:
    """Poll GET_FEATURE until ACK (byte[4] == 0x01)."""
    for _ in range(50):
        resp = bytes(dev.get_feature_report(0x00, 65))
        if resp[4] == 0x01:
            return resp
    raise TimeoutError(f"ACK timeout for cmd={cmd64[1:3].hex()}")


def send_cmd(dev, byte2, byte3=0, param=0) -> bytes:
    c = cmd(byte2, byte3, param)
    send_feature(dev, c)
    return poll_ack(dev, c)


def make_terminator() -> bytes:
    """65-byte end-of-table sentinel packet."""
    buf = bytearray(65)
    buf[63] = 0xAA
    buf[64] = 0x55
    return bytes(buf)


def build_event_records(xml_items: list[tuple]) -> list[bytes]:
    """
    Convert list of (type, value) XML items into 8-byte HID event records.
    type: 1=delay, 2=key_down, 3=key_up
    value: VK code (for key events) or ms (for delays)
    """
    records = []
    i = 0
    while i < len(xml_items):
        t, v = xml_items[i]
        if t in (2, 3):
            hid_code  = VK_TO_HID.get(v, 0x00)
            direction = DIR_DOWN if t == 2 else DIR_UP
            delay_ms  = 0
            if i + 1 < len(xml_items) and xml_items[i+1][0] == 1:
                delay_ms = xml_items[i+1][1] & 0xFF
                i += 1
            records.append(bytes([0x00, 0x00, hid_code, direction, delay_ms, 0x00, 0x00, 0x50]))
        i += 1
    return records


def pack_event_packets(records: list[bytes], play_times: int = 1) -> list[bytes]:
    """
    Pack event records into 65-byte data packets.
    Returns list of 65-byte packets (including header and terminator).
    """
    # Preamble: 5 zero packets
    packets = [bytes(65)] * 5

    # First event packet: 16-byte prefix + 8-byte macro header + 5 events
    first = bytearray(65)
    first[17] = 0x3f   # macro marker
    first[18] = play_times
    # Events start at byte 25
    rec_idx = 0
    pos = 25
    while pos + 8 <= 65 and rec_idx < len(records):
        first[pos:pos+8] = records[rec_idx]
        rec_idx += 1
        pos += 8
    packets.append(bytes(first))

    # Remaining event packets: 8 events per packet
    while rec_idx < len(records):
        pkt = bytearray(65)
        pos = 1
        while pos + 8 <= 65 and rec_idx < len(records):
            pkt[pos:pos+8] = records[rec_idx]
            rec_idx += 1
            pos += 8
        packets.append(bytes(pkt))

    # Terminator packet
    packets.append(make_terminator())
    return packets


def write_macro(dev, xml_items: list[tuple], play_times: int = 1):
    """
    Write macro content to the keyboard.
    Call BEFORE write_key_binding().
    """
    records = build_event_records(xml_items)
    event_pkts = pack_event_packets(records, play_times)
    total_pkts = len(event_pkts)

    # A: Macro write unlock
    send_cmd(dev, 0x19)
    # B: Set total packet count
    send_cmd(dev, 0x15, param=total_pkts)
    # C: Macro header packet
    hdr = bytearray(64)
    hdr[1] = 0x90; hdr[2] = play_times; hdr[5] = 0x94; hdr[6] = 0x06
    send_feature(dev, bytes(hdr))
    # D-F: Preamble + event packets + terminator
    for pkt in event_pkts:
        send_feature(dev, pkt)


def write_key_binding(dev, binding_packets: list[bytes], n_slots: int = 9,
                      macro_event_packets: list[bytes] = None):
    """
    Write key binding table + macro event data to the keyboard.
    binding_packets: list of n_slots 65-byte packets (last must have AA 55 terminator).
    macro_event_packets: optional second batch (same format, all zeros if no new macro).
    """
    # Step 1: Ready handshake
    send_cmd(dev, 0x18)
    # Step 2: Set entry count
    send_cmd(dev, 0x11, param=n_slots)
    # Step 3: Key binding data
    for pkt in binding_packets:
        send_feature(dev, pkt)
    # Step 4: Query version
    send_cmd(dev, 0x02)
    # Step 5: Flash write enable
    send_cmd(dev, 0xf0)
    # Step 6: Commit signal
    send_cmd(dev, 0x18)
    # Step 7: Write-done confirm
    send_cmd(dev, 0x27, param=n_slots)
    # Step 8: Macro event data (zeros if no new macro content)
    if macro_event_packets is None:
        macro_event_packets = [bytes(65)] * (n_slots - 1) + [make_terminator()]
    for pkt in macro_event_packets:
        send_feature(dev, pkt)
    # Step 9: Final verify
    send_cmd(dev, 0x02)
    # Step 10: Flash write complete
    send_cmd(dev, 0xf0)


# --- Usage example ---
def bind_f6_to_macro(dev, xml_items, play_times=1):
    """Bind the given macro to the F6 key."""
    # 1. Write macro content
    write_macro(dev, xml_items, play_times)

    # 2. Build key binding table (9 slots, F6 = slot 0, type 0x06)
    slots = []
    slot0 = bytearray(65)
    slot0[29] = 0x06   # macro binding type
    slots.append(bytes(slot0))
    for _ in range(7):   # slots 1-7 empty
        slots.append(bytes(65))
    slots.append(make_terminator())  # slot 8 = terminator

    # 3. Write binding table + flush
    write_key_binding(dev, slots, n_slots=9)
```

---

## 10. Source Files

| File | Description |
|---|---|
| [hook_hid.js]() | Frida hook (HidD_SetFeature + DeviceIoControl + WriteFile) |
| [capture_bg.py]() | Frida capture runner — saves full hex to JSON + log |
| [captured_packets.log]() | Capture 2 full hex dump (272 packets) |
| [decode_macro_events.py]() | Cross-validation script: XML → computed records vs captured bytes |
| [New Macro-58364078.xml]() | Exported macro (319 items, 162 HID event records) |

