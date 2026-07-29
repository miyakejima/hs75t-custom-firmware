using System;
using System.Collections.Generic;
using System.IO;

namespace Hs75tTool.Core;

public static class Hs75tPayloadBuffer
{
    public const int TotalSlots = 16;
    public const int HeaderSize = 64;   // 0x9580 to 0x95BF
    public const int OffsetSize = 64;   // 0x95C0 to 0x95FF (16 slots * 4 bytes)
    public const int BaseOffset = HeaderSize + OffsetSize; // 128 bytes
    public const int NativePayloadStartOffset = 0x190;
    public const int NativePayloadMaxPayloadBytes = 0xE00;
    public const int NativePacketSize = 64;
    public const int NativeReportSize = 65;
    public const int NativePayloadHeaderPackets = 1;
    public const int NativePayloadPaddingPackets = 5;

    public static byte[] EncodeSlots(IReadOnlyList<PayloadSlot> slots)
    {
        var compiledSequences = new List<byte[]>();
        for (int i = 0; i < TotalSlots; i++)
        {
            if (i < slots.Count && slots[i].Actions.Count > 0)
            {
                compiledSequences.Add(Hs75tPayloadEncoder.Encode(slots[i].Actions));
            }
            else
            {
                compiledSequences.Add(Array.Empty<byte>());
            }
        }

        var offsets = new uint[TotalSlots];
        int currentOffset = BaseOffset - HeaderSize; 
        
        for (int i = 0; i < TotalSlots; i++)
        {
            offsets[i] = (uint)currentOffset;
            currentOffset += compiledSequences[i].Length;
        }

        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);

        for (int idx = 0; idx < HeaderSize; idx++)
        {
            writer.Write((byte)0xFF);
        }

        for (int i = 0; i < TotalSlots; i++)
        {
            writer.Write(offsets[i]);
        }

        for (int i = 0; i < TotalSlots; i++)
        {
            if (compiledSequences[i].Length > 0)
            {
                writer.Write(compiledSequences[i]);
            }
        }

        return ms.ToArray();
    }

    public static byte[] EncodeNativeVendorPayload(IReadOnlyList<PayloadSlot> slots, out int packetCount, out int usedLength, byte triggerKeyHidCode = 0x3F, int playTimes = 1)
    {
        var slot = FirstNonEmptySlot(slots);
        return EncodeNativeVendorPayload(slot, out packetCount, out usedLength, triggerKeyHidCode, playTimes);
    }

    public static byte[] EncodeNativeVendorPayload(PayloadSlot? slot, out int packetCount, out int usedLength, byte triggerKeyHidCode = 0x3F, int playTimes = 1)
    {
        var records = EncodeNativeRecords(slot?.Actions ?? []);
        var packets = PackNativePayloadPackets(records, triggerKeyHidCode, playTimes);
        packetCount = packets.Count;
        usedLength = records.Count * 8;

        var payload = new byte[packetCount * NativePacketSize];
        for (int i = 0; i < packets.Count; i++)
        {
            Array.Copy(packets[i], 0, payload, i * NativePacketSize, NativePacketSize);
        }

        return payload;
    }

    public static List<PayloadSlot> DecodeSlots(byte[] data)
    {
        var slots = new List<PayloadSlot>();
        if (data.Length < BaseOffset)
        {
            for (int i = 0; i < TotalSlots; i++)
            {
                slots.Add(new PayloadSlot(i));
            }
            return slots;
        }

        var offsets = new uint[TotalSlots];
        for (int i = 0; i < TotalSlots; i++)
        {
            offsets[i] = BitConverter.ToUInt32(data, HeaderSize + i * 4);
        }

        for (int i = 0; i < TotalSlots; i++)
        {
            var slot = new PayloadSlot(i);
            uint offset = offsets[i];
            if (offset != 0)
            {
                int absOffset = (int)(offset + HeaderSize); 
                if (absOffset < data.Length)
                {
                    int nextOffset = data.Length;
                    for (int j = i + 1; j < TotalSlots; j++)
                    {
                        if (offsets[j] != 0)
                        {
                            nextOffset = (int)(offsets[j] + HeaderSize);
                            break;
                        }
                    }

                    int len = nextOffset - absOffset;
                    Console.WriteLine($"Slot {i}: offset={offset}, absOffset={absOffset}, nextOffset={nextOffset}, len={len}, data.Length={data.Length}");
                    if (len > 0 && absOffset + len <= data.Length)
                    {
                        var slice = new byte[len];
                        Array.Copy(data, absOffset, slice, 0, len);
                        slot.SetActions(DecodeSequence(slice), dirty: false);
                    }
                }
            }
            slots.Add(slot);
        }

        return slots;
    }

    private static IReadOnlyList<PayloadAction> DecodeSequence(byte[] sequence)
    {
        var list = new List<PayloadAction>();
        int count = sequence.Length / 8;
        for (int i = 0; i < count; i++)
        {
            int offset = i * 8;
            byte b2 = sequence[offset + 2];
            byte b3 = sequence[offset + 3];
            uint delayWord = BitConverter.ToUInt32(sequence, offset + 4);

            PayloadActionKind kind = PayloadActionKind.UnknownRaw;
            int? keycode = null;
            int? button = null;

            byte typeFlags = (byte)(b3 & 0x70);
            if (typeFlags == 0x30)
            {
                bool isDown = (b3 & 0x80) != 0;
                kind = isDown ? PayloadActionKind.KeyDown : PayloadActionKind.KeyUp;
                keycode = b2;
            }
            else if (typeFlags == 0x10)
            {
                bool isDown = (b3 & 0x80) != 0;
                kind = isDown ? PayloadActionKind.MouseButtonDown : PayloadActionKind.MouseButtonUp;
                button = UnmapMouseButtonMask(b2);
            }
            else
            {
                kind = PayloadActionKind.FixedDelay;
            }

            if (kind != PayloadActionKind.FixedDelay)
            {
                var raw = new byte[8];
                Array.Copy(sequence, offset, raw, 0, 8);
                list.Add(new PayloadAction(kind, offset, 8, raw, KeyCode: keycode, MouseButton: button));

                if (delayWord > 0)
                {
                    if ((delayWord & 0x80000000u) != 0)
                    {
                        int randomMin = (int)(delayWord & 0xFFFF);
                        int randomRange = (int)((delayWord >> 16) & 0x7FFF);
                        int randomMax = randomMin + randomRange - 1;
                        if (randomMax < randomMin) randomMax = randomMin;
                        list.Add(new PayloadAction(PayloadActionKind.RandomDelay, offset + 4, 4, [], MinMilliseconds: randomMin, MaxMilliseconds: randomMax));
                    }
                    else
                    {
                        list.Add(new PayloadAction(PayloadActionKind.FixedDelay, offset + 4, 4, [], Milliseconds: (int)delayWord));
                    }
                }
            }
            else
            {
                if ((delayWord & 0x80000000u) != 0)
                {
                    int randomMin = (int)(delayWord & 0xFFFF);
                    int randomRange = (int)((delayWord >> 16) & 0x7FFF);
                    int randomMax = randomMin + randomRange - 1;
                    if (randomMax < randomMin) randomMax = randomMin;
                    list.Add(new PayloadAction(PayloadActionKind.RandomDelay, offset, 8, [], MinMilliseconds: randomMin, MaxMilliseconds: randomMax));
                }
                else
                {
                    list.Add(new PayloadAction(PayloadActionKind.FixedDelay, offset, 8, [], Milliseconds: (int)delayWord));
                }
            }
        }
        return list;
    }

    private static PayloadSlot? FirstNonEmptySlot(IReadOnlyList<PayloadSlot> slots)
    {
        for (int i = 0; i < slots.Count; i++)
        {
            if (slots[i].Actions.Count > 0)
            {
                return slots[i];
            }
        }
        return null;
    }

    private static List<byte[]> EncodeNativeRecords(IEnumerable<PayloadAction> actions)
    {
        var records = new List<byte[]>();
        byte[]? pendingInput = null;

        foreach (var action in actions)
        {
            if (action.Kind == PayloadActionKind.FixedDelay)
            {
                int delay = action.Milliseconds ?? 0;
                if (delay < 0)
                {
                    throw new PayloadCodecException("HS75T native vendor payload delays cannot be negative.");
                }

                FlushPendingInput(records, ref pendingInput, delay);
                continue;
            }

            if (action.Kind == PayloadActionKind.RandomDelay)
            {
                int min = action.MinMilliseconds ?? 0;
                int max = action.MaxMilliseconds ?? 0;
                int range = Math.Min(Math.Max(0, max - min + 1), 0x7FFF);
                uint delayWord = 0x80000000u | (uint)(min & 0xFFFF) | ((uint)range << 16);
                FlushPendingInput(records, ref pendingInput, delayWord);
                continue;
            }

            byte[]? inputEvent = action.Kind switch
            {
                PayloadActionKind.Tap => BuildNativeInputEvent(action.KeyCode.GetValueOrDefault(), 0xB0),
                PayloadActionKind.KeyDown => BuildNativeInputEvent(action.KeyCode.GetValueOrDefault(), 0xB0),
                PayloadActionKind.KeyUp => BuildNativeInputEvent(action.KeyCode.GetValueOrDefault(), 0x30),
                PayloadActionKind.MouseButtonDown => BuildNativeInputEvent(MapMouseButtonMask(action.MouseButton.GetValueOrDefault()), 0x90),
                PayloadActionKind.MouseButtonUp => BuildNativeInputEvent(MapMouseButtonMask(action.MouseButton.GetValueOrDefault()), 0x10),
                _ => null
            };

            if (inputEvent is null)
            {
                if (action.Kind is PayloadActionKind.MouseMove or PayloadActionKind.MouseWheel)
                {
                    throw new PayloadCodecException("HS75T stock onboard payloads support mouse clicks only, not movement or wheel.");
                }

                if (action.Kind != PayloadActionKind.UnknownRaw)
                {
                    continue;
                }

                throw new PayloadCodecException("HS75T native save cannot write unknown raw rows.");
            }

            FlushPendingInput(records, ref pendingInput, 0);
            pendingInput = inputEvent;

            if (action.Kind == PayloadActionKind.Tap)
            {
                FlushPendingInput(records, ref pendingInput, 10);
                pendingInput = BuildNativeInputEvent(action.KeyCode.GetValueOrDefault(), 0x30);
            }
        }

        FlushPendingInput(records, ref pendingInput, 0);
        return records;
    }

    private static byte[] BuildNativeInputEvent(int code, byte opcode)
    {
        if (code < 0 || code > 0xFF)
        {
            throw new PayloadCodecException("HS75T native payload key/button code must fit in one byte.");
        }

        return new[] { (byte)0, (byte)0, (byte)code, opcode };
    }

    private static void FlushPendingInput(List<byte[]> records, ref byte[]? pendingInput, int delayAfter)
    {
        uint delayWord = (uint)Math.Max(0, delayAfter);
        if (pendingInput is null)
        {
            if (delayAfter > 0)
            {
                records.Add(BuildNativeRecord(0x00, 0x50, delayWord));
            }
            return;
        }

        records.Add(BuildNativeRecord(pendingInput[2], pendingInput[3], delayWord));
        pendingInput = null;
    }

    // Overload for random delays where the full 32-bit word is pre-built (bit31 = random flag).
    private static void FlushPendingInput(List<byte[]> records, ref byte[]? pendingInput, uint rawDelayWord)
    {
        if (pendingInput is null)
        {
            records.Add(BuildNativeRecord(0x00, 0x50, rawDelayWord));
            return;
        }

        records.Add(BuildNativeRecord(pendingInput[2], pendingInput[3], rawDelayWord));
        pendingInput = null;
    }

    private static byte[] BuildNativeRecord(byte code, byte direction, uint delayWord)
    {
        var record = new byte[8];
        record[2] = code;
        record[3] = direction;
        record[4] = (byte)(delayWord & 0xFF);
        record[5] = (byte)((delayWord >> 8) & 0xFF);
        record[6] = (byte)((delayWord >> 16) & 0xFF);
        record[7] = (byte)((delayWord >> 24) & 0xFF);
        return record;
    }

    private static List<byte[]> PackNativePayloadPackets(IReadOnlyList<byte[]> records, byte triggerKeyHidCode, int playTimes)
    {
        var packets = new List<byte[]>();

        var header = new byte[NativePacketSize];
        header[0] = 0x90;
        header[1] = (byte)Math.Clamp(playTimes, 0, 255);
        header[4] = 0x94;
        header[5] = 0x06;
        packets.Add(header);

        for (int i = 0; i < NativePayloadPaddingPackets; i++)
        {
            packets.Add(new byte[NativePacketSize]);
        }

        int recordIndex = 0;
        var firstEventPacket = new byte[NativePacketSize];
        // v2.2.3 FIX: Official driver puts (records.Count + 1) at [16] and 0x00 at [17].
        // The +1 accounts for the header block at [16-23] being part of the record chain.
        // Our tool was putting triggerKeyHidCode and playTimes here, which corrupted
        // the firmware's macro record parser (e.g., F3=0x3C=60 → firmware reads 60 records).
        firstEventPacket[16] = (byte)(records.Count + 1);
        firstEventPacket[17] = 0x00;
        int offset = 24;
        while (recordIndex < records.Count && offset + 8 <= NativePacketSize)
        {
            Array.Copy(records[recordIndex], 0, firstEventPacket, offset, 8);
            recordIndex++;
            offset += 8;
        }
        packets.Add(firstEventPacket);

        while (recordIndex < records.Count)
        {
            var packet = new byte[NativePacketSize];
            offset = 0;
            while (recordIndex < records.Count && offset + 8 <= NativePacketSize)
            {
                Array.Copy(records[recordIndex], 0, packet, offset, 8);
                recordIndex++;
                offset += 8;
            }
            packets.Add(packet);
        }

        packets.Add(BuildNativeTerminatorPacket());
        return packets;
    }

    public static byte[] BuildNativeTerminatorPacket()
    {
        var packet = new byte[NativePacketSize];
        packet[NativePacketSize - 2] = 0xAA;
        packet[NativePacketSize - 1] = 0x55;
        return packet;
    }

    private static int UnmapMouseButtonMask(byte mask)
    {
        return mask switch
        {
            0x01 => 1, 
            0x02 => 2, 
            0x04 => 3, 
            _ => 1
        };
    }

    private static byte MapMouseButtonMask(int button)
    {
        return button switch
        {
            1 => 0x01,
            2 => 0x02,
            3 => 0x04,
            _ => throw new PayloadCodecException("HS75T stock onboard payloads only support left, right, and middle mouse buttons.")
        };
    }
}

