using System;
using System.Collections.Generic;
using Microsoft.VisualStudio.TestTools.UnitTesting;
using System.Linq;
using System.Runtime.InteropServices;
using Microsoft.Win32.SafeHandles;
using Hs75tTool.Core;

namespace Hs75tTool.Tests;

[TestClass]
public sealed class Hs75tPayloadBufferTests
{
    [TestMethod]
    public void EncodesAndDecodesSlotsCorrectly()
    {
        // 1. Create a set of mock slots with actions
        var slots = new List<PayloadSlot>();
        for (int i = 0; i < 16; i++)
        {
            slots.Add(new PayloadSlot(i));
        }

        // Slot 0: Key Tap and Fixed Delay
        var slot0Actions = new List<PayloadAction>
        {
            new PayloadAction(PayloadActionKind.KeyDown, 0, 8, [], KeyCode: 0x14), // 'Q' Key Down
            new PayloadAction(PayloadActionKind.FixedDelay, 0, 8, [], Milliseconds: 100),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 8, [], KeyCode: 0x14), // 'Q' Key Up
            new PayloadAction(PayloadActionKind.FixedDelay, 0, 8, [], Milliseconds: 50)
        };
        slots[0].SetActions(slot0Actions, dirty: true);

        // Slot 3: Mouse Clicks and Random Delay
        var slot3Actions = new List<PayloadAction>
        {
            new PayloadAction(PayloadActionKind.MouseButtonDown, 0, 8, [], MouseButton: 1), // Left Down
            new PayloadAction(PayloadActionKind.RandomDelay, 0, 8, [], MinMilliseconds: 1000, MaxMilliseconds: 8000),
            new PayloadAction(PayloadActionKind.MouseButtonUp, 0, 8, [], MouseButton: 1), // Left Up
            new PayloadAction(PayloadActionKind.FixedDelay, 0, 8, [], Milliseconds: 200)
        };
        slots[3].SetActions(slot3Actions, dirty: true);

        // 2. Encode slots
        byte[] encoded = Hs75tPayloadBuffer.EncodeSlots(slots);

        // 3. Decode slots
        var decodedSlots = Hs75tPayloadBuffer.DecodeSlots(encoded);

        // 4. Verify Slot 0
        Assert.AreEqual(4, decodedSlots[0].Actions.Count);
        Assert.AreEqual(PayloadActionKind.KeyDown, decodedSlots[0].Actions[0].Kind);
        Assert.AreEqual(0x14, decodedSlots[0].Actions[0].KeyCode);
        Assert.AreEqual(PayloadActionKind.FixedDelay, decodedSlots[0].Actions[1].Kind);
        Assert.AreEqual(100, decodedSlots[0].Actions[1].Milliseconds);
        Assert.AreEqual(PayloadActionKind.KeyUp, decodedSlots[0].Actions[2].Kind);
        Assert.AreEqual(0x14, decodedSlots[0].Actions[2].KeyCode);
        Assert.AreEqual(PayloadActionKind.FixedDelay, decodedSlots[0].Actions[3].Kind);
        Assert.AreEqual(50, decodedSlots[0].Actions[3].Milliseconds);

        // 5. Verify Slot 3
        Assert.AreEqual(4, decodedSlots[3].Actions.Count);
        Assert.AreEqual(PayloadActionKind.MouseButtonDown, decodedSlots[3].Actions[0].Kind);
        Assert.AreEqual(1, decodedSlots[3].Actions[0].MouseButton);
        Assert.AreEqual(PayloadActionKind.RandomDelay, decodedSlots[3].Actions[1].Kind);
        Assert.AreEqual(1000, decodedSlots[3].Actions[1].MinMilliseconds);
        Assert.AreEqual(8000, decodedSlots[3].Actions[1].MaxMilliseconds);
        Assert.AreEqual(PayloadActionKind.MouseButtonUp, decodedSlots[3].Actions[2].Kind);
        Assert.AreEqual(1, decodedSlots[3].Actions[2].MouseButton);
        Assert.AreEqual(PayloadActionKind.FixedDelay, decodedSlots[3].Actions[3].Kind);
        Assert.AreEqual(200, decodedSlots[3].Actions[3].Milliseconds);

        // 6. Verify unused slots are empty
        for (int i = 0; i < 16; i++)
        {
            if (i != 0 && i != 3)
            {
                Assert.AreEqual(0, decodedSlots[i].Actions.Count);
            }
        }
    }

    [TestMethod]
    public void ProbeDevicesTest()
    {
        var devices = HidSharp.DeviceList.Local.GetHidDevices(0x05ac)
            .Where(d => d.ProductID == 0x0256)
            .ToArray();

        Console.WriteLine($"=== ProbeDevicesTest: Found {devices.Length} candidates ===");
        int successCount = 0;
        
        var config = new HidSharp.OpenConfiguration();
        config.SetOption(HidSharp.OpenOption.Exclusive, false);

        for (int i = 0; i < devices.Length; i++)
        {
            var dev = devices[i];
            bool success = false;
            string error = "";
            try
            {
                var stream = dev.Open(config);
                success = true;
                stream.Close();
                successCount++;
            }
            catch (Exception ex)
            {
                error = ex.Message;
            }
            Console.WriteLine($"Candidate {i}: Path={dev.DevicePath}, Success={success}, MaxOut={dev.GetMaxOutputReportLength()}, MaxIn={dev.GetMaxInputReportLength()}, MaxFeature={dev.GetMaxFeatureReportLength()}, Error={error}");
        }
        Console.WriteLine($"=== ProbeDevicesTest end: {successCount} succeeded ===");
        Assert.IsTrue(successCount > 0, "No HS75T interfaces could be opened!");
    }

    [TestMethod]
    public void EncodesNativeVendorPayloadPayload()
    {
        var slots = Enumerable.Range(0, Hs75tPayloadBuffer.TotalSlots)
            .Select(index => new PayloadSlot(index))
            .ToList();

        slots[0].SetActions([
            new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 0x11),
            new PayloadAction(PayloadActionKind.FixedDelay, 0, 0, [], Milliseconds: 50),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 0x11)
        ], dirty: true);

        var payload = Hs75tPayloadBuffer.EncodeNativeVendorPayload(slots, out int packets, out int usedLength);

        Assert.AreEqual(8, packets);
        Assert.AreEqual(16, usedLength);
        CollectionAssert.AreEqual(new byte[] { 0x90, 0x01, 0x00, 0x00, 0x94, 0x06, 0x00, 0x00 }, payload.Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x3F, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }, payload.Skip(6 * 64 + 16).Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x11, 0xB0, 0x32, 0x00, 0x00, 0x50 }, payload.Skip(6 * 64 + 24).Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x11, 0x30, 0x00, 0x00, 0x00, 0x50 }, payload.Skip(6 * 64 + 32).Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0xAA, 0x55 }, payload.TakeLast(2).ToArray());
    }

    [TestMethod]
    public void EncodesNativeTopLayerBindingPayload()
    {
        var payload = Hs75tKeyBindingEncoder.EncodeNativeTopLayerBindings([
            new SlotBinding
            {
                SlotIndex = 0,
                Type = BindingType.Keyboard,
                Code = 0x3F,
                PlaybackMode = "once",
                RepeatCount = 1
            },
            new SlotBinding
            {
                SlotIndex = 1,
                Type = BindingType.Keyboard,
                Code = 0x40,
                PlaybackMode = "repeat",
                RepeatCount = 1
            }
        ], slotOrdinalMap: new Dictionary<int, int> { [0] = 0, [1] = 1 });

        Assert.AreEqual(9 * 64, payload.Length);
        CollectionAssert.AreEqual(new byte[] { 0x06, 0x00, 0x00, 0x00 }, payload.Skip(7 * 4).Take(4).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x06, 0x01, 0x01, 0x01 }, payload.Skip(8 * 4).Take(4).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0xAA, 0x55 }, payload.TakeLast(2).ToArray());
    }

    [TestMethod]
    public void EncodesNativeVendorPayloadWithRandomDelay()
    {
        var slots = Enumerable.Range(0, Hs75tPayloadBuffer.TotalSlots)
            .Select(index => new PayloadSlot(index))
            .ToList();

        slots[0].SetActions([
            new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 0x11),
            new PayloadAction(PayloadActionKind.RandomDelay, 0, 0, [], MinMilliseconds: 1000, MaxMilliseconds: 8000),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 0x11)
        ], dirty: true);

        var payload = Hs75tPayloadBuffer.EncodeNativeVendorPayload(slots, out int packets, out int usedLength);
        
        Assert.IsTrue(packets > 6);
        Assert.AreEqual(16, usedLength); // 2 records * 8 bytes = 16 bytes

        // Record 0 (KeyDown with Random Delay): 00 00 11 B0 7D A0 1F 50
        var record0 = payload.Skip(6 * 64 + 24).Take(8).ToArray();
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x11, 0xB0, 0x7D, 0xA0, 0x1F, 0x50 }, record0);

        // Record 1 (KeyUp with 0ms Delay): 00 00 11 30 00 00 00 50
        var record1 = payload.Skip(6 * 64 + 32).Take(8).ToArray();
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x11, 0x30, 0x00, 0x00, 0x00, 0x50 }, record1);
    }

    [TestMethod]
    public void EncodesHs75tLongFixedDelayAsOneNativeRecord()
    {
        var slots = Enumerable.Range(0, Hs75tPayloadBuffer.TotalSlots)
            .Select(index => new PayloadSlot(index))
            .ToList();

        slots[0].SetActions([
            new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 0x04),
            new PayloadAction(PayloadActionKind.FixedDelay, 0, 0, [], Milliseconds: 1000),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 0x04)
        ], dirty: true);

        var payload = Hs75tPayloadBuffer.EncodeNativeVendorPayload(slots, out _, out int usedLength);

        Assert.AreEqual(16, usedLength);
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x04, 0xB0, 0xE8, 0x03, 0x00, 0x50 }, payload.Skip(6 * 64 + 24).Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x04, 0x30, 0x00, 0x00, 0x00, 0x50 }, payload.Skip(6 * 64 + 32).Take(8).ToArray());
    }

    [TestMethod]
    public void EncodesHs75tLeadingRandomDelayAsStandaloneNativeDelay()
    {
        var slots = Enumerable.Range(0, Hs75tPayloadBuffer.TotalSlots)
            .Select(index => new PayloadSlot(index))
            .ToList();

        slots[0].SetActions([
            new PayloadAction(PayloadActionKind.RandomDelay, 0, 0, [], MinMilliseconds: 1000, MaxMilliseconds: 8000),
            new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 0x04),
            new PayloadAction(PayloadActionKind.FixedDelay, 0, 0, [], Milliseconds: 100),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 0x04)
        ], dirty: true);

        var payload = Hs75tPayloadBuffer.EncodeNativeVendorPayload(slots, out _, out int usedLength);

        Assert.AreEqual(24, usedLength);
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x00, 0x50, 0x7D, 0xA0, 0x1F, 0x50 }, payload.Skip(6 * 64 + 24).Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x04, 0xB0, 0x64, 0x00, 0x00, 0x50 }, payload.Skip(6 * 64 + 32).Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x04, 0x30, 0x00, 0x00, 0x00, 0x50 }, payload.Skip(6 * 64 + 40).Take(8).ToArray());
    }

    [TestMethod]
    public void EncodesHs75tUserRange100To8000AsSurvivableRandomDelay()
    {
        var slots = Enumerable.Range(0, Hs75tPayloadBuffer.TotalSlots)
            .Select(index => new PayloadSlot(index))
            .ToList();

        slots[0].SetActions([
            new PayloadAction(PayloadActionKind.KeyDown, 0, 0, [], KeyCode: 0x04),
            new PayloadAction(PayloadActionKind.RandomDelay, 0, 0, [], MinMilliseconds: 100, MaxMilliseconds: 8000),
            new PayloadAction(PayloadActionKind.KeyUp, 0, 0, [], KeyCode: 0x04)
        ], dirty: true);

        var payload = Hs75tPayloadBuffer.EncodeNativeVendorPayload(slots, out _, out _);

        // 100 ms rounds up to one 8 ms unit boundary: 104-8000 ms -> 0x501FA00D.
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x04, 0xB0, 0x0D, 0xA0, 0x1F, 0x50 }, payload.Skip(6 * 64 + 24).Take(8).ToArray());
        CollectionAssert.AreEqual(new byte[] { 0x00, 0x00, 0x04, 0x30, 0x00, 0x00, 0x00, 0x50 }, payload.Skip(6 * 64 + 32).Take(8).ToArray());
    }

    [TestMethod]
    public void ReflectionTest()
    {
        var config = new HidSharp.OpenConfiguration();
        Console.WriteLine("=== OpenConfiguration Options ===");
        try
        {
            var options = config.GetOptionsList();
            foreach (var opt in options)
            {
                Console.WriteLine($"Option: {opt}");
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine($"Error listing options: {ex.Message}");
        }
    }

    [TestMethod]
    public void ClassReflectionTest()
    {
        Console.WriteLine("=== Reflection on OpenOption ===");
        var type = typeof(HidSharp.OpenOption);
        foreach (var f in type.GetFields(System.Reflection.BindingFlags.Public | System.Reflection.BindingFlags.Static))
        {
            Console.WriteLine($"Static Field: {f.FieldType.Name} {f.Name}");
        }
        foreach (var p in type.GetProperties(System.Reflection.BindingFlags.Public | System.Reflection.BindingFlags.Static))
        {
            Console.WriteLine($"Static Property: {p.PropertyType.Name} {p.Name}");
        }
        foreach (var m in type.GetMethods(System.Reflection.BindingFlags.Public | System.Reflection.BindingFlags.Static))
        {
            Console.WriteLine($"Static Method: {m.ReturnType.Name} {m.Name}");
        }
    }

    } 
