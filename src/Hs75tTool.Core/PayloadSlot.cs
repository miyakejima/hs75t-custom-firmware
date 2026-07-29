using System.Collections.ObjectModel;

namespace Hs75tTool.Core;

public sealed class PayloadSlot
{
    public PayloadSlot(int index, IEnumerable<byte>? rawBytes = null)
    {
        Index = index;
        RawBytes = rawBytes?.ToArray() ?? [];
        ReloadActions();
    }

    public int Index { get; }

    public string Name => $"M{Index + 1}";

    public byte[] RawBytes { get; private set; }

    public ObservableCollection<PayloadAction> Actions { get; } = [];

    public bool IsDirty { get; set; }

    public int ByteCount => RawBytes.Length;

    public string RawHex => PayloadCodec.BytesToHex(RawBytes);

    public void SetRawBytes(IEnumerable<byte> bytes, bool dirty)
    {
        RawBytes = bytes.ToArray();
        IsDirty = dirty;
        ReloadActions();
    }

    public void SetActions(IEnumerable<PayloadAction> actions, bool dirty)
    {
        Actions.Clear();
        foreach (var action in actions)
        {
            Actions.Add(action);
        }

        RawBytes = PayloadCodec.Encode(Actions);
        IsDirty = dirty;
    }

    public void RebuildRawFromActions(bool dirty)
    {
        RawBytes = PayloadCodec.Encode(Actions);
        IsDirty = dirty;
    }

    public PayloadSlot Clone()
    {
        return new PayloadSlot(Index, RawBytes) { IsDirty = IsDirty };
    }

    private void ReloadActions()
    {
        Actions.Clear();
        foreach (var action in PayloadCodec.Decode(RawBytes))
        {
            Actions.Add(action);
        }
    }
}
