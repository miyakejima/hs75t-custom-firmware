namespace Hs75tTool.Desktop.Services;

public sealed record RecordedKeyEvent(int HidKeyCode, bool IsDown, TimeSpan ElapsedSincePrevious);
