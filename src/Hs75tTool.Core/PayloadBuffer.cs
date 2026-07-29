namespace Hs75tTool.Core;

public static class PayloadBuffer
{
    public static byte[] EncodeSlots(IReadOnlyList<PayloadSlot> slots)
    {
        var bytes = new List<byte>();
        foreach (var slot in slots)
        {
            if (slot.RawBytes.Length > 0)
            {
                bytes.AddRange(slot.RawBytes);
            }

            bytes.Add(0);
        }

        return [.. bytes];
    }

    public static IReadOnlyList<PayloadSlot> DecodeSlots(IEnumerable<byte> bytes, int count)
    {
        var slots = new List<PayloadSlot>();
        var current = new List<byte>();
        foreach (var value in bytes)
        {
            if (value == 0)
            {
                slots.Add(new PayloadSlot(slots.Count, current));
                current.Clear();
                if (slots.Count >= count)
                {
                    break;
                }
            }
            else
            {
                current.Add(value);
            }
        }

        while (slots.Count < count)
        {
            slots.Add(new PayloadSlot(slots.Count));
        }

        return slots;
    }
}
