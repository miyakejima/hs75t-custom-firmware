namespace Hs75tTool.Core;

public sealed class PayloadDocumentAction
{
    public string Type { get; set; } = string.Empty;

    public string? Key { get; set; }

    public int? KeyCode { get; set; }

    public int? Ms { get; set; }

    public int? MinMs { get; set; }

    public int? MaxMs { get; set; }

    public string? Button { get; set; }

    public int? ButtonNumber { get; set; }

    public int? HoldMs { get; set; }

    public int? Dx { get; set; }

    public int? Dy { get; set; }

    public int? Wheel { get; set; }

    public int? Pan { get; set; }

    public string? Comment { get; set; }

    public string? RawHex { get; set; }

    public static PayloadDocumentAction FromPayloadAction(PayloadAction action)
    {
        return action.Kind switch
        {
            PayloadActionKind.Tap => KeyAction("tap", action),
            PayloadActionKind.KeyDown => KeyAction("keyDown", action),
            PayloadActionKind.KeyUp => KeyAction("keyUp", action),
            PayloadActionKind.FixedDelay => new PayloadDocumentAction { Type = "fixedDelay", Ms = action.Milliseconds },
            PayloadActionKind.RandomDelay => new PayloadDocumentAction { Type = "randomDelay", MinMs = action.MinMilliseconds, MaxMs = action.MaxMilliseconds },
            PayloadActionKind.MouseButtonDown => MouseButtonAction("mouseButtonDown", action),
            PayloadActionKind.MouseButtonUp => MouseButtonAction("mouseButtonUp", action),
            PayloadActionKind.MouseMove => new PayloadDocumentAction { Type = "mouseMove", Dx = action.DeltaX, Dy = action.DeltaY },
            PayloadActionKind.MouseWheel => new PayloadDocumentAction { Type = "mouseWheel", Wheel = action.Wheel, Pan = action.Pan },
            PayloadActionKind.ExtendedTap => KeyAction("extendedTap", action),
            PayloadActionKind.ExtendedKeyDown => KeyAction("extendedKeyDown", action),
            PayloadActionKind.ExtendedKeyUp => KeyAction("extendedKeyUp", action),
            PayloadActionKind.UnknownRaw => new PayloadDocumentAction
            {
                Type = "raw",
                RawHex = PayloadCodec.BytesToHex(action.Raw),
                Comment = "Advanced raw bytes; avoid unless you know the firmware format."
            },
            _ => throw new PayloadCodecException($"Unsupported action for export: {action.Kind}")
        };
    }

    public PayloadAction ToPayloadAction()
    {
        return Type.Trim().ToLowerInvariant() switch
        {
            "tap" => throw new PayloadCodecException("tap must be expanded through ToPayloadActions."),
            "keydown" => KeyPayload(PayloadActionKind.KeyDown),
            "keyup" => KeyPayload(PayloadActionKind.KeyUp),
            "fixeddelay" or "delay" => FixedDelayPayload(),
            "randomdelay" => RandomDelayPayload(),
            "mousebuttondown" => MouseButtonPayload(PayloadActionKind.MouseButtonDown),
            "mousebuttonup" => MouseButtonPayload(PayloadActionKind.MouseButtonUp),
            "mouseclick" => throw new PayloadCodecException("mouseClick must be expanded through ToPayloadActions."),
            "mousemove" => throw new PayloadCodecException("mouseMove must be expanded through ToPayloadActions."),
            "mousewheel" => MouseWheelPayload(),
            "extendedtap" => KeyPayload(PayloadActionKind.ExtendedTap),
            "extendedkeydown" => KeyPayload(PayloadActionKind.ExtendedKeyDown),
            "extendedkeyup" => KeyPayload(PayloadActionKind.ExtendedKeyUp),
            "raw" => RawPayload(),
            _ => throw new PayloadCodecException($"Unsupported imported action type: {Type}")
        };
    }

    public IReadOnlyList<PayloadAction> ToPayloadActions()
    {
        if (Type.Trim().Equals("tap", StringComparison.OrdinalIgnoreCase))
        {
            return SafeTapPayloads();
        }

        if (Type.Trim().Equals("mouseClick", StringComparison.OrdinalIgnoreCase))
        {
            return SafeMouseClickPayloads();
        }

        if (Type.Trim().Equals("mouseMove", StringComparison.OrdinalIgnoreCase))
        {
            return PayloadCodec.SplitMouseMove(Dx.GetValueOrDefault(), Dy.GetValueOrDefault());
        }

        return [ToPayloadAction()];
    }

    private static PayloadDocumentAction KeyAction(string type, PayloadAction action)
    {
        var code = action.KeyCode ?? 0;
        return new PayloadDocumentAction
        {
            Type = type,
            Key = KeyCodeMap.NameFor(code),
            KeyCode = code
        };
    }

    private static PayloadDocumentAction MouseButtonAction(string type, PayloadAction action)
    {
        var button = action.MouseButton ?? 1;
        return new PayloadDocumentAction
        {
            Type = type,
            Button = PayloadAction.MouseButtonName(button).ToLowerInvariant(),
            ButtonNumber = button
        };
    }

    private PayloadAction KeyPayload(PayloadActionKind kind)
    {
        var code = ResolveKeyCode();
        var action = new PayloadAction(kind, 0, 0, [], KeyCode: code);
        var raw = PayloadCodec.EncodeAction(action);
        return action with { Raw = raw, Length = raw.Length };
    }

    private IReadOnlyList<PayloadAction> SafeTapPayloads()
    {
        var code = ResolveKeyCode();
        var down = new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: code);
        var up = new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: code);
        var delayRaw = PayloadCodec.EncodeFixedDelay(PayloadCodec.ImportedTapHoldMs);
        var delay = new PayloadAction(PayloadActionKind.FixedDelay, 0, delayRaw.Length, delayRaw, Milliseconds: PayloadCodec.ImportedTapHoldMs);
        var downRaw = PayloadCodec.EncodeAction(down);
        var upRaw = PayloadCodec.EncodeAction(up);

        return
        [
            down with { Raw = downRaw, Length = downRaw.Length },
            delay,
            up with { Raw = upRaw, Length = upRaw.Length }
        ];
    }

    private PayloadAction FixedDelayPayload()
    {
        var ms = Ms ?? throw new PayloadCodecException("fixedDelay requires ms.");
        var raw = PayloadCodec.EncodeFixedDelay(ms);
        return new PayloadAction(PayloadActionKind.FixedDelay, 0, raw.Length, raw, Milliseconds: ms);
    }

    private PayloadAction RandomDelayPayload()
    {
        var minMs = MinMs ?? throw new PayloadCodecException("randomDelay requires minMs.");
        var maxMs = MaxMs ?? throw new PayloadCodecException("randomDelay requires maxMs.");
        var raw = PayloadCodec.EncodeRandomDelay(minMs, maxMs);
        return new PayloadAction(PayloadActionKind.RandomDelay, 0, raw.Length, raw, MinMilliseconds: minMs, MaxMilliseconds: maxMs);
    }

    private IReadOnlyList<PayloadAction> SafeMouseClickPayloads()
    {
        var button = ResolveMouseButton();
        var holdMs = Math.Clamp(HoldMs ?? PayloadCodec.ImportedTapHoldMs, 1, 1000);
        var downRaw = PayloadCodec.EncodeMouseButton(button, down: true);
        var delayRaw = PayloadCodec.EncodeFixedDelay(holdMs);
        var upRaw = PayloadCodec.EncodeMouseButton(button, down: false);

        return
        [
            new PayloadAction(PayloadActionKind.MouseButtonDown, 0, downRaw.Length, downRaw, MouseButton: button),
            new PayloadAction(PayloadActionKind.FixedDelay, 0, delayRaw.Length, delayRaw, Milliseconds: holdMs),
            new PayloadAction(PayloadActionKind.MouseButtonUp, 0, upRaw.Length, upRaw, MouseButton: button)
        ];
    }

    private PayloadAction MouseButtonPayload(PayloadActionKind kind)
    {
        var button = ResolveMouseButton();
        var raw = PayloadCodec.EncodeMouseButton(button, kind == PayloadActionKind.MouseButtonDown);
        return new PayloadAction(kind, 0, raw.Length, raw, MouseButton: button);
    }

    private PayloadAction MouseWheelPayload()
    {
        var wheel = Wheel.GetValueOrDefault();
        var pan = Pan.GetValueOrDefault();
        var raw = PayloadCodec.EncodeMouseWheel(wheel, pan);
        return new PayloadAction(PayloadActionKind.MouseWheel, 0, raw.Length, raw, Wheel: wheel, Pan: pan);
    }

    private PayloadAction RawPayload()
    {
        var raw = PayloadCodec.ParseHex(RawHex ?? throw new PayloadCodecException("raw action requires rawHex."));
        return new PayloadAction(PayloadActionKind.UnknownRaw, 0, raw.Length, raw);
    }

    private int ResolveKeyCode()
    {
        if (KeyCode is int code)
        {
            return code;
        }

        if (KeyCodeMap.TryFromName(Key, out code))
        {
            return code;
        }

        throw new PayloadCodecException($"Unknown key name: {Key ?? "<missing>"}");
    }

    private int ResolveMouseButton()
    {
        if (ButtonNumber is int number)
        {
            if (number is < 1 or > 8)
            {
                throw new PayloadCodecException("Mouse button number must be between 1 and 8.");
            }

            return number;
        }

        var normalized = (Button ?? string.Empty).Trim().ToLowerInvariant();
        normalized = normalized.Replace("mouse", string.Empty).Replace("button", string.Empty).Replace("/", " ").Trim();

        return normalized switch
        {
            "left" or "l" or "1" => 1,
            "right" or "r" or "2" => 2,
            "middle" or "mid" or "m" or "3" => 3,
            "x1" or "back" or "4" => 4,
            "x2" or "forward" or "5" => 5,
            "6" => 6,
            "7" => 7,
            "8" => 8,
            _ => throw new PayloadCodecException($"Unknown mouse button: {Button ?? "<missing>"}")
        };
    }
}
