using System.IO;
using System.Text.Json;

namespace Hs75tTool.Core;

public static class BindingStore
{
    private static readonly string FilePath = Path.Combine(
        Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),
        "Hs75tTool",
        "bindings.json");

    public static string BindingsPath => FilePath;

    public static List<SlotBinding> Load()
    {
        try
        {
            if (!File.Exists(FilePath)) return [];
            var json = File.ReadAllText(FilePath);
            return JsonSerializer.Deserialize<List<SlotBinding>>(json) ?? [];
        }
        catch
        {
            return [];
        }
    }

    public static void Save(IEnumerable<SlotBinding> bindings)
    {
        Directory.CreateDirectory(Path.GetDirectoryName(FilePath)!);
        var json = JsonSerializer.Serialize(bindings.ToList(), new JsonSerializerOptions { WriteIndented = true });
        File.WriteAllText(FilePath, json);
    }

    public static void SetBinding(List<SlotBinding> bindings, SlotBinding binding)
    {
        bindings.RemoveAll(b => b.SlotIndex == binding.SlotIndex || (b.Type == binding.Type && b.Code == binding.Code));
        bindings.Add(binding);
        Save(bindings);
    }

    public static void RemoveBinding(List<SlotBinding> bindings, int slotIndex)
    {
        bindings.RemoveAll(b => b.SlotIndex == slotIndex);
        Save(bindings);
    }
}
