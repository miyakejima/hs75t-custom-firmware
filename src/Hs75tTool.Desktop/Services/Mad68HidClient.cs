using HidSharp;
using Hs75tTool.Core;

namespace Hs75tTool.Desktop.Services;

public sealed class Mad68HidClient : IDisposable
{
    private const int VendorId = 0x373b;
    private const int ChunkSize = 0x1c;
    private static readonly int[] ProductIds = [0x1059, 0x105a, 0x105c, 0x1058];
    private static readonly int[] ReportIdsToProbe = [0, 1, 8];
    private readonly SemaphoreSlim transferLock = new(1, 1);
    private HidStream? stream;
    private HidDevice? device;

    public string DeviceName { get; private set; } = "Not connected";

    public int ProductId => device?.ProductID ?? 0;

    public int ReportId { get; private set; }

    public async Task ConnectAsync(CancellationToken cancellationToken = default)
    {
        DisposeStream();
        var candidates = DeviceList.Local.GetHidDevices(VendorId)
            .Where(candidate => ProductIds.Contains(candidate.ProductID))
            .OrderBy(candidate => candidate.ProductID)
            .ToArray();

        Exception? lastError = null;
        foreach (var candidate in candidates)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (!candidate.TryOpen(out var candidateStream))
            {
                continue;
            }

            stream = candidateStream;
            device = candidate;
            stream.ReadTimeout = 2500;
            stream.WriteTimeout = 2500;
            DeviceName = candidate.GetProductName() ?? "Hs75t";

            foreach (var reportId in ReportIdsToProbe)
            {
                try
                {
                    ReportId = reportId;
                    await TransferAsync(PayloadCountReport(), cancellationToken).ConfigureAwait(false);
                    return;
                }
                catch (Exception ex)
                {
                    lastError = ex;
                }
            }

            DisposeStream();
        }

        throw new InvalidOperationException("No Hs75t HID payload interface responded.", lastError);
    }

    public async Task<IReadOnlyList<PayloadSlot>> ReadPayloadsAsync(CancellationToken cancellationToken = default)
    {
        var countResponse = await TransferAsync(PayloadCountReport(), cancellationToken).ConfigureAwait(false);
        var count = countResponse[1];
        var sizeResponse = await TransferAsync(PayloadSizeReport(), cancellationToken).ConfigureAwait(false);
        var size = ReadUInt16BigEndian(sizeResponse, 1);
        var bytes = new List<byte>();

        for (var offset = 0; offset < size; offset += ChunkSize)
        {
            var length = Math.Min(ChunkSize, size - offset);
            var response = await TransferAsync(PayloadGetReport(offset, length), cancellationToken).ConfigureAwait(false);
            for (var i = 0; i < length; i++)
            {
                bytes.Add(response[4 + i]);
            }

            if (bytes.Count(value => value == 0) >= count)
            {
                break;
            }
        }

        return PayloadBuffer.DecodeSlots(bytes, count);
    }

    public async Task WritePayloadsAsync(IReadOnlyList<PayloadSlot> slots, CancellationToken cancellationToken = default)
    {
        var bytes = PayloadBuffer.EncodeSlots(slots);
        for (var offset = 0; offset < bytes.Length; offset += ChunkSize)
        {
            var chunk = bytes.Skip(offset).Take(ChunkSize).ToArray();
            await TransferAsync(PayloadSetReport(offset, chunk), cancellationToken).ConfigureAwait(false);
        }
    }

    public void Disconnect()
    {
        DisposeStream();
    }

    public void Dispose()
    {
        DisposeStream();
        transferLock.Dispose();
    }

    private async Task<byte[]> TransferAsync(byte[] commandData, CancellationToken cancellationToken)
    {
        if (stream is null || device is null)
        {
            throw new InvalidOperationException("Device is not connected.");
        }

        await transferLock.WaitAsync(cancellationToken).ConfigureAwait(false);
        try
        {
            var outputLength = device.GetMaxOutputReportLength();
            if (outputLength < 32)
            {
                outputLength = ReportId == 0 ? 32 : 33;
            }

            var output = new byte[outputLength];
            var outputOffset = output.Length > 32 || ReportId != 0 ? 1 : 0;
            if (outputOffset == 1)
            {
                output[0] = (byte)ReportId;
            }

            Array.Copy(commandData, 0, output, outputOffset, Math.Min(commandData.Length, output.Length - outputOffset));
            await Task.Run(() => stream.Write(output), cancellationToken).ConfigureAwait(false);

            var input = new byte[Math.Max(device.GetMaxInputReportLength(), 32)];
            var expectedCommand = commandData[0];
            var deadline = DateTimeOffset.UtcNow.AddMilliseconds(stream.ReadTimeout);
            while (DateTimeOffset.UtcNow < deadline)
            {
                cancellationToken.ThrowIfCancellationRequested();
                var read = await Task.Run(() => stream.Read(input), cancellationToken).ConfigureAwait(false);
                if (read <= 0)
                {
                    continue;
                }

                var payloadOffset = input[0] == expectedCommand ? 0 : input[0] == ReportId ? 1 : 0;
                if (payloadOffset < read && input[payloadOffset] == expectedCommand)
                {
                    var payload = new byte[32];
                    Array.Copy(input, payloadOffset, payload, 0, Math.Min(payload.Length, read - payloadOffset));
                    return payload;
                }
            }

            throw new TimeoutException($"Timed out waiting for report 0x{expectedCommand:x2}.");
        }
        finally
        {
            transferLock.Release();
        }
    }

    private void DisposeStream()
    {
        stream?.Dispose();
        stream = null;
        device = null;
        DeviceName = "Not connected";
    }

    private static byte[] PayloadCountReport() => NewReport(0x0c);

    private static byte[] PayloadSizeReport() => NewReport(0x0d);

    private static byte[] PayloadGetReport(int offset, int size)
    {
        var report = NewReport(0x0e);
        WriteUInt16BigEndian(report, 1, offset);
        report[3] = (byte)size;
        return report;
    }

    private static byte[] PayloadSetReport(int offset, IReadOnlyList<byte> bytes)
    {
        var report = NewReport(0x0f);
        WriteUInt16BigEndian(report, 1, offset);
        report[3] = (byte)bytes.Count;
        for (var i = 0; i < bytes.Count; i++)
        {
            report[4 + i] = bytes[i];
        }

        return report;
    }

    private static byte[] NewReport(byte command)
    {
        var report = new byte[32];
        report[0] = command;
        return report;
    }

    private static int ReadUInt16BigEndian(IReadOnlyList<byte> bytes, int offset) => (bytes[offset] << 8) | bytes[offset + 1];

    private static void WriteUInt16BigEndian(IList<byte> bytes, int offset, int value)
    {
        bytes[offset] = (byte)((value >> 8) & 0xff);
        bytes[offset + 1] = (byte)(value & 0xff);
    }
}
