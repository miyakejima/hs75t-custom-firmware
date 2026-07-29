using System;
using System.Collections.Generic;

namespace Hs75tTool.Core;

public static class Hs75tKeyBindingEncoder
{
    public const int TotalKeys = 144;
    public const int NativeTopLayerPacketCount = 9;
    public const int NativeTopLayerPayloadBytes = NativeTopLayerPacketCount * 64;

    // key_index values copied from the vendor's LayoutHS75TRGB section in KeyboardLayout.xml.
    private static readonly byte[] DefaultLayer0 = BuildDefaultLayer0();

    public static byte[] EncodeKeymap(IReadOnlyList<byte> keycodes)
    {
        var buffer = new byte[TotalKeys];
        for (int i = 0; i < Math.Min(TotalKeys, keycodes.Count); i++)
        {
            buffer[i] = keycodes[i];
        }
        return buffer;
    }

    public static byte[] EncodeBindings(IReadOnlyList<SlotBinding> bindings, byte[]? activeLayer0 = null)
    {
        // Use activeLayer0 if provided and valid, otherwise fallback to DefaultLayer0
        var layer0 = (activeLayer0 != null && activeLayer0.Length >= TotalKeys) ? activeLayer0 : DefaultLayer0;

        // 121 keys * 4 bytes per key = 484 bytes
        var buffer = new byte[TotalKeys * 4];

        foreach (var binding in bindings)
        {
            if (binding.Type != BindingType.Keyboard)
            {
                continue; // Mouse bindings not supported on HS75T hardware direct triggers
            }

            // Find physical key index matching the bound HID keycode
            int targetCode = binding.Code;
            int keyIndex = Array.IndexOf(layer0, (byte)targetCode);
            if (keyIndex == -1)
            {
                // Fallback direct scan check in case mapping is slightly offset
                continue;
            }

            int payloadId = binding.SlotIndex; // 0-based payload slot index
            int repeatCount = binding.RepeatCount; // 1-255
            int playbackMode = MapPlaybackMode(binding.PlaybackMode); // 0=once, 1=loop, 2=hold

            // 32-bit word layout:
            // Byte 0: PayloadID + 1 (1-based payload ID)
            // Byte 1: RepeatCount (1-255)
            // Byte 2: PlaybackMode (0, 1, 2)
            // Byte 3: PayloadType (constant 3 for payload definition)
            byte b0 = (byte)(payloadId + 1);
            byte b1 = (byte)Math.Clamp(repeatCount, 1, 255);
            byte b2 = (byte)playbackMode;
            byte b3 = 3; // Payload definition type

            int offset = keyIndex * 4;
            buffer[offset] = b0;
            buffer[offset + 1] = b1;
            buffer[offset + 2] = b2;
            buffer[offset + 3] = b3;
        }

        return buffer;
    }

    public static byte[] EncodeNativeTopLayerBindings(
        IReadOnlyList<SlotBinding> bindings,
        byte[]? activeLayer0 = null,
        IReadOnlyDictionary<int, int>? slotOrdinalMap = null)
    {
        var layer0 = (activeLayer0 != null && activeLayer0.Length >= TotalKeys) ? activeLayer0 : DefaultLayer0;
        var buffer = new byte[NativeTopLayerPayloadBytes];

        foreach (var binding in bindings)
        {
            if (binding.Type != BindingType.Keyboard)
            {
                continue;
            }

            int keyIndex = Array.IndexOf(layer0, (byte)binding.Code);
            if (keyIndex < 0 || keyIndex * 4 + 3 >= NativeTopLayerPayloadBytes - 2)
            {
                continue;
            }

            int payloadOrdinal = binding.SlotIndex;
            if (slotOrdinalMap is not null && !slotOrdinalMap.TryGetValue(binding.SlotIndex, out payloadOrdinal))
            {
                continue;
            }

            int offset = keyIndex * 4;
            buffer[offset] = 0x06; // macro binding type (confirmed via HID sniff)
            buffer[offset + 1] = (byte)Math.Clamp(payloadOrdinal, 0, 255); // payload ordinal
            // Bytes [+2] and [+3] confirmed via Frida HID sniff of official DeviceDriver.exe:
            //   Play once:              mode=0x00, count=0x00  (packet #73)
            //   Play multiple times(4): mode=0x01, count=0x04  (packet #5)
            //   Stop when key again:    mode=0x02, count=0x00  (packet #39)
            buffer[offset + 2] = NativePlaybackMode(binding.PlaybackMode);
            buffer[offset + 3] = NativeRepeatCount(binding);
        }

        buffer[NativeTopLayerPayloadBytes - 2] = 0xAA;
        buffer[NativeTopLayerPayloadBytes - 1] = 0x55;
        return buffer;
    }

    private static int MapPlaybackMode(string mode)
    {
        // "once" -> 0
        // "loop" / "repeat" -> 1
        // "hold" / "whileHeld" -> 2
        return mode?.ToLowerInvariant() switch
        {
            "once" => 0,
            "repeat" => 1,
            "loop" => 1,
            "whileheld" => 2,
            _ => 0
        };
    }

    private static byte NativePlaybackMode(string mode)
    {
        return mode?.ToLowerInvariant() switch
        {
            "repeat"    => 1,
            "loop"      => 2,  // stop-when-key-again (toggle) — confirmed mode=0x02 via HID sniff
            "stop"      => 2,  // alias
            "whileheld" => 3,
            _ => 0
        };
    }

    private static byte NativeRepeatCount(SlotBinding binding)
    {
        if (!string.Equals(binding.PlaybackMode, "repeat", StringComparison.OrdinalIgnoreCase))
        {
            return 0;
        }

        return (byte)Math.Clamp(binding.RepeatCount, 1, 255);
    }

    private static byte[] BuildDefaultLayer0()
    {
        var layer = new byte[TotalKeys];
        Set(layer, 1, 0x29);   // Esc
        Set(layer, 2, 0x3A);   // F1
        Set(layer, 3, 0x3B);   // F2
        Set(layer, 4, 0x3C);   // F3
        Set(layer, 5, 0x3D);   // F4
        Set(layer, 6, 0x3E);   // F5
        Set(layer, 7, 0x3F);   // F6
        Set(layer, 8, 0x40);   // F7
        Set(layer, 9, 0x41);   // F8
        Set(layer, 10, 0x42);  // F9
        Set(layer, 11, 0x43);  // F10
        Set(layer, 12, 0x44);  // F11
        Set(layer, 13, 0x45);  // F12
        Set(layer, 14, 0xD1);
        Set(layer, 15, 0xD2);
        Set(layer, 16, 0xD3);
        Set(layer, 19, 0x35);
        Set(layer, 20, 0x1E);
        Set(layer, 21, 0x1F);
        Set(layer, 22, 0x20);
        Set(layer, 23, 0x21);
        Set(layer, 24, 0x22);
        Set(layer, 25, 0x23);
        Set(layer, 26, 0x24);
        Set(layer, 27, 0x25);
        Set(layer, 28, 0x26);
        Set(layer, 29, 0x27);
        Set(layer, 30, 0x2D);
        Set(layer, 31, 0x2E);
        Set(layer, 37, 0x2B);
        Set(layer, 38, 0x14);
        Set(layer, 39, 0x1A);
        Set(layer, 40, 0x08);
        Set(layer, 41, 0x15);
        Set(layer, 42, 0x17);
        Set(layer, 43, 0x1C);
        Set(layer, 44, 0x18);
        Set(layer, 45, 0x0C);
        Set(layer, 46, 0x12);
        Set(layer, 47, 0x13);
        Set(layer, 48, 0x2F);
        Set(layer, 49, 0x30);
        Set(layer, 55, 0x39);
        Set(layer, 56, 0x04);
        Set(layer, 57, 0x16);
        Set(layer, 58, 0x07);
        Set(layer, 59, 0x09);
        Set(layer, 60, 0x0A);
        Set(layer, 61, 0x0B);
        Set(layer, 62, 0x0D);
        Set(layer, 63, 0x0E);
        Set(layer, 64, 0x0F);
        Set(layer, 65, 0x33);
        Set(layer, 66, 0x34);
        Set(layer, 67, 0x31);
        Set(layer, 73, 0xE1);
        Set(layer, 74, 0x1D);
        Set(layer, 75, 0x1B);
        Set(layer, 76, 0x06);
        Set(layer, 77, 0x19);
        Set(layer, 78, 0x05);
        Set(layer, 79, 0x11);
        Set(layer, 80, 0x10);
        Set(layer, 81, 0x36);
        Set(layer, 83, 0x38);
        Set(layer, 84, 0xE5);
        Set(layer, 85, 0x28);
        Set(layer, 86, 0x59);
        Set(layer, 87, 0x5A);
        Set(layer, 88, 0x5B);
        Set(layer, 91, 0xE0);
        Set(layer, 92, 0xE3);
        Set(layer, 93, 0xE2);
        Set(layer, 94, 0x2C);
        Set(layer, 95, 0xE6);
        Set(layer, 96, 0xAF);
        Set(layer, 98, 0xE4);
        Set(layer, 99, 0x50);
        Set(layer, 100, 0x51);
        Set(layer, 101, 0x52);
        Set(layer, 102, 0x4F);
        Set(layer, 103, 0x2A);
        Set(layer, 104, 0x62);
        Set(layer, 105, 0x63);
        Set(layer, 118, 0x4B);
        Set(layer, 119, 0x4C);
        Set(layer, 121, 0x4E);
        return layer;
    }

    private static void Set(byte[] layer, int index, int code)
    {
        if (index >= 0 && index < layer.Length)
        {
            layer[index] = (byte)code;
        }
    }
}
