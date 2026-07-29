using System;
using System.Collections.Generic;
using System.Linq;

namespace Hs75tTool.Core;

public static class Hs75tPayloadEncoder
{
    public static byte[] Encode(IReadOnlyList<PayloadAction> actions)
    {
        var entries = new List<byte[]>();
        int i = 0;

        long initialDelay = 0;
        bool initialIsRandom = false;
        int initialRandomMin = 0;
        int initialRandomMax = 0;

        while (i < actions.Count && actions[i].IsDelay)
        {
            var act = actions[i];
            if (act.Kind == PayloadActionKind.RandomDelay)
            {
                initialIsRandom = true;
                initialRandomMin += act.MinMilliseconds ?? 0;
                initialRandomMax += act.MaxMilliseconds ?? 0;
            }
            else
            {
                int ms = act.Milliseconds ?? 0;
                initialRandomMin += ms;
                initialRandomMax += ms;
                initialDelay += ms;
            }
            i++;
        }

        if (initialIsRandom)
        {
            int initialRange = Math.Min(Math.Max(0, initialRandomMax - initialRandomMin + 1), 0x7FFF);
            uint delayWord = 0x80000000u | (uint)(initialRandomMin & 0xFFFF) | ((uint)initialRange << 16);
            entries.Add(BuildEntry(0, 0, 0x50, delayWord));
        }
        else if (initialDelay > 0)
        {
            uint delayWord = (uint)Math.Min(0xFFFFFFFFu, initialDelay);
            entries.Add(BuildEntry(0, 0, 0x50, delayWord));
        }

        while (i < actions.Count)
        {
            var action = actions[i];
            if (action.IsDelay)
            {
                long delayVal = 0;
                bool isRandom = false;
                int randomMin = 0;
                int randomMax = 0;

                while (i < actions.Count && actions[i].IsDelay)
                {
                    var act = actions[i];
                    if (act.Kind == PayloadActionKind.RandomDelay)
                    {
                        isRandom = true;
                        randomMin += act.MinMilliseconds ?? 0;
                        randomMax += act.MaxMilliseconds ?? 0;
                    }
                    else
                    {
                        int ms = act.Milliseconds ?? 0;
                        randomMin += ms;
                        randomMax += ms;
                        delayVal += ms;
                    }
                    i++;
                }

                if (isRandom)
                {
                    int range = Math.Min(Math.Max(0, randomMax - randomMin + 1), 0x7FFF);
                    uint delayWord = 0x80000000u | (uint)(randomMin & 0xFFFF) | ((uint)range << 16);
                    entries.Add(BuildEntry(0, 0, 0x50, delayWord));
                }
                else
                {
                    uint delayWord = (uint)Math.Min(0xFFFFFFFFu, delayVal);
                    entries.Add(BuildEntry(0, 0, 0x50, delayWord));
                }
                continue;
            }

            byte b2 = 0;
            byte b3 = 0;

            if (action.Kind == PayloadActionKind.KeyDown)
            {
                b2 = (byte)action.KeyCode.GetValueOrDefault();
                b3 = 0xB0;
            }
            else if (action.Kind == PayloadActionKind.KeyUp)
            {
                b2 = (byte)action.KeyCode.GetValueOrDefault();
                b3 = 0x30;
            }
            else if (action.Kind == PayloadActionKind.MouseButtonDown)
            {
                b2 = MapMouseButtonMask(action.MouseButton.GetValueOrDefault());
                b3 = 0x90;
            }
            else if (action.Kind == PayloadActionKind.MouseButtonUp)
            {
                b2 = MapMouseButtonMask(action.MouseButton.GetValueOrDefault());
                b3 = 0x10;
            }
            else
            {
                i++;
                continue;
            }

            i++;

            long trailingDelay = 0;
            bool trailingIsRandom = false;
            int trailingRandomMin = 0;
            int trailingRandomMax = 0;

            while (i < actions.Count && actions[i].IsDelay)
            {
                var act = actions[i];
                if (act.Kind == PayloadActionKind.RandomDelay)
                {
                    trailingIsRandom = true;
                    trailingRandomMin += act.MinMilliseconds ?? 0;
                    trailingRandomMax += act.MaxMilliseconds ?? 0;
                }
                else
                {
                    int ms = act.Milliseconds ?? 0;
                    trailingRandomMin += ms;
                    trailingRandomMax += ms;
                    trailingDelay += ms;
                }
                i++;
            }

            if (trailingIsRandom)
            {
                int trailingRange = Math.Min(Math.Max(0, trailingRandomMax - trailingRandomMin + 1), 0x7FFF);
                uint delayWord = 0x80000000u | (uint)(trailingRandomMin & 0xFFFF) | ((uint)trailingRange << 16);
                entries.Add(BuildEntry(0, b2, b3, delayWord));
            }
            else
            {
                uint trailingDelayWord = (uint)Math.Min(0xFFFFFFFFu, trailingDelay);
                entries.Add(BuildEntry(0, b2, b3, trailingDelayWord));
            }
        }

        var result = new byte[entries.Count * 8];
        for (int entryIdx = 0; entryIdx < entries.Count; entryIdx++)
        {
            Array.Copy(entries[entryIdx], 0, result, entryIdx * 8, 8);
        }
        return result;
    }

    public static IReadOnlyList<string> Validate(IEnumerable<PayloadAction> actions)
    {
        var list = new List<string>();
        foreach (var action in actions)
        {
            if (action.Kind == PayloadActionKind.MouseMove)
                list.Add("Mouse movement is not supported by HS75T onboard payload engine.");
            
            if (action.Kind == PayloadActionKind.MouseWheel)
                list.Add("Mouse scroll/wheel is not supported by HS75T onboard payload engine.");
            
            if (action.Kind == PayloadActionKind.MouseButtonDown || action.Kind == PayloadActionKind.MouseButtonUp)
            {
                if (action.MouseButton > 3)
                    list.Add("HS75T onboard payload engine only supports Left, Right, and Middle mouse buttons.");
            }
            if (action.Kind == PayloadActionKind.RandomDelay)
            {
                int min = action.MinMilliseconds ?? 0;
                int max = action.MaxMilliseconds ?? 0;
                if (min < 0 || max < 0)
                    list.Add("HS75T random delay bounds must not be negative.");
                if (max < min)
                    list.Add("HS75T random delay maximum must be greater than or equal to minimum.");
                if (min > 32767)
                    list.Add("HS75T random delay minimum must not exceed 32767 ms.");
                // Range is stored as (max - min + 1) in 15 bits; max value = 32767
                if (max - min + 1 > 32767)
                    list.Add("HS75T random delay range (max − min) must not exceed 32766 ms.");
            }
            if (action.Kind == PayloadActionKind.FixedDelay)
            {
                int ms = action.Milliseconds ?? 0;
                if (ms < 0)
                    list.Add($"HS75T fixed delay must not be negative.");
            }
        }
        return list;
    }

    private static byte MapMouseButtonMask(int button)
    {
        return button switch
        {
            1 => 0x01,
            2 => 0x02,
            3 => 0x04,
            _ => 0x01
        };
    }

    private static byte[] BuildEntry(byte b1, byte b2, byte b3, uint delayWord)
    {
        var entry = new byte[8];
        entry[0] = 0x00;
        entry[1] = b1;
        entry[2] = b2;
        entry[3] = b3;
        
        entry[4] = (byte)(delayWord & 0xFF);
        entry[5] = (byte)((delayWord >> 8) & 0xFF);
        entry[6] = (byte)((delayWord >> 16) & 0xFF);
        entry[7] = (byte)((delayWord >> 24) & 0xFF);

        return entry;
    }
}
