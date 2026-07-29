using System.Text.Json;
using System.Text.Json.Serialization;

namespace Hs75tTool.Core;

public sealed class PayloadPreset
{
    public string Id { get; set; } = Guid.NewGuid().ToString("N");

    public string Name { get; set; } = "Untitled";

    public DateTimeOffset CreatedAt { get; set; } = DateTimeOffset.UtcNow;

    public DateTimeOffset UpdatedAt { get; set; } = DateTimeOffset.UtcNow;

    public List<PayloadDocumentAction> Actions { get; set; } = [];

    public static PayloadPreset FromActions(string name, IEnumerable<PayloadAction> actions)
    {
        var now = DateTimeOffset.UtcNow;
        return new PayloadPreset
        {
            Name = string.IsNullOrWhiteSpace(name) ? "Untitled" : name.Trim(),
            CreatedAt = now,
            UpdatedAt = now,
            Actions = actions.Select(PayloadDocumentAction.FromPayloadAction).ToList()
        };
    }

    public IReadOnlyList<PayloadAction> ToPayloadActions()
    {
        return Actions.SelectMany(action => action.ToPayloadActions()).ToArray();
    }
}

public static class PayloadPresetStore
{
    private static readonly JsonSerializerOptions JsonOptions = new()
    {
        WriteIndented = true,
        PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
        DefaultIgnoreCondition = JsonIgnoreCondition.WhenWritingNull,
        ReadCommentHandling = JsonCommentHandling.Skip,
        AllowTrailingCommas = true
    };

    private static readonly string FilePath = Path.Combine(
        Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData),
        "Hs75tTool",
        "presets.json");

    public static string PresetsPath => FilePath;

    public static List<PayloadPreset> Load()
    {
        try
        {
            if (!File.Exists(FilePath))
            {
                return [];
            }

            var json = File.ReadAllText(FilePath);
            return JsonSerializer.Deserialize<List<PayloadPreset>>(json, JsonOptions) ?? [];
        }
        catch
        {
            return [];
        }
    }

    public static void Save(IEnumerable<PayloadPreset> presets)
    {
        Directory.CreateDirectory(Path.GetDirectoryName(FilePath)!);
        var ordered = presets
            .Where(preset => !string.IsNullOrWhiteSpace(preset.Name))
            .OrderBy(preset => preset.Name, StringComparer.OrdinalIgnoreCase)
            .ToList();
        var json = JsonSerializer.Serialize(ordered, JsonOptions);
        File.WriteAllText(FilePath, json);
    }
}
