using System.Text.Json;
using System.Text.Json.Serialization;

namespace Hs75tTool.Core;

public sealed class PayloadDocument
{
    private static readonly JsonSerializerOptions JsonOptions = new()
    {
        WriteIndented = true,
        PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
        DefaultIgnoreCondition = JsonIgnoreCondition.WhenWritingNull,
        ReadCommentHandling = JsonCommentHandling.Skip,
        AllowTrailingCommas = true
    };

    public string Format { get; set; } = "Hs75tToolPayload";

    public int Version { get; set; } = 1;

    public string Name { get; set; } = "Untitled payload";

    public string Description { get; set; } = string.Empty;

    public List<string> Capabilities { get; set; } =
    [
        "keyDown/keyUp events",
        "tap events",
        "fixedDelay in milliseconds",
        "randomDelay with minMs/maxMs",
        "mouseButtonDown/mouseButtonUp",
        "mouseClick expanded to button down + fixedDelay + button up",
        "mouseMove relative dx/dy split into safe -127..127 chunks",
        "mouseWheel vertical wheel and horizontal pan",
        "repeat mode expands actions when saved to onboard memory",
        "overlapping held keys by ordering down/up events"
    ];

    public PayloadPlaybackSettings Playback { get; set; } = new();

    public List<PayloadDocumentAction> Actions { get; set; } = [];

    public static PayloadDocument FromActions(string name, string description, IEnumerable<PayloadAction> actions)
    {
        return new PayloadDocument
        {
            Name = string.IsNullOrWhiteSpace(name) ? "Hs75t payload" : name,
            Description = description,
            Playback = new PayloadPlaybackSettings(),
            Actions = actions.Select(PayloadDocumentAction.FromPayloadAction).ToList()
        };
    }

    public IReadOnlyList<PayloadAction> ToPayloadActions()
    {
        if (!string.Equals(Format, "Hs75tToolPayload", StringComparison.OrdinalIgnoreCase))
        {
            throw new PayloadCodecException($"Unsupported payload file format: {Format}");
        }

        if (Version != 1)
        {
            throw new PayloadCodecException($"Unsupported payload file version: {Version}");
        }

        return Actions.SelectMany(action => action.ToPayloadActions()).ToArray();
    }

    public string ToJson()
    {
        return JsonSerializer.Serialize(this, JsonOptions);
    }

    public static PayloadDocument FromJson(string json)
    {
        var document = JsonSerializer.Deserialize<PayloadDocument>(json, JsonOptions);
        if (document is null)
        {
            throw new PayloadCodecException("Payload JSON is empty or invalid.");
        }

        return document;
    }
}
