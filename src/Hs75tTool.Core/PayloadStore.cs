using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text.Json;

namespace Hs75tTool.Core;

public class PayloadStoreData
{
    public int Index { get; set; }
    public byte[] RawBytes { get; set; } = [];
}

public static class PayloadStore
{
    private static readonly string FilePath = Path.Combine(
        Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),
        "Hs75tTool",
        "payloads.json");

    public static List<PayloadStoreData> Load()
    {
        try
        {
            if (!File.Exists(FilePath)) return new List<PayloadStoreData>();
            var json = File.ReadAllText(FilePath);
            return JsonSerializer.Deserialize<List<PayloadStoreData>>(json) ?? new List<PayloadStoreData>();
        }
        catch
        {
            return new List<PayloadStoreData>();
        }
    }

    public static void Save(IEnumerable<PayloadSlot> slots)
    {
        try
        {
            Directory.CreateDirectory(Path.GetDirectoryName(FilePath)!);
            var data = slots.Select(s => new PayloadStoreData
            {
                Index = s.Index,
                RawBytes = s.RawBytes
            }).ToList();
            var json = JsonSerializer.Serialize(data, new JsonSerializerOptions { WriteIndented = true });
            File.WriteAllText(FilePath, json);
        }
        catch
        {
            // Ignore save errors
        }
    }
}
