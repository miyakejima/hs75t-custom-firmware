using System.Diagnostics;
using System.Runtime.InteropServices;
using Hs75tTool.Core;

namespace Hs75tTool.Desktop.Services;

/// <summary>
/// One-shot capture of a single keyboard key OR mouse button press.
/// Call BeginCapture(), wait for CaptureCompleted event, then call EndCapture().
/// </summary>
public sealed class InputCapture : IDisposable
{
    private const int WH_KEYBOARD_LL = 13;
    private const int WH_MOUSE_LL = 14;
    private const int WM_KEYDOWN = 0x0100;
    private const int WM_SYSKEYDOWN = 0x0104;
    private const int WM_LBUTTONDOWN = 0x0201;
    private const int WM_RBUTTONDOWN = 0x0204;
    private const int WM_MBUTTONDOWN = 0x0207;
    private const int WM_XBUTTONDOWN = 0x020B;
    private const int XBUTTON1 = 1;

    private readonly LowLevelProc keyboardCallback;
    private readonly LowLevelProc mouseCallback;
    private IntPtr keyboardHook;
    private IntPtr mouseHook;
    private bool isCapturing;

    public event EventHandler<SlotBinding>? CaptureCompleted;

    public InputCapture()
    {
        keyboardCallback = KeyboardHookCallback;
        mouseCallback = MouseHookCallback;
    }

    public void BeginCapture()
    {
        isCapturing = true;
        using var process = Process.GetCurrentProcess();
        using var module = process.MainModule!;
        var hMod = GetModuleHandle(module.ModuleName);
        keyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboardCallback, hMod, 0);
        mouseHook = SetWindowsHookEx(WH_MOUSE_LL, mouseCallback, hMod, 0);
    }

    public void EndCapture()
    {
        isCapturing = false;
        if (keyboardHook != IntPtr.Zero) { UnhookWindowsHookEx(keyboardHook); keyboardHook = IntPtr.Zero; }
        if (mouseHook != IntPtr.Zero) { UnhookWindowsHookEx(mouseHook); mouseHook = IntPtr.Zero; }
    }

    public void Dispose() => EndCapture();

    private IntPtr KeyboardHookCallback(int nCode, IntPtr wParam, IntPtr lParam)
    {
        if (nCode >= 0 && isCapturing)
        {
            var msg = wParam.ToInt32();
            if (msg is WM_KEYDOWN or WM_SYSKEYDOWN)
            {
                var info = Marshal.PtrToStructure<KBDLLHOOKSTRUCT>(lParam);
                if (Core.KeyCodeMap.TryFromVirtualKey((int)info.vkCode, out var hidCode))
                {
                    isCapturing = false;
                    EndCapture();
                    CaptureCompleted?.Invoke(this, new SlotBinding { Type = BindingType.Keyboard, Code = hidCode });
                    return (IntPtr)1; // swallow
                }
            }
        }

        return CallNextHookEx(keyboardHook, nCode, wParam, lParam);
    }

    private IntPtr MouseHookCallback(int nCode, IntPtr wParam, IntPtr lParam)
    {
        if (nCode >= 0 && isCapturing)
        {
            var msg = wParam.ToInt32();
            int? mouseButton = msg switch
            {
                WM_LBUTTONDOWN => 0,
                WM_RBUTTONDOWN => 1,
                WM_MBUTTONDOWN => 2,
                WM_XBUTTONDOWN => GetXButton(lParam),
                _ => null
            };

            if (mouseButton.HasValue)
            {
                isCapturing = false;
                EndCapture();
                CaptureCompleted?.Invoke(this, new SlotBinding { Type = BindingType.Mouse, Code = mouseButton.Value });
                return (IntPtr)1; // swallow
            }
        }

        return CallNextHookEx(mouseHook, nCode, wParam, lParam);
    }

    private static int GetXButton(IntPtr lParam)
    {
        var info = Marshal.PtrToStructure<MSLLHOOKSTRUCT>(lParam);
        var hi = (info.mouseData >> 16) & 0xFFFF;
        return hi == XBUTTON1 ? 3 : 4;
    }

    private delegate IntPtr LowLevelProc(int nCode, IntPtr wParam, IntPtr lParam);

    [StructLayout(LayoutKind.Sequential)]
    private struct KBDLLHOOKSTRUCT
    {
        public uint vkCode, scanCode, flags, time;
        public UIntPtr dwExtraInfo;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct MSLLHOOKSTRUCT
    {
        public POINT pt;
        public uint mouseData, flags, time;
        public UIntPtr dwExtraInfo;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct POINT { public int x, y; }

    [DllImport("user32.dll")] private static extern IntPtr SetWindowsHookEx(int id, LowLevelProc fn, IntPtr hMod, uint threadId);
    [DllImport("user32.dll")] private static extern bool UnhookWindowsHookEx(IntPtr hk);
    [DllImport("user32.dll")] private static extern IntPtr CallNextHookEx(IntPtr hk, int nCode, IntPtr wParam, IntPtr lParam);
    [DllImport("kernel32.dll", CharSet = CharSet.Auto)] private static extern IntPtr GetModuleHandle(string? name);
}
