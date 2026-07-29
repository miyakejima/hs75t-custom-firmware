using System.Runtime.InteropServices;
using Hs75tTool.Core;

namespace Hs75tTool.Desktop.Services;

public static class EmergencyKeyReleaser
{
    private const uint INPUT_KEYBOARD = 1;
    private const uint KEYEVENTF_KEYUP = 0x0002;

    public static int ReleaseAllKnownKeys()
    {
        var inputs = new List<INPUT>();
        foreach (var hidCode in KeyCodeMap.AllNames.Keys)
        {
            if (!KeyCodeMap.TryToVirtualKey(hidCode, out var virtualKey))
            {
                continue;
            }

            inputs.Add(new INPUT
            {
                type = INPUT_KEYBOARD,
                U = new InputUnion
                {
                    ki = new KEYBDINPUT
                    {
                        wVk = (ushort)virtualKey,
                        dwFlags = KEYEVENTF_KEYUP
                    }
                }
            });
        }

        if (inputs.Count == 0)
        {
            return 0;
        }

        return (int)SendInput((uint)inputs.Count, inputs.ToArray(), Marshal.SizeOf<INPUT>());
    }

    [DllImport("user32.dll", SetLastError = true)]
    private static extern uint SendInput(uint nInputs, INPUT[] pInputs, int cbSize);

    [StructLayout(LayoutKind.Sequential)]
    private struct INPUT
    {
        public uint type;
        public InputUnion U;
    }

    [StructLayout(LayoutKind.Explicit)]
    private struct InputUnion
    {
        [FieldOffset(0)]
        public KEYBDINPUT ki;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct KEYBDINPUT
    {
        public ushort wVk;
        public ushort wScan;
        public uint dwFlags;
        public uint time;
        public nuint dwExtraInfo;
    }
}
