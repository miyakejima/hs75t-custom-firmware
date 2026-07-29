using System.Diagnostics;
using System.Runtime.InteropServices;

namespace Hs75tTool.Desktop.Services;

public sealed class MouseRecorder : IDisposable
{
    private const int WH_MOUSE_LL = 14;
    private const int WM_MOUSEMOVE = 0x0200;
    private const int WM_LBUTTONDOWN = 0x0201;
    private const int WM_LBUTTONUP = 0x0202;
    private const int WM_RBUTTONDOWN = 0x0204;
    private const int WM_RBUTTONUP = 0x0205;
    private const int WM_MBUTTONDOWN = 0x0207;
    private const int WM_MBUTTONUP = 0x0208;
    private const int WM_MOUSEWHEEL = 0x020A;
    private const int WM_XBUTTONDOWN = 0x020B;
    private const int WM_XBUTTONUP = 0x020C;
    private const int WM_MOUSEHWHEEL = 0x020E;

    private readonly LowLevelMouseProc callback;
    private IntPtr hookId;
    private bool isRecording;
    private bool captureButtonsAndWheel;
    private bool captureMovement;
    private int moveScalePercent = 25;
    private int minMovePixels = 2;
    private int moveFlushMilliseconds = 25;
    private int pendingDx;
    private int pendingDy;
    private POINT? lastPoint;
    private Stopwatch stopwatch = new();
    private TimeSpan lastMoveFlushAt;
    private readonly HashSet<int> pressedButtons = [];

    public MouseRecorder()
    {
        callback = HookCallback;
    }

    public event EventHandler<RecordedMouseEvent>? MouseRecorded;

    public bool IsRecording => isRecording;

    public Func<int, int, bool>? ShouldIgnorePoint { get; set; }

    /// <summary>
    /// When set, button-press and wheel events whose screen position satisfies this
    /// predicate are silently discarded.  Use this to prevent clicks on recording-control
    /// UI elements (e.g. the Stop button) from being captured as macro actions.
    /// </summary>
    public Func<int, int, bool>? ShouldIgnoreButtonAtPoint { get; set; }

    public void ResetState()
    {
        pressedButtons.Clear();
        pendingDx = 0;
        pendingDy = 0;
        lastPoint = null;
        lastMoveFlushAt = TimeSpan.Zero;
    }

    public void Start(bool captureButtonsAndWheel, bool captureMovement, int moveScalePercent, int minMovePixels, int moveFlushMilliseconds)
    {
        EnsureHook();
        this.captureButtonsAndWheel = captureButtonsAndWheel;
        this.captureMovement = captureMovement;
        this.moveScalePercent = Math.Clamp(moveScalePercent, 1, 200);
        this.minMovePixels = Math.Clamp(minMovePixels, 1, 127);
        this.moveFlushMilliseconds = Math.Clamp(moveFlushMilliseconds, 8, 250);
        ResetState();
        stopwatch = Stopwatch.StartNew();
        isRecording = true;
    }

    public void Stop()
    {
        FlushPendingMove(force: true);
        isRecording = false;
        ResetState();
        stopwatch.Stop();
        // Remove the WH_MOUSE_LL hook while not recording.
        // EnsureHook() will reinstall it on the next Start().
        // Without this, the hook fires at the mouse's full polling rate (up to 1000 Hz)
        // through the WPF UI thread indefinitely, causing mouse stutter during GC or layout passes.
        if (hookId != IntPtr.Zero)
        {
            UnhookWindowsHookEx(hookId);
            hookId = IntPtr.Zero;
        }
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
        if (nCode >= 0 && isRecording)
        {
            var message = wParam.ToInt32();
            var info = Marshal.PtrToStructure<MSLLHOOKSTRUCT>(lParam);

            // Suppress mouse MOVEMENT inside the tool window so cursor drift over the UI
            // is not recorded as macro steps.
            if (message == WM_MOUSEMOVE && ShouldIgnorePoint?.Invoke(info.pt.X, info.pt.Y) == true)
            {
                // Keep lastPoint in sync so the first post-window move delta is correct.
                lastPoint = info.pt;
                return CallNextHookEx(hookId, nCode, wParam, lParam);
            }

            // Suppress button/wheel events that originate inside the recording-controls
            // panel (Stop button, Emergency Release, etc.).  Those are tool interactions,
            // not user macro actions.  This check fires inside the hook before the event
            // is ever added to actionRows, making it reliable regardless of timing.
            if (message != WM_MOUSEMOVE && ShouldIgnoreButtonAtPoint?.Invoke(info.pt.X, info.pt.Y) == true)
            {
                return CallNextHookEx(hookId, nCode, wParam, lParam);
            }

            switch (message)
            {
                case WM_MOUSEMOVE:
                    RecordMove(info.pt);
                    break;
                case WM_LBUTTONDOWN:
                    FlushPendingMove(force: true);
                    RecordButton(1, down: true);
                    break;
                case WM_LBUTTONUP:
                    FlushPendingMove(force: true);
                    RecordButton(1, down: false);
                    break;
                case WM_RBUTTONDOWN:
                    FlushPendingMove(force: true);
                    RecordButton(2, down: true);
                    break;
                case WM_RBUTTONUP:
                    FlushPendingMove(force: true);
                    RecordButton(2, down: false);
                    break;
                case WM_MBUTTONDOWN:
                    FlushPendingMove(force: true);
                    RecordButton(3, down: true);
                    break;
                case WM_MBUTTONUP:
                    FlushPendingMove(force: true);
                    RecordButton(3, down: false);
                    break;
                case WM_XBUTTONDOWN:
                    FlushPendingMove(force: true);
                    RecordButton(XButton(info.mouseData), down: true);
                    break;
                case WM_XBUTTONUP:
                    FlushPendingMove(force: true);
                    RecordButton(XButton(info.mouseData), down: false);
                    break;
                case WM_MOUSEWHEEL:
                    FlushPendingMove(force: true);
                    RecordWheel(WheelDelta(info.mouseData), pan: 0);
                    break;
                case WM_MOUSEHWHEEL:
                    FlushPendingMove(force: true);
                    RecordWheel(wheel: 0, pan: WheelDelta(info.mouseData));
                    break;
            }
        }

        return CallNextHookEx(hookId, nCode, wParam, lParam);
    }


    private void RecordMove(POINT point)
    {
        if (lastPoint is not POINT previous)
        {
            lastPoint = point;
            return;
        }

        var dx = point.X - previous.X;
        var dy = point.Y - previous.Y;
        lastPoint = point;
        if (!captureMovement || (dx == 0 && dy == 0))
        {
            return;
        }

        pendingDx += dx;
        pendingDy += dy;
        FlushPendingMove(force: false);
    }

    private void FlushPendingMove(bool force)
    {
        if (!captureMovement || (pendingDx == 0 && pendingDy == 0))
        {
            return;
        }

        var now = stopwatch.Elapsed;
        var enoughTime = (now - lastMoveFlushAt).TotalMilliseconds >= moveFlushMilliseconds;
        var enoughDistance = Math.Abs(pendingDx) >= minMovePixels || Math.Abs(pendingDy) >= minMovePixels;
        if (!force && (!enoughTime || !enoughDistance))
        {
            return;
        }

        var scaledDx = ScaleMovement(pendingDx);
        var scaledDy = ScaleMovement(pendingDy);
        pendingDx = 0;
        pendingDy = 0;
        lastMoveFlushAt = now;
        if (scaledDx != 0 || scaledDy != 0)
        {
            MouseRecorded?.Invoke(this, new RecordedMouseEvent(RecordedMouseEventKind.Move, DeltaX: scaledDx, DeltaY: scaledDy));
        }
    }

    private void RecordButton(int button, bool down)
    {
        if (!captureButtonsAndWheel)
        {
            return;
        }

        if (down)
        {
            if (!pressedButtons.Add(button))
            {
                return;
            }
        }
        else if (!pressedButtons.Remove(button))
        {
            return;
        }

        if (captureButtonsAndWheel)
        {
            MouseRecorded?.Invoke(this, new RecordedMouseEvent(down ? RecordedMouseEventKind.ButtonDown : RecordedMouseEventKind.ButtonUp, Button: button));
        }
    }

    private void RecordWheel(int wheel, int pan)
    {
        if (captureButtonsAndWheel)
        {
            MouseRecorded?.Invoke(this, new RecordedMouseEvent(RecordedMouseEventKind.Wheel, Wheel: wheel, Pan: pan));
        }
    }

    private int ScaleMovement(int value)
    {
        if (value == 0)
        {
            return 0;
        }

        var scaled = (int)Math.Round(value * (moveScalePercent / 100.0));
        if (scaled == 0)
        {
            scaled = Math.Sign(value);
        }

        return scaled;
    }

    private static int XButton(uint mouseData)
    {
        var highWord = (mouseData >> 16) & 0xffff;
        return highWord == 2 ? 5 : 4;
    }

    private static int WheelDelta(uint mouseData)
    {
        return Math.Clamp((short)((mouseData >> 16) & 0xffff) / 120, -127, 127);
    }

    private void EnsureHook()
    {
        if (hookId != IntPtr.Zero)
        {
            return;
        }

        using var process = Process.GetCurrentProcess();
        using var module = process.MainModule;
        hookId = SetWindowsHookEx(WH_MOUSE_LL, callback, GetModuleHandle(module?.ModuleName), 0);
        if (hookId == IntPtr.Zero)
        {
            throw new InvalidOperationException("Failed to install mouse hook.");
        }
    }

    private delegate IntPtr LowLevelMouseProc(int nCode, IntPtr wParam, IntPtr lParam);

    [StructLayout(LayoutKind.Sequential)]
    private struct POINT
    {
        public int X;
        public int Y;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct MSLLHOOKSTRUCT
    {
        public POINT pt;
        public uint mouseData;
        public uint flags;
        public uint time;
        public UIntPtr dwExtraInfo;
    }

    [DllImport("user32.dll", SetLastError = true)]
    private static extern IntPtr SetWindowsHookEx(int idHook, LowLevelMouseProc lpfn, IntPtr hMod, uint dwThreadId);

    [DllImport("user32.dll", SetLastError = true)]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool UnhookWindowsHookEx(IntPtr hhk);

    [DllImport("user32.dll")]
    private static extern IntPtr CallNextHookEx(IntPtr hhk, int nCode, IntPtr wParam, IntPtr lParam);

    [DllImport("kernel32.dll", CharSet = CharSet.Auto, SetLastError = true)]
    private static extern IntPtr GetModuleHandle(string? lpModuleName);
}
