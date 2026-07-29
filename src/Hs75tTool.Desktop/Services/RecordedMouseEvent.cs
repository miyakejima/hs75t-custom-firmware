namespace Hs75tTool.Desktop.Services;

public enum RecordedMouseEventKind
{
    ButtonDown,
    ButtonUp,
    Move,
    Wheel
}

public sealed record RecordedMouseEvent(
    RecordedMouseEventKind Kind,
    int Button = 0,
    int DeltaX = 0,
    int DeltaY = 0,
    int Wheel = 0,
    int Pan = 0);
