using System.Text.Json.Serialization;

namespace Hs75tTool.Core;

public enum BindingType
{
    Keyboard,
    Mouse
}

public sealed class SlotBinding
{
    public int SlotIndex { get; set; }
    public BindingType Type { get; set; }

    /// <summary>
    /// HID key code for keyboard bindings, or mouse button index for mouse bindings.
    /// Mouse: 0=Left, 1=Right, 2=Middle, 3=X1(Mouse4), 4=X2(Mouse5)
    /// </summary>
    public int Code { get; set; }

    public int EstimatedMinDurationMs { get; set; }

    public int EstimatedMaxDurationMs { get; set; }

    public int CooldownMilliseconds { get; set; }

    public string PlaybackMode { get; set; } = "once";

    public int RepeatCount { get; set; } = 1;

    [JsonIgnore]
    public string DisplayName => Type == BindingType.Mouse
        ? MouseButtonName(Code)
        : Core.KeyCodeMap.NameFor(Code);

    public static string MouseButtonName(int code) => code switch
    {
        0 => "Mouse1 (LBtn)",
        1 => "Mouse2 (RBtn)",
        2 => "Mouse3 (Middle)",
        3 => "Mouse4 (Back)",
        4 => "Mouse5 (Forward)",
        _ => $"Mouse{code}"
    };
}
