using System.Diagnostics;
using System.Runtime.InteropServices;
using Hs75tTool.Core;

namespace Hs75tTool.Desktop.Services;

public sealed class KeyboardRecorder : IDisposable
{
    private const int WH_KEYBOARD_LL = 13;
    private const int WM_KEYDOWN = 0x0100;
    private const int WM_KEYUP = 0x0101;
    private const int WM_SYSKEYDOWN = 0x0104;
    private const int WM_SYSKEYUP = 0x0105;

    private readonly LowLevelKeyboardProc callback;
    private readonly HashSet<int> pressedKeys = [];
    private IntPtr hookId;
    private Stopwatch stopwatch = new();
    private TimeSpan lastEventAt;
    private bool isRecording;

    public KeyboardRecorder()
    {
        callback = HookCallback;
    }

    public event EventHandler<RecordedKeyEvent>? KeyRecorded;
    public event EventHandler<RecordedKeyEvent>? KeyObserved;

    public bool IsRecording => isRecording;

    public void ResetState()
    {
        pressedKeys.Clear();
        lastEventAt = TimeSpan.Zero;
    }

    public void Start()
    {
        EnsureHook();
        if (isRecording)
        {
            return;
        }

        ResetState();
        stopwatch = Stopwatch.StartNew();
        isRecording = true;
    }

    public void StartMonitoring()
    {
        EnsureHook();
    }

    public void Stop()
    {
        isRecording = false;
        ResetState();
        stopwatch.Stop();
    }

    public void Dispose()
    {
        Stop();
        if (hookId != IntPtr.Zero)
        {
            UnhookWindowsHookEx(hookId);
            hookId = IntPtr.Zero;
        }
    }

    private IntPtr HookCallback(int nCode, IntPtr wParam, IntPtr lParam)
    {
        if (nCode >= 0)
        {
            var message = wParam.ToInt32();
            var keyInfo = Marshal.PtrToStructure<KBDLLHOOKSTRUCT>(lParam);
            var isDown = message is WM_KEYDOWN or WM_SYSKEYDOWN;
            var isUp = message is WM_KEYUP or WM_SYSKEYUP;
            var fullScanCode = (int)keyInfo.scanCode | ((keyInfo.flags & 1) != 0 ? 0x100 : 0);
            if ((isDown || isUp) && KeyCodeMap.TryFromScanCode(fullScanCode, out var hidCode))
            {
                if (isDown && !pressedKeys.Add(hidCode))
                {
                    return CallNextHookEx(hookId, nCode, wParam, lParam);
                }

                if (isUp && !pressedKeys.Remove(hidCode))
                {
                    return CallNextHookEx(hookId, nCode, wParam, lParam);
                }

                var wasRecording = isRecording;
                var observed = new RecordedKeyEvent(hidCode, isDown, TimeSpan.Zero);
                KeyObserved?.Invoke(this, observed);

                if (wasRecording && isRecording)
                {
                    var now = stopwatch.Elapsed;
                    var elapsed = lastEventAt == TimeSpan.Zero ? TimeSpan.Zero : now - lastEventAt;
                    lastEventAt = now;
                    KeyRecorded?.Invoke(this, new RecordedKeyEvent(hidCode, isDown, elapsed));
                }
            }
        }

        return CallNextHookEx(hookId, nCode, wParam, lParam);
    }

    private void EnsureHook()
    {
        if (hookId != IntPtr.Zero)
        {
            return;
        }

        using var process = Process.GetCurrentProcess();
        using var module = process.MainModule;
        hookId = SetWindowsHookEx(WH_KEYBOARD_LL, callback, GetModuleHandle(module?.ModuleName), 0);
        if (hookId == IntPtr.Zero)
        {
            throw new InvalidOperationException("Failed to install keyboard hook.");
        }
    }

    private delegate IntPtr LowLevelKeyboardProc(int nCode, IntPtr wParam, IntPtr lParam);

    [StructLayout(LayoutKind.Sequential)]
    private struct KBDLLHOOKSTRUCT
    {
        public uint vkCode;
        public uint scanCode;
        public uint flags;
        public uint time;
        public UIntPtr dwExtraInfo;
    }

    [DllImport("user32.dll", SetLastError = true)]
    private static extern IntPtr SetWindowsHookEx(int idHook, LowLevelKeyboardProc lpfn, IntPtr hMod, uint dwThreadId);

    [DllImport("user32.dll", SetLastError = true)]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool UnhookWindowsHookEx(IntPtr hhk);

    [DllImport("user32.dll")]
    private static extern IntPtr CallNextHookEx(IntPtr hhk, int nCode, IntPtr wParam, IntPtr lParam);

    [DllImport("kernel32.dll", CharSet = CharSet.Auto, SetLastError = true)]
    private static extern IntPtr GetModuleHandle(string? lpModuleName);
}

