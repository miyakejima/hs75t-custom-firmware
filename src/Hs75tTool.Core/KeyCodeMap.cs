namespace Hs75tTool.Core;

public static class KeyCodeMap
{
    private static readonly Dictionary<int, string> Names = new()
    {
        [4] = "A", [5] = "B", [6] = "C", [7] = "D", [8] = "E", [9] = "F", [10] = "G", [11] = "H",
        [12] = "I", [13] = "J", [14] = "K", [15] = "L", [16] = "M", [17] = "N", [18] = "O",
        [19] = "P", [20] = "Q", [21] = "R", [22] = "S", [23] = "T", [24] = "U", [25] = "V",
        [26] = "W", [27] = "X", [28] = "Y", [29] = "Z",
        [30] = "1", [31] = "2", [32] = "3", [33] = "4", [34] = "5", [35] = "6", [36] = "7",
        [37] = "8", [38] = "9", [39] = "0",
        [40] = "Enter", [41] = "Esc", [42] = "Backspace", [43] = "Tab", [44] = "Space",
        [45] = "-", [46] = "=", [47] = "[", [48] = "]", [49] = "\\", [51] = ";", [52] = "'",
        [53] = "`", [54] = ",", [55] = ".", [56] = "/",
        [58] = "F1", [59] = "F2", [60] = "F3", [61] = "F4", [62] = "F5", [63] = "F6",
        [64] = "F7", [65] = "F8", [66] = "F9", [67] = "F10", [68] = "F11", [69] = "F12",
        [79] = "Right", [80] = "Left", [81] = "Down", [82] = "Up",
        [224] = "LCtrl", [225] = "LShift", [226] = "LAlt", [227] = "LGui",
        [228] = "RCtrl", [229] = "RShift", [230] = "RAlt", [231] = "RGui"
    };

    private static readonly Dictionary<int, int> VirtualKeyToHid = new()
    {
        [0x41] = 4, [0x42] = 5, [0x43] = 6, [0x44] = 7, [0x45] = 8, [0x46] = 9, [0x47] = 10,
        [0x48] = 11, [0x49] = 12, [0x4A] = 13, [0x4B] = 14, [0x4C] = 15, [0x4D] = 16,
        [0x4E] = 17, [0x4F] = 18, [0x50] = 19, [0x51] = 20, [0x52] = 21, [0x53] = 22,
        [0x54] = 23, [0x55] = 24, [0x56] = 25, [0x57] = 26, [0x58] = 27, [0x59] = 28,
        [0x5A] = 29,
        [0x31] = 30, [0x32] = 31, [0x33] = 32, [0x34] = 33, [0x35] = 34, [0x36] = 35,
        [0x37] = 36, [0x38] = 37, [0x39] = 38, [0x30] = 39,
        [0x0D] = 40, [0x1B] = 41, [0x08] = 42, [0x09] = 43, [0x20] = 44,
        [0xBD] = 45, [0xBB] = 46, [0xDB] = 47, [0xDD] = 48, [0xDC] = 49,
        [0xBA] = 51, [0xDE] = 52, [0xC0] = 53, [0xBC] = 54, [0xBE] = 55, [0xBF] = 56,
        [0x70] = 58, [0x71] = 59, [0x72] = 60, [0x73] = 61, [0x74] = 62, [0x75] = 63,
        [0x76] = 64, [0x77] = 65, [0x78] = 66, [0x79] = 67, [0x7A] = 68, [0x7B] = 69,
        [0x27] = 79, [0x25] = 80, [0x28] = 81, [0x26] = 82,
        [0xA2] = 224, [0xA0] = 225, [0xA4] = 226, [0x5B] = 227,
        [0xA3] = 228, [0xA1] = 229, [0xA5] = 230, [0x5C] = 231
    };

    private static readonly Dictionary<int, int> ScanCodeToHid = new()
    {
        [0x1E] = 4, [0x30] = 5, [0x2E] = 6, [0x20] = 7, [0x12] = 8, [0x21] = 9, [0x22] = 10,
        [0x18] = 18, [0x19] = 19, [0x10] = 20, [0x13] = 21, [0x1F] = 22, [0x14] = 23,
        [0x23] = 11, [0x17] = 12, [0x24] = 13, [0x25] = 14, [0x26] = 15, [0x32] = 16,
        [0x31] = 17, [0x16] = 24, [0x2F] = 25, [0x11] = 26, [0x2D] = 27, [0x15] = 28,
        [0x2C] = 29,
        [0x02] = 30, [0x03] = 31, [0x04] = 32, [0x05] = 33, [0x06] = 34, [0x07] = 35,
        [0x08] = 36, [0x09] = 37, [0x0A] = 38, [0x0B] = 39,
        [0x1C] = 40, [0x01] = 41, [0x0E] = 42, [0x0F] = 43, [0x39] = 44,
        [0x0C] = 45, [0x0D] = 46, [0x1A] = 47, [0x1B] = 48, [0x2B] = 49,
        [0x27] = 51, [0x28] = 52, [0x29] = 53, [0x33] = 54, [0x34] = 55, [0x35] = 56,
        [0x3B] = 58, [0x3C] = 59, [0x3D] = 60, [0x3E] = 61, [0x3F] = 62, [0x40] = 63,
        [0x41] = 64, [0x42] = 65, [0x43] = 66, [0x44] = 67, [0x57] = 68, [0x58] = 69,
        [0x14D] = 79, [0x14B] = 80, [0x150] = 81, [0x148] = 82,
        [0x1D] = 224, [0x2A] = 225, [0x38] = 226, [0x15B] = 227,
        [0x11D] = 228, [0x36] = 229, [0x138] = 230, [0x15C] = 231
    };

    private static readonly Dictionary<string, int> NameToHid = Names
        .SelectMany(pair => new[]
        {
            new KeyValuePair<string, int>(pair.Value, pair.Key),
            new KeyValuePair<string, int>($"KC {pair.Key}", pair.Key),
            new KeyValuePair<string, int>(pair.Key.ToString(), pair.Key)
        })
        .GroupBy(pair => Normalize(pair.Key))
        .ToDictionary(group => group.Key, group => group.First().Value);

    public static IReadOnlyDictionary<int, string> AllNames => Names;

    public static string NameFor(int hidCode)
    {
        return Names.TryGetValue(hidCode, out var name) ? name : $"KC {hidCode}";
    }

    public static bool TryFromVirtualKey(int virtualKey, out int hidCode)
    {
        return VirtualKeyToHid.TryGetValue(virtualKey, out hidCode);
    }

    public static bool TryFromScanCode(int scanCode, out int hidCode)
    {
        return ScanCodeToHid.TryGetValue(scanCode, out hidCode);
    }

    public static bool TryToVirtualKey(int hidCode, out int virtualKey)
    {
        foreach (var pair in VirtualKeyToHid)
        {
            if (pair.Value == hidCode)
            {
                virtualKey = pair.Key;
                return true;
            }
        }

        virtualKey = 0;
        return false;
    }

    public static bool TryFromName(string? name, out int hidCode)
    {
        if (string.IsNullOrWhiteSpace(name))
        {
            hidCode = 0;
            return false;
        }

        return NameToHid.TryGetValue(Normalize(name), out hidCode);
    }

    private static string Normalize(string value)
    {
        return value.Trim().Replace(" ", string.Empty, StringComparison.Ordinal).Replace("_", string.Empty, StringComparison.Ordinal).ToUpperInvariant();
    }
}

