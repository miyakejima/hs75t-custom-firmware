using Hs75tTool.Core;

namespace Hs75tTool.Tests;

[TestClass]
public sealed class PayloadCodecTests
{
    [TestMethod]
    public void DecodesExistingRawPayload()
    {
        var actions = PayloadCodec.Decode(PayloadCodec.ParseHex("01 02 04 01 03 04 01 02 07 01 03 07"));

        Assert.AreEqual(4, actions.Count);
        Assert.AreEqual(PayloadActionKind.KeyDown, actions[0].Kind);
        Assert.AreEqual(4, actions[0].KeyCode);
        Assert.AreEqual(PayloadActionKind.KeyUp, actions[1].Kind);
        Assert.AreEqual(7, actions[2].KeyCode);
    }

    [TestMethod]
    public void EncodesAndDecodesFixedDelay()
    {
        var raw = PayloadCodec.EncodeFixedDelay(3000);

        CollectionAssert.AreEqual(new byte[] { 0x01, 0x04, 0xb9, 0x0c }, raw);
        Assert.AreEqual(3000, PayloadCodec.Decode(raw)[0].Milliseconds);
    }

    [DataTestMethod]
    [DataRow(1000, 8000)]
    [DataRow(3000, 8000)]
    [DataRow(0, 0)]
    [DataRow(65024, 65024)]
    public void EncodesAndDecodesRandomDelay(int minMs, int maxMs)
    {
        var raw = PayloadCodec.EncodeRandomDelay(minMs, maxMs);
        var action = PayloadCodec.Decode(raw)[0];

        Assert.AreEqual(PayloadActionKind.RandomDelay, action.Kind);
        Assert.AreEqual(minMs, action.MinMilliseconds);
        Assert.AreEqual(maxMs, action.MaxMilliseconds);
    }

    [TestMethod]
    public void EncodesKnownRandomDelayBytes()
    {
        CollectionAssert.AreEqual(
            new byte[] { 0x01, 0x08, 0xc4, 0x0c, 0x60, 0x20 },
            PayloadCodec.EncodeRandomDelay(3000, 8000));
    }

    [TestMethod]
    public void PreservesUnknownRawActions()
    {
        var actions = PayloadCodec.Decode(PayloadCodec.ParseHex("01 99 aa 01 02 04"));
        var encoded = PayloadCodec.Encode(actions);

        CollectionAssert.AreEqual(new byte[] { 0x01, 0x99, 0xaa, 0x01, 0x02, 0x04 }, encoded);
    }

    [DataTestMethod]
    [DataRow(5000, 1000)]
    [DataRow(-1, 1000)]
    [DataRow(0, 65025)]
    public void RejectsInvalidRandomRanges(int minMs, int maxMs)
    {
        Assert.ThrowsException<PayloadCodecException>(() => PayloadCodec.EncodeRandomDelay(minMs, maxMs));
    }

    [TestMethod]
    public void EncodesAndDecodesSlots()
    {
        var slots = new[]
        {
            new PayloadSlot(0, PayloadCodec.ParseHex("01 02 04")),
            new PayloadSlot(1),
            new PayloadSlot(2, PayloadCodec.ParseHex("01 08 c4 0c 60 20"))
        };

        var buffer = PayloadBuffer.EncodeSlots(slots);
        var decoded = PayloadBuffer.DecodeSlots(buffer, 3);

        Assert.AreEqual(3, decoded.Count);
        CollectionAssert.AreEqual(slots[0].RawBytes, decoded[0].RawBytes);
        Assert.AreEqual(0, decoded[1].RawBytes.Length);
        CollectionAssert.AreEqual(slots[2].RawBytes, decoded[2].RawBytes);
    }

    [TestMethod]
    public void PayloadDocumentImportsAiFriendlyJson()
    {
        var json = """
        {
          "format": "Hs75tToolPayload",
          "version": 1,
          "name": "Overlap and random delay example",
          "actions": [
            { "type": "keyDown", "key": "LCtrl" },
            { "type": "keyDown", "key": "A" },
            { "type": "fixedDelay", "ms": 50 },
            { "type": "keyUp", "key": "A" },
            { "type": "keyUp", "key": "LCtrl" },
            { "type": "randomDelay", "minMs": 1000, "maxMs": 8000 },
            { "type": "keyDown", "key": "W" },
            { "type": "keyDown", "key": "D" },
            { "type": "fixedDelay", "ms": 120 },
            { "type": "keyUp", "key": "D" },
            { "type": "keyUp", "key": "W" }
          ]
        }
        """;

        var actions = PayloadDocument.FromJson(json).ToPayloadActions();
        var raw = PayloadCodec.Encode(actions);
        var decoded = PayloadCodec.Decode(raw);

        Assert.AreEqual(11, decoded.Count);
        Assert.AreEqual(PayloadActionKind.KeyDown, decoded[0].Kind);
        Assert.AreEqual(224, decoded[0].KeyCode);
        Assert.AreEqual(PayloadActionKind.RandomDelay, decoded[5].Kind);
        Assert.AreEqual(1000, decoded[5].MinMilliseconds);
        Assert.AreEqual(8000, decoded[5].MaxMilliseconds);
    }

    [TestMethod]
    public void PayloadDocumentExportsReadableJson()
    {
        var actions = new[]
        {
            new PayloadAction(PayloadActionKind.KeyDown, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 4)), KeyCode: 4),
            new PayloadAction(PayloadActionKind.RandomDelay, 0, 6, PayloadCodec.EncodeRandomDelay(3000, 8000), MinMilliseconds: 3000, MaxMilliseconds: 8000),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 4)), KeyCode: 4)
        };

        var json = PayloadDocument.FromActions("Test", "Example", actions).ToJson();

        StringAssert.Contains(json, "\"type\": \"keyDown\"");
        StringAssert.Contains(json, "\"key\": \"A\"");
        StringAssert.Contains(json, "\"type\": \"randomDelay\"");
        StringAssert.Contains(json, "\"minMs\": 3000");
    }

    [TestMethod]
    public void PayloadPresetRoundTripsNamedActions()
    {
        var actions = new[]
        {
            new PayloadAction(PayloadActionKind.KeyDown, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 4)), KeyCode: 4),
            new PayloadAction(PayloadActionKind.RandomDelay, 0, 6, PayloadCodec.EncodeRandomDelay(1000, 8000), MinMilliseconds: 1000, MaxMilliseconds: 8000),
            new PayloadAction(PayloadActionKind.MouseButtonDown, 0, 4, PayloadCodec.EncodeMouseButton(1, down: true), MouseButton: 1),
            new PayloadAction(PayloadActionKind.FixedDelay, 0, 4, PayloadCodec.EncodeFixedDelay(50), Milliseconds: 50),
            new PayloadAction(PayloadActionKind.MouseButtonUp, 0, 4, PayloadCodec.EncodeMouseButton(1, down: false), MouseButton: 1),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 4)), KeyCode: 4)
        };

        var preset = PayloadPreset.FromActions("clicking blah blah", actions);
        var roundTripped = preset.ToPayloadActions();

        Assert.AreEqual("clicking blah blah", preset.Name);
        Assert.AreEqual(actions.Length, roundTripped.Count);
        Assert.AreEqual(PayloadActionKind.RandomDelay, roundTripped[1].Kind);
        Assert.AreEqual(1000, roundTripped[1].MinMilliseconds);
        Assert.AreEqual(PayloadActionKind.MouseButtonDown, roundTripped[2].Kind);
        Assert.AreEqual(PayloadActionKind.MouseButtonUp, roundTripped[4].Kind);
    }

    [TestMethod]
    public void PayloadDocumentImportsPlaybackRepeatSettings()
    {
        var json = """
        {
          "format": "Hs75tToolPayload",
          "version": 1,
          "name": "Repeat smoke test",
          "playback": {
            "mode": "repeat",
            "repeatCount": 7
          },
          "actions": [
            { "type": "tap", "key": "A" }
          ]
        }
        """;

        var document = PayloadDocument.FromJson(json);

        Assert.AreEqual("repeat", document.Playback.Mode);
        Assert.AreEqual(7, document.Playback.RepeatCount);
        Assert.AreEqual(3, document.ToPayloadActions().Count);
    }

    [TestMethod]
    public void PayloadDocumentExpandsTapToSafeDownDelayUp()
    {
        var json = """
        {
          "format": "Hs75tToolPayload",
          "version": 1,
          "name": "Tap smoke test",
          "actions": [
            { "type": "tap", "key": "S" }
          ]
        }
        """;

        var actions = PayloadDocument.FromJson(json).ToPayloadActions();

        Assert.AreEqual(3, actions.Count);
        Assert.AreEqual(PayloadActionKind.KeyDown, actions[0].Kind);
        Assert.AreEqual(22, actions[0].KeyCode);
        Assert.AreEqual(PayloadActionKind.FixedDelay, actions[1].Kind);
        Assert.AreEqual(PayloadCodec.ImportedTapHoldMs, actions[1].Milliseconds);
        Assert.AreEqual(PayloadActionKind.KeyUp, actions[2].Kind);
        Assert.AreEqual(22, actions[2].KeyCode);
    }

    [TestMethod]
    public void PayloadCodecValidationRejectsUnsafeTapOpcode()
    {
        var action = new PayloadAction(PayloadActionKind.Tap, 0, 3, PayloadCodec.ParseHex("01 01 16"), KeyCode: 22);

        var warnings = PayloadCodec.Validate([action]);

        Assert.IsTrue(warnings.Any(warning => warning.Contains("Tap actions are unsafe", StringComparison.OrdinalIgnoreCase)));
    }

    [TestMethod]
    public void ValidationAllowsOverlappingBalancedKeyHolds()
    {
        var actions = new[]
        {
            new PayloadAction(PayloadActionKind.KeyDown, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 26)), KeyCode: 26),
            new PayloadAction(PayloadActionKind.KeyDown, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 4)), KeyCode: 4),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 4)), KeyCode: 4),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 26)), KeyCode: 26)
        };

        var warnings = PayloadCodec.Validate(actions);

        Assert.IsFalse(warnings.Any(warning => warning.Contains("still down", StringComparison.OrdinalIgnoreCase)));
        Assert.IsFalse(warnings.Any(warning => warning.Contains("without a matching down", StringComparison.OrdinalIgnoreCase)));
        Assert.IsFalse(warnings.Any(warning => warning.Contains("down again", StringComparison.OrdinalIgnoreCase)));
    }

    [TestMethod]
    public void ValidationRejectsKeyboardStuckStates()
    {
        var actions = new[]
        {
            new PayloadAction(PayloadActionKind.KeyUp, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 4)), KeyCode: 4),
            new PayloadAction(PayloadActionKind.KeyDown, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 7)), KeyCode: 7),
            new PayloadAction(PayloadActionKind.KeyDown, 0, 3, PayloadCodec.EncodeAction(new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 7)), KeyCode: 7)
        };

        var warnings = PayloadCodec.Validate(actions);

        Assert.IsTrue(warnings.Any(warning => warning.Contains("A has an up event", StringComparison.OrdinalIgnoreCase)));
        Assert.IsTrue(warnings.Any(warning => warning.Contains("D is pressed down again", StringComparison.OrdinalIgnoreCase)));
        Assert.IsTrue(warnings.Any(warning => warning.Contains("D is still down", StringComparison.OrdinalIgnoreCase)));
    }

    [TestMethod]
    public void ValidationRejectsMouseButtonStuckStates()
    {
        var actions = new[]
        {
            new PayloadAction(PayloadActionKind.MouseButtonUp, 0, 4, PayloadCodec.EncodeMouseButton(1, down: false), MouseButton: 1),
            new PayloadAction(PayloadActionKind.MouseButtonDown, 0, 4, PayloadCodec.EncodeMouseButton(2, down: true), MouseButton: 2),
            new PayloadAction(PayloadActionKind.MouseButtonDown, 0, 4, PayloadCodec.EncodeMouseButton(2, down: true), MouseButton: 2)
        };

        var warnings = PayloadCodec.Validate(actions);

        Assert.IsTrue(warnings.Any(warning => warning.Contains("Mouse Left has an up event", StringComparison.OrdinalIgnoreCase)));
        Assert.IsTrue(warnings.Any(warning => warning.Contains("Mouse Right is pressed down again", StringComparison.OrdinalIgnoreCase)));
        Assert.IsTrue(warnings.Any(warning => warning.Contains("Mouse Right is still down", StringComparison.OrdinalIgnoreCase)));
    }

    [TestMethod]
    public void EncodesAndDecodesMouseButtonMoveAndWheel()
    {
        var actions = new[]
        {
            new PayloadAction(PayloadActionKind.MouseButtonDown, 0, 4, PayloadCodec.EncodeMouseButton(1, down: true), MouseButton: 1),
            new PayloadAction(PayloadActionKind.MouseMove, 0, 4, PayloadCodec.EncodeMouseMove(-127, 127), DeltaX: -127, DeltaY: 127),
            new PayloadAction(PayloadActionKind.MouseWheel, 0, 4, PayloadCodec.EncodeMouseWheel(-1, 1), Wheel: -1, Pan: 1),
            new PayloadAction(PayloadActionKind.MouseButtonUp, 0, 4, PayloadCodec.EncodeMouseButton(1, down: false), MouseButton: 1)
        };

        var decoded = PayloadCodec.Decode(PayloadCodec.Encode(actions));

        Assert.AreEqual(PayloadActionKind.MouseButtonDown, decoded[0].Kind);
        Assert.AreEqual(1, decoded[0].MouseButton);
        Assert.AreEqual(PayloadActionKind.MouseMove, decoded[1].Kind);
        Assert.AreEqual(-127, decoded[1].DeltaX);
        Assert.AreEqual(127, decoded[1].DeltaY);
        Assert.AreEqual(PayloadActionKind.MouseWheel, decoded[2].Kind);
        Assert.AreEqual(-1, decoded[2].Wheel);
        Assert.AreEqual(1, decoded[2].Pan);
        Assert.AreEqual(PayloadActionKind.MouseButtonUp, decoded[3].Kind);
    }

    [TestMethod]
    public void SplitsLargeMouseMoveIntoSafeChunks()
    {
        var chunks = PayloadCodec.SplitMouseMove(300, -300);

        Assert.IsTrue(chunks.Count > 1);
        Assert.IsTrue(chunks.All(action => Math.Abs(action.DeltaX ?? 0) <= PayloadCodec.MaxMouseDelta));
        Assert.IsTrue(chunks.All(action => Math.Abs(action.DeltaY ?? 0) <= PayloadCodec.MaxMouseDelta));
        Assert.AreEqual(300, chunks.Sum(action => action.DeltaX ?? 0));
        Assert.AreEqual(-300, chunks.Sum(action => action.DeltaY ?? 0));
    }

    [TestMethod]
    public void PayloadDocumentImportsMouseActions()
    {
        var json = """
        {
          "format": "Hs75tToolPayload",
          "version": 1,
          "name": "Mouse smoke test",
          "actions": [
            { "type": "mouseClick", "button": "left", "holdMs": 35 },
            { "type": "mouseMove", "dx": 130, "dy": -1 },
            { "type": "mouseWheel", "wheel": -1, "pan": 0 }
          ]
        }
        """;

        var actions = PayloadDocument.FromJson(json).ToPayloadActions();
        var decoded = PayloadCodec.Decode(PayloadCodec.Encode(actions));

        Assert.AreEqual(PayloadActionKind.MouseButtonDown, decoded[0].Kind);
        Assert.AreEqual(PayloadActionKind.FixedDelay, decoded[1].Kind);
        Assert.AreEqual(PayloadActionKind.MouseButtonUp, decoded[2].Kind);
        Assert.AreEqual(PayloadActionKind.MouseMove, decoded[3].Kind);
        Assert.AreEqual(127, decoded[3].DeltaX);
        Assert.AreEqual(PayloadActionKind.MouseMove, decoded[4].Kind);
        Assert.AreEqual(3, decoded[4].DeltaX);
        Assert.AreEqual(PayloadActionKind.MouseWheel, decoded[5].Kind);
    }
}
