using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Threading;
using System.Threading.Tasks;
using Microsoft.Win32.SafeHandles;
using HidSharp;

namespace Hs75tTool.Desktop.Services;

public sealed class Hs75tHidClient : IDisposable
{
    private const int VendorId = 0x05ac;
    private const int ProductId = 0x0256;
    private const int PacketSize = 64;
    private const int ReportSize = 65; // 1 byte Report ID + 64 bytes payload
    private const int NativeTopLayerPacketCount = 9;
    private const uint IoctlHidGetFeature = 0x000B0192;
    
    private readonly SemaphoreSlim transferLock = new(1, 1);
    private SafeFileHandle? handle;

    public string DeviceName { get; private set; } = "Not connected";

    public bool IsConnected => handle != null && !handle.IsInvalid;

    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Auto)]
    private static extern SafeFileHandle CreateFile(
        string lpFileName,
        uint dwDesiredAccess,
        uint dwShareMode,
        IntPtr lpSecurityAttributes,
        uint dwCreationDisposition,
        uint dwFlagsAndAttributes,
        IntPtr hTemplateFile);

    [DllImport("hid.dll", SetLastError = true)]
    private static extern bool HidD_SetFeature(
        SafeFileHandle HidDeviceObject,
        byte[] ReportBuffer,
        int ReportBufferLength);

    [DllImport("hid.dll", SetLastError = true)]
    private static extern bool HidD_GetFeature(
        SafeFileHandle HidDeviceObject,
        byte[] ReportBuffer,
        int ReportBufferLength);

    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool DeviceIoControl(
        SafeFileHandle hDevice,
        uint dwIoControlCode,
        byte[] lpInBuffer,
        int nInBufferSize,
        byte[] lpOutBuffer,
        int nOutBufferSize,
        out int lpBytesReturned,
        IntPtr lpOverlapped);

    public async Task ConnectAsync(CancellationToken cancellationToken = default)
    {
        await Task.Run(() =>
        {
            Disconnect();

            // Find the candidate keyboard interface that exposes a Feature Report of size 65
            var candidates = DeviceList.Local.GetHidDevices(VendorId)
                .Where(candidate => candidate.ProductID == ProductId && candidate.GetMaxFeatureReportLength() == ReportSize)
                .ToArray();

            foreach (var candidate in candidates)
            {
                cancellationToken.ThrowIfCancellationRequested();

                // Open with DesiredAccess = 0 to bypass Windows OS keyboard/mouse exclusive locks
                var devHandle = CreateFile(
                    candidate.DevicePath,
                    0, // 0 desired access for metadata/feature query
                    3, // FILE_SHARE_READ | FILE_SHARE_WRITE
                    IntPtr.Zero,
                    3, // OPEN_EXISTING
                    0x40000000, // FILE_FLAG_OVERLAPPED
                    IntPtr.Zero);

                if (devHandle.IsInvalid)
                {
                    continue;
                }

                handle = devHandle;
                DeviceName = candidate.GetProductName() ?? "HELLO GANSS HS75T";
                return;
            }

            throw new InvalidOperationException("Ganss HS75T keyboard not found or could not be opened.");
        }, cancellationToken).ConfigureAwait(false);
    }

    public void Disconnect()
    {
        handle?.Close();
        handle?.Dispose();
        handle = null;
        DeviceName = "Not connected";
    }

    public async Task WriteFlashSectorAsync(uint address, byte[] data, CancellationToken cancellationToken = default)
    {
        if (handle == null || handle.IsInvalid)
        {
            throw new InvalidOperationException("Device is not connected.");
        }

        // Pad to a multiple of PacketSize (64 bytes)
        int paddedLen = ((data.Length + PacketSize - 1) / PacketSize) * PacketSize;
        var paddedData = new byte[paddedLen];
        Array.Copy(data, 0, paddedData, 0, data.Length);
        
        for (int idx = data.Length; idx < paddedLen; idx++)
        {
            paddedData[idx] = 0xFF;
        }

        await transferLock.WaitAsync(cancellationToken).ConfigureAwait(false);
        try
        {
            for (int offset = 0; offset < paddedLen; offset += PacketSize)
            {
                cancellationToken.ThrowIfCancellationRequested();
                uint targetAddress = address + (uint)offset;

                // 1. Send Start Program command packet for 1 packet (Count = 1)
                var startCmd = new byte[PacketSize];
                startCmd[0] = 0x04;
                startCmd[1] = 0x02;
                startCmd[2] = 0x00; // Options
                startCmd[3] = 0x01; // 1 packet
                
                startCmd[4] = (byte)(targetAddress & 0xFF);
                startCmd[5] = (byte)((targetAddress >> 8) & 0xFF);
                startCmd[6] = (byte)((targetAddress >> 16) & 0xFF);
                startCmd[7] = (byte)((targetAddress >> 24) & 0xFF);

                var startReport = new byte[ReportSize];
                startReport[0] = 0x00; // Report ID
                Array.Copy(startCmd, 0, startReport, 1, PacketSize);

                bool ok = await Task.Run(() => HidD_SetFeature(handle, startReport, ReportSize), cancellationToken).ConfigureAwait(false);
                if (!ok)
                {
                    throw new InvalidOperationException($"Write setup failed at address 0x{targetAddress:X4} (Win32 Error: {Marshal.GetLastWin32Error()})");
                }
                await Task.Delay(10, cancellationToken).ConfigureAwait(false);

                // 2. Write the 64-byte payload packet
                var chunk = new byte[PacketSize];
                Array.Copy(paddedData, offset, chunk, 0, PacketSize);
                
                var payloadReport = new byte[ReportSize];
                payloadReport[0] = 0x00; // Report ID
                Array.Copy(chunk, 0, payloadReport, 1, PacketSize);

                ok = await Task.Run(() => HidD_SetFeature(handle, payloadReport, ReportSize), cancellationToken).ConfigureAwait(false);
                if (!ok)
                {
                    throw new InvalidOperationException($"Write payload failed at address 0x{targetAddress:X4} (Win32 Error: {Marshal.GetLastWin32Error()})");
                }
                
                // Allow write staging to complete on physical Flash
                await Task.Delay(15, cancellationToken).ConfigureAwait(false);
            }
        }
        finally
        {
            transferLock.Release();
        }
    }

    /// <summary>
    /// Writes all macro slot payloads to the keyboard as a single combined blob.
    ///
    /// Protocol history (v2.2.8–v2.2.12):
    ///   v2.2.8:  One 04 19, one 04 15 [totalPkts], concatenated payloads, one 04 02 → M1 worked, M2 empty.
    ///   v2.2.9:  One 04 19, multiple 04 15 (one per slot) → second 04 15 rejected with ACK 0xFF.
    ///   v2.2.11: Separate 04 19 per slot → ordinal reset: M2 overwrites M1 at ordinal 0.
    ///   v2.2.12: Back to single session. ONE 04 19 → ONE 04 15 [totalPkts] → ALL data → ONE 04 02.
    ///            The firmware assigns ordinals based on 8-packet boundaries within the blob.
    ///
    /// CRITICAL: Do NOT delay between 04 19 and 04 15 — the firmware has a tight timing window.
    /// The 30ms delay goes AFTER 04 15, before the data send.
    /// </summary>
    public async Task WriteAllNativePayloadsAsync(
        byte[] combinedPayload,
        int totalPacketCount,
        CancellationToken cancellationToken = default)
    {
        if (handle == null || handle.IsInvalid)
        {
            throw new InvalidOperationException("Device is not connected.");
        }

        if (totalPacketCount <= 0 || combinedPayload.Length != totalPacketCount * PacketSize)
        {
            throw new ArgumentException("HS75T combined payload length does not match total packet count.");
        }

        await transferLock.WaitAsync(cancellationToken).ConfigureAwait(false);
        try
        {
            // 04 19 — init the write session (resets ordinal counter).
            // No delay between 04 19 and 04 15 (firmware timing requirement).
            await SendCommandUnlockedAsync(BuildCommand(0x04, 0x19), requireAck: true, cancellationToken).ConfigureAwait(false);

            // 04 15 [N] — tell firmware how many total packets are coming.
            var programCommand = BuildCommand(0x04, 0x15);
            programCommand[8] = (byte)Math.Min(totalPacketCount, 255);
            await SendCommandUnlockedAsync(programCommand, requireAck: true, cancellationToken).ConfigureAwait(false);
            await Task.Delay(30, cancellationToken).ConfigureAwait(false); // delay AFTER 04 15, before data

            // Send ALL slot data packets in sequence.
            await SendPayloadUnlockedAsync(combinedPayload, totalPacketCount, cancellationToken).ConfigureAwait(false);
            await Task.Delay(30, cancellationToken).ConfigureAwait(false);

            // 04 02 — commit. Firmware stores all ordinals from the blob.
            await SendCommandUnlockedAsync(BuildCommand(0x04, 0x02), requireAck: true, cancellationToken).ConfigureAwait(false);
        }
        finally
        {
            transferLock.Release();
        }
    }

    public async Task WriteNativeTopLayerBindingsAsync(byte[] payload, CancellationToken cancellationToken = default)
    {
        if (handle == null || handle.IsInvalid)
        {
            throw new InvalidOperationException("Device is not connected.");
        }

        if (payload.Length != NativeTopLayerPacketCount * PacketSize)
        {
            throw new ArgumentException("HS75T top-layer binding payload must be exactly 9 packets.", nameof(payload));
        }

        await transferLock.WaitAsync(cancellationToken).ConfigureAwait(false);
        try
        {
            await SendCommandUnlockedAsync(BuildCommand(0x04, 0x18), requireAck: true, cancellationToken).ConfigureAwait(false);

            var keyCommand = BuildCommand(0x04, 0x11);
            keyCommand[8] = NativeTopLayerPacketCount;
            await SendCommandUnlockedAsync(keyCommand, requireAck: true, cancellationToken).ConfigureAwait(false);

            await SendPayloadUnlockedAsync(payload, NativeTopLayerPacketCount, cancellationToken).ConfigureAwait(false);

            await SendCommandUnlockedAsync(BuildCommand(0x04, 0x02), requireAck: true, cancellationToken).ConfigureAwait(false);
            await SendCommandUnlockedAsync(BuildCommand(0x04, 0xF0), requireAck: true, cancellationToken).ConfigureAwait(false);
            await SendCommandUnlockedAsync(BuildCommand(0x04, 0x18), requireAck: true, cancellationToken).ConfigureAwait(false);

            var doneCommand = BuildCommand(0x04, 0x27);
            doneCommand[8] = NativeTopLayerPacketCount;
            await SendCommandUnlockedAsync(doneCommand, requireAck: true, cancellationToken).ConfigureAwait(false);

            await SendPayloadUnlockedAsync(BuildNativeFlushPayload(), NativeTopLayerPacketCount, cancellationToken).ConfigureAwait(false);

            await SendCommandUnlockedAsync(BuildCommand(0x04, 0x02), requireAck: true, cancellationToken).ConfigureAwait(false);
            await SendCommandUnlockedAsync(BuildCommand(0x04, 0xF0), requireAck: true, cancellationToken).ConfigureAwait(false);
        }
        finally
        {
            transferLock.Release();
        }
    }

    public async Task<byte[]> ReadFlashSectorAsync(uint address, int length, CancellationToken cancellationToken = default)
    {
        if (handle == null || handle.IsInvalid)
        {
            throw new InvalidOperationException("Device is not connected.");
        }

        int paddedLen = ((length + PacketSize - 1) / PacketSize) * PacketSize;
        var result = new byte[paddedLen];

        await transferLock.WaitAsync(cancellationToken).ConfigureAwait(false);
        try
        {
            for (int offset = 0; offset < paddedLen; offset += PacketSize)
            {
                cancellationToken.ThrowIfCancellationRequested();
                uint targetAddress = address + (uint)offset;

                // 1. Send Read Request command packet (Command 0x03)
                var readCmd = new byte[PacketSize];
                readCmd[0] = 0x03;
                readCmd[1] = 0x00; // Options
                readCmd[2] = 0x01; // 1 packet
                
                readCmd[4] = (byte)(targetAddress & 0xFF);
                readCmd[5] = (byte)((targetAddress >> 8) & 0xFF);
                readCmd[6] = (byte)((targetAddress >> 16) & 0xFF);
                readCmd[7] = (byte)((targetAddress >> 24) & 0xFF);

                var readReport = new byte[ReportSize];
                readReport[0] = 0x00; // Report ID
                Array.Copy(readCmd, 0, readReport, 1, PacketSize);

                bool ok = await Task.Run(() => HidD_SetFeature(handle, readReport, ReportSize), cancellationToken).ConfigureAwait(false);
                if (!ok)
                {
                    throw new InvalidOperationException($"Read command failed at address 0x{targetAddress:X4} (Win32 Error: {Marshal.GetLastWin32Error()})");
                }
                await Task.Delay(5, cancellationToken).ConfigureAwait(false);

                // 2. Read back exactly one 64-byte response packet via GetFeature
                var respReport = new byte[ReportSize];
                respReport[0] = 0x00; // Report ID

                ok = await Task.Run(() => HidD_GetFeature(handle, respReport, ReportSize), cancellationToken).ConfigureAwait(false);
                if (!ok)
                {
                    throw new InvalidOperationException($"Read response failed at address 0x{targetAddress:X4} (Win32 Error: {Marshal.GetLastWin32Error()})");
                }

                Array.Copy(respReport, 1, result, offset, PacketSize);
            }

            var trimmedResult = new byte[length];
            Array.Copy(result, 0, trimmedResult, 0, length);
            return trimmedResult;
        }
        finally
        {
            transferLock.Release();
        }
    }

    public void Dispose()
    {
        Disconnect();
        transferLock.Dispose();
    }

    private static byte[] BuildCommand(byte byte0, byte byte1)
    {
        var payload = new byte[PacketSize];
        payload[0] = byte0;
        payload[1] = byte1;
        return payload;
    }

    private async Task SendCommandUnlockedAsync(byte[] payload, bool requireAck, CancellationToken cancellationToken)
    {
        if (payload.Length != PacketSize)
        {
            throw new ArgumentException("HS75T command payload must be 64 bytes.", nameof(payload));
        }

        await SendFeatureReportUnlockedAsync(payload, cancellationToken).ConfigureAwait(false);
        if (!requireAck)
        {
            return;
        }

        byte ack = 0;
        for (int attempt = 0; attempt < 50; attempt++)
        {
            await Task.Delay(2, cancellationToken).ConfigureAwait(false);
            ack = await ReadAckUnlockedAsync(payload, cancellationToken).ConfigureAwait(false);
            if (ack == 0x01)
            {
                return;
            }
        }

        throw new InvalidOperationException($"HS75T command {payload[0]:X2} {payload[1]:X2} returned ACK 0x{ack:X2}.");
    }

    private async Task SendPayloadUnlockedAsync(byte[] payload, int packetCount, CancellationToken cancellationToken)
    {
        for (int packet = 0; packet < packetCount; packet++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var chunk = new byte[PacketSize];
            Array.Copy(payload, packet * PacketSize, chunk, 0, PacketSize);
            await SendFeatureReportUnlockedAsync(chunk, cancellationToken).ConfigureAwait(false);
            await Task.Delay(2, cancellationToken).ConfigureAwait(false);
        }
    }

    private async Task SendFeatureReportUnlockedAsync(byte[] payload, CancellationToken cancellationToken)
    {
        var report = new byte[ReportSize];
        report[0] = 0x00;
        Array.Copy(payload, 0, report, 1, PacketSize);

        bool ok = await Task.Run(() => HidD_SetFeature(handle!, report, ReportSize), cancellationToken).ConfigureAwait(false);
        if (!ok)
        {
            throw new InvalidOperationException($"HS75T SetFeature failed (Win32 Error: {Marshal.GetLastWin32Error()}).");
        }
    }

    private async Task<byte> ReadAckUnlockedAsync(byte[] originalPayload, CancellationToken cancellationToken)
    {
        var report = new byte[ReportSize];
        report[0] = 0x00;
        Array.Copy(originalPayload, 0, report, 1, PacketSize);

        bool ok = await Task.Run(() =>
            DeviceIoControl(handle!, IoctlHidGetFeature, report, ReportSize, report, ReportSize, out _, IntPtr.Zero), cancellationToken).ConfigureAwait(false);
        if (!ok)
        {
            ok = await Task.Run(() => HidD_GetFeature(handle!, report, ReportSize), cancellationToken).ConfigureAwait(false);
            if (!ok)
            {
                throw new InvalidOperationException($"HS75T ACK read failed (Win32 Error: {Marshal.GetLastWin32Error()}).");
            }
        }

        return report[4];
    }

    private static byte[] BuildNativeFlushPayload()
    {
        var payload = new byte[NativeTopLayerPacketCount * PacketSize];
        payload[payload.Length - 2] = 0xAA;
        payload[payload.Length - 1] = 0x55;
        return payload;
    }
}
