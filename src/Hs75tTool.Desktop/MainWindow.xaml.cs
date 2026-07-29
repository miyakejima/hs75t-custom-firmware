using System.Collections.ObjectModel;
using System.Diagnostics;
using System.IO;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Documents;
using Hs75tTool.Core;
using Hs75tTool.Desktop.Services;
using Microsoft.Win32;
using GongSolutions.Wpf.DragDrop;

namespace Hs75tTool.Desktop;

public partial class MainWindow : Window, IDropTarget
{
    private readonly Mad68HidClient hidClient = new();
    private readonly Hs75tHidClient hs75tHidClient = new();
    private byte[]? hs75tLayer0 = null;
    private bool IsHs75tMode => DeviceModelList?.SelectedItem is ComboBoxItem item && item.Tag?.ToString() == "HS75T";
    private readonly KeyboardRecorder recorder = new();
    private readonly MouseRecorder mouseRecorder = new();
    private readonly ObservableCollection<SlotRow> slotRows = [];
    private readonly ObservableCollection<PresetRow> presetRows = [];
    private readonly ObservableCollection<ActionRow> actionRows = [];
    private readonly ObservableCollection<FlowBlock> flowBlocks = [];
    private IReadOnlyList<PayloadSlot> originalSlots = [];
    private List<PayloadSlot> slots = [];
    private List<SlotBinding> slotBindings = [];
    private List<PayloadPreset> presets = [];
    private InputCapture? activeCapture;
    private int bindingCaptureSlotIndex = -1;
    private HotkeyCaptureTarget? hotkeyCaptureTarget;
    private Stopwatch recordingClock = new();
    private TimeSpan lastRecordedInputAt;
    private bool hasRecordedInput;
    private List<PayloadAction>? clipboardActions;
    private ProcessPriorityClass? previousPriorityClass;
    private int startRecordingHotkey = 66; // F9
    private int stopRecordingHotkey = 67; // F10
    private int emergencyReleaseHotkey = 69; // F12
    private const int MaxWritableRepeatCount = 20;

    public MainWindow()
    {
        InitializeComponent();
        TrySetWindowIcon();
        recorder.KeyRecorded += Recorder_KeyRecorded;
        recorder.KeyObserved += Recorder_KeyObserved;
        mouseRecorder.MouseRecorded += MouseRecorder_MouseRecorded;
        mouseRecorder.ShouldIgnorePoint = IsPointInsideThisWindow;
        mouseRecorder.ShouldIgnoreButtonAtPoint = IsPointInsideRecordingCard;
        recorder.StartMonitoring();
        SlotList.ItemsSource = slotRows;
        PresetList.ItemsSource = presetRows;
        FlowTimeline.ItemsSource = flowBlocks;
        slotBindings = BindingStore.Load();
        LoadPresets();
        LoadEmptySlots(16);
        UpdateHotkeyLabels();
        Loaded += MainWindow_Loaded;
        SetRecordingUiState(false);
    }

    private async void MainWindow_Loaded(object sender, RoutedEventArgs e)
    {
        try
        {
            SetStatus("Connecting automatically...");
            if (IsHs75tMode)
            {
                await hs75tHidClient.ConnectAsync();
                SetStatus($"Connected: {hs75tHidClient.DeviceName}");
            }
            else
            {
                await hidClient.ConnectAsync();
                SetStatus($"Connected: {hidClient.DeviceName} PID=0x{hidClient.ProductId:x4} reportId={hidClient.ReportId}");
            }
            await ReadPayloadsAsync();
        }
        catch (Exception ex)
        {
            SetStatus("Auto-connect failed: " + ex.Message + ". You can try connecting manually.");
        }
    }

    private async void DeviceModelList_SelectionChanged(object sender, SelectionChangedEventArgs e)
    {
        if (!IsLoaded) return;
        
        // Disconnect both clients
        try
        {
            hidClient.Disconnect();
            hs75tHidClient.Disconnect();
        }
        catch { }

        // Clear local slots
        LoadEmptySlots(16);
        originalSlots = [];
        RefreshSlotRows();
        RefreshActionRows();

        try
        {
            SetStatus($"Switching model connection...");
            if (IsHs75tMode)
            {
                await hs75tHidClient.ConnectAsync();
                SetStatus($"Connected: {hs75tHidClient.DeviceName}");
            }
            else
            {
                await hidClient.ConnectAsync();
                SetStatus($"Connected: {hidClient.DeviceName} PID=0x{hidClient.ProductId:x4} reportId={hidClient.ReportId}");
            }
            await ReadPayloadsAsync();
        }
        catch (Exception ex)
        {
            SetStatus("Connect failed: " + ex.Message + ". Try connecting manually.");
        }
    }

    private PayloadSlot? SelectedSlot => SlotList.SelectedIndex >= 0 && SlotList.SelectedIndex < slots.Count ? slots[SlotList.SelectedIndex] : null;

    private PayloadPreset? SelectedPreset => PresetList.SelectedItem is PresetRow row ? row.Preset : null;

    private void TrySetWindowIcon()
    {
        try
        {
            var iconPath = Path.Combine(AppContext.BaseDirectory, "app.ico");
            if (File.Exists(iconPath))
            {
                var icon = new BitmapImage(new Uri(iconPath, UriKind.Absolute));
                Icon = icon;
                TitleIcon.Source = icon;
            }
        }
        catch
        {
            // A missing or invalid icon must not prevent the window from opening.
        }
    }

    private ActionRow? SelectedAction
    {
        get
        {
            if (FlowTimeline.SelectedItem is FlowBlock block &&
                block.SourceIndex >= 0 && block.SourceIndex < actionRows.Count)
            {
                return actionRows[block.SourceIndex];
            }
            return null;
        }
    }

    private void Minimize_Click(object sender, RoutedEventArgs e)
    {
        WindowState = WindowState.Minimized;
    }

    private void MaximizeRestore_Click(object sender, RoutedEventArgs e)
    {
        WindowState = WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized;
    }

    private void Close_Click(object sender, RoutedEventArgs e)
    {
        Close();
    }

    private bool IsRecordingActive => recorder.IsRecording || mouseRecorder.IsRecording || recordingClock.IsRunning;

    private async void Connect_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Connect"))
        {
            return;
        }

        try
        {
            SetStatus("Connecting...");
            if (IsHs75tMode)
            {
                await hs75tHidClient.ConnectAsync();
                SetStatus($"Connected: {hs75tHidClient.DeviceName}");
            }
            else
            {
                await hidClient.ConnectAsync();
                SetStatus($"Connected: {hidClient.DeviceName} PID=0x{hidClient.ProductId:x4} reportId={hidClient.ReportId}");
            }
            await ReadPayloadsAsync();
        }
        catch (Exception ex)
        {
            SetStatus("Connect failed: " + ex.Message);
        }
    }

    private async void Read_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Read payloads"))
        {
            return;
        }

        await ReadPayloadsAsync();
    }

    private async void Save_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Save"))
        {
            return;
        }

        try
        {
            CommitActionRows();
            var selectedIndex = SlotList.SelectedIndex;
            var requestedPlayback = GetPlaybackSettings();
            if (!TryBuildSlotsForSave(out var slotsToWrite, out var modeError))
            {
                SetStatus("Save blocked: " + modeError);
                MessageBox.Show(this, modeError, "Playback mode not writable", MessageBoxButton.OK, MessageBoxImage.Warning);
                return;
            }

            var slotForSafety = selectedIndex >= 0 && selectedIndex < slotsToWrite.Count ? slotsToWrite[selectedIndex] : SelectedSlot;
            var blockers = GetBlockingSafetyMessages(slotForSafety).ToArray();
            if (blockers.Length > 0)
            {
                var message = "Save blocked because this payload can leave the keyboard in an unsafe state:" + Environment.NewLine + Environment.NewLine + string.Join(Environment.NewLine, blockers);
                SetStatus("Save blocked: unsafe payload. Fix validation warnings first.");
                MessageBox.Show(this, message, "Unsafe payload blocked", MessageBoxButton.OK, MessageBoxImage.Warning);
                return;
            }

            var writtenSlot = selectedIndex >= 0 && selectedIndex < slotsToWrite.Count ? slotsToWrite[selectedIndex] : SelectedSlot;
            SetStatus($"Writing full payload buffer. {writtenSlot?.Name ?? "Selected slot"} has {writtenSlot?.ByteCount ?? 0} bytes...");
            
            if (IsHs75tMode)
            {
                // Apply the UI-selected playback mode to the binding for the currently selected slot BEFORE encoding.
                if (selectedIndex >= 0 && selectedIndex < slotsToWrite.Count)
                {
                    var targetSlotIndex = slotsToWrite[selectedIndex].Index;
                    var existingBinding = slotBindings.FirstOrDefault(b => b.SlotIndex == targetSlotIndex);
                    if (existingBinding != null)
                    {
                        existingBinding.PlaybackMode = requestedPlayback.Mode; // "once", "repeat", or "loop" (=stop)
                        existingBinding.RepeatCount = requestedPlayback.RepeatCount;
                        BindingStore.Save(slotBindings);
                    }
                }

                var slotOrdinalMap = new Dictionary<int, int>();
                var slotPayloads = new List<(byte[] Payload, int PacketCount)>();

                foreach (var slot in slotsToWrite.Where(slot => slot.Actions.Count > 0).OrderBy(slot => slot.Index))
                {
                    int ordinal = slotOrdinalMap.Count;
                    slotOrdinalMap[slot.Index] = ordinal;

                    byte triggerKeyHidCode = 0x3F; // Default fallback to F6
                    int playTimes = 1;

                    var firstBinding = slotBindings.FirstOrDefault(b => b.SlotIndex == slot.Index);
                    if (firstBinding != null)
                    {
                        triggerKeyHidCode = (byte)firstBinding.Code;

                        if (firstBinding.PlaybackMode?.ToLowerInvariant() == "repeat")
                        {
                            // IMPORTANT: Do NOT change playTimes here. The Frida HID sniff of the
                            // official driver (2026-07-05) proved it sends ALL-ZERO payload for all
                            // modes - repeat count is controlled entirely by the binding table byte[+3].
                            // Setting playTimes != 1 in the 0x90 header corrupts the firmware's payload
                            // parser (repeat=2 causes '-' instead of 'a', stop=0 causes nothing at all).
                            // playTimes stays at 1 (set above).
                        }
                        else if (firstBinding.PlaybackMode?.ToLowerInvariant() == "loop" ||
                                 firstBinding.PlaybackMode?.ToLowerInvariant() == "stop" ||
                                 firstBinding.PlaybackMode?.ToLowerInvariant() == "whileheld")
                        {
                            // Same as above: binding table byte[+2]=0x02 controls stop/toggle mode.
                            // Payload playTimes stays at 1.
                        }
                    }

                    var slotPayload = Hs75tPayloadBuffer.EncodeNativeVendorPayload(slot, out var slotPacketCount, out var _, triggerKeyHidCode, playTimes);
                    slotPayloads.Add((slotPayload, slotPacketCount));
                }

                // Concatenate all slot payloads into one combined blob and send in
                // a single 04 19 → 04 15 → data → 04 02 session.
                // The firmware assigns ordinals based on the 8-packet boundaries within the blob:
                // first 8 packets = ordinal 0, next 8 = ordinal 1, etc.
                if (slotPayloads.Count > 0)
                {
                    int totalPacketCount = slotPayloads.Sum(s => s.PacketCount);
                    byte[] combinedPayload = new byte[totalPacketCount * 64];
                    int offset = 0;
                    foreach (var (payload, packetCount) in slotPayloads)
                    {
                        Buffer.BlockCopy(payload, 0, combinedPayload, offset, payload.Length);
                        offset += payload.Length;
                    }

                    await hs75tHidClient.WriteAllNativePayloadsAsync(combinedPayload, totalPacketCount);
                }

                var bindingsPayload = Hs75tKeyBindingEncoder.EncodeNativeTopLayerBindings(slotBindings, hs75tLayer0, slotOrdinalMap);
                await hs75tHidClient.WriteNativeTopLayerBindingsAsync(bindingsPayload);

                var modeLabel = requestedPlayback.Mode switch
                {
                    "repeat" => $"Repeat x{requestedPlayback.RepeatCount} (native hardware)",
                    "loop"   => "Stop when key again (toggle)",
                    _        => "Play once"
                };
                SetStatus($"Saved HS75T: {slotOrdinalMap.Count} payload(s), mode: {modeLabel}.");
            }
            else
            {
                await hidClient.WritePayloadsAsync(slotsToWrite);
            }

            PayloadStore.Save(slotsToWrite);

            slots = slotsToWrite.Select(slot => slot.Clone()).ToList();
            foreach (var slot in slots)
            {
                slot.IsDirty = false;
            }

            originalSlots = slots.Select(slot => slot.Clone()).ToArray();
            UpdateBindingDurations(slots);
            RefreshSlotRows(keepSelection: true);
            SlotList.SelectedIndex = Math.Clamp(selectedIndex, 0, Math.Max(slots.Count - 1, 0));
            // For non-HS75T repeat mode, reset the UI to "once" since the payload was physically expanded.
            if (!IsHs75tMode && requestedPlayback.Mode == "repeat")
            {
                ApplyPlaybackSettings(new PayloadPlaybackSettings { Mode = "once", RepeatCount = 1 });
            }
            RefreshActionRows();
            PlayCue(SoundCue.Save);
            if (!IsHs75tMode)
            {
                SetStatus(requestedPlayback.Mode == "repeat"
                    ? "Saved to keyboard. Repeat was written as expanded onboard rows and playback mode was reset to Run once."
                    : "Saved to keyboard. The app does not need to stay open for onboard playback.");
            }
            // HS75T status is set inside the IsHs75tMode branch above.
        }
        catch (Exception ex)
        {
            SetStatus("Save failed: " + ex.Message);
            PlayCue(SoundCue.Error);
        }
    }

    private void Restore_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Restore original"))
        {
            return;
        }

        if (originalSlots.Count == 0)
        {
            SetStatus("No original payload buffer loaded yet.");
            return;
        }

        slots = originalSlots.Select(slot => slot.Clone()).ToList();
        RefreshSlotRows();
        SlotList.SelectedIndex = 0;
        SetStatus("Restored last-read payload buffer locally. Press Save to write it back.");
    }

    private void Import_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Import"))
        {
            return;
        }

        if (SelectedSlot is null)
        {
            SetStatus("Select a payload slot first.");
            return;
        }

        var dialog = new OpenFileDialog
        {
            Title = "Import JSON",
            Filter = "JSON (*.mad68payload.json;*.json)|*.mad68payload.json;*.json|All files (*.*)|*.*",
            CheckFileExists = true
        };

        if (dialog.ShowDialog(this) != true)
        {
            return;
        }

        try
        {
            var document = PayloadDocument.FromJson(File.ReadAllText(dialog.FileName));
            var actions = document.ToPayloadActions();
            SelectedSlot.SetActions(actions, dirty: true);
            ApplyPlaybackSettings(document.Playback);
            RefreshActionRows();
            SlotList.Items.Refresh();
            var blockers = GetBlockingSafetyMessages(SelectedSlot).ToArray();
            SetStatus(blockers.Length == 0
                ? $"Imported '{document.Name}' into {SelectedSlot.Name}. Press Save to write it to the keyboard."
                : $"Imported '{document.Name}', but save is blocked until validation warnings are fixed.");
        }
        catch (Exception ex)
        {
            SetStatus("Import failed: " + ex.Message);
        }
    }

    private void Export_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Export"))
        {
            return;
        }

        if (SelectedSlot is null)
        {
            SetStatus("Select a payload slot first.");
            return;
        }

        CommitActionRows();
        var defaultName = $"{SelectedSlot.Name}_payload.mad68payload.json";
        var dialog = new SaveFileDialog
        {
            Title = "Export JSON",
            Filter = "JSON (*.mad68payload.json)|*.mad68payload.json|JSON (*.json)|*.json|All files (*.*)|*.*",
            FileName = defaultName,
            AddExtension = true,
            DefaultExt = ".mad68payload.json",
            OverwritePrompt = true
        };

        if (dialog.ShowDialog(this) != true)
        {
            return;
        }

        try
        {
            var document = PayloadDocument.FromActions(
                $"{SelectedSlot.Name} export",
                "Exported from yeah. Import this file into a selected slot, then save to keyboard.",
                SelectedSlot.Actions);
            document.Playback = GetPlaybackSettings();
            File.WriteAllText(dialog.FileName, document.ToJson());
            SetStatus($"Exported {SelectedSlot.Name} to {dialog.FileName}");
        }
        catch (Exception ex)
        {
            SetStatus("Export failed: " + ex.Message);
        }
    }

    private void SavePreset_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Save preset"))
        {
            return;
        }

        CommitActionRows();
        if (SelectedSlot is null)
        {
            SetStatus("Select a payload slot first.");
            return;
        }

        if (SelectedSlot.Actions.Count == 0)
        {
            SetStatus("Record or add at least one action before saving a preset.");
            return;
        }

        var blockers = GetBlockingSafetyMessages(SelectedSlot).ToArray();
        if (blockers.Length > 0)
        {
            SetStatus("Preset not saved: " + blockers[0]);
            PlayCue(SoundCue.Error);
            return;
        }

        var defaultName = SelectedPreset?.Name ?? $"{SelectedSlot.Name} preset";
        var name = AskPresetName(defaultName);
        if (name is null)
        {
            return;
        }

        try
        {
            var preset = PayloadPreset.FromActions(name, SelectedSlot.Actions);
            var existing = presets.FirstOrDefault(item => string.Equals(item.Name, name, StringComparison.OrdinalIgnoreCase));
            if (existing is not null)
            {
                preset.Id = existing.Id;
                preset.CreatedAt = existing.CreatedAt;
                presets.Remove(existing);
            }

            presets.Add(preset);
            PayloadPresetStore.Save(presets);
            RefreshPresetRows(preset.Id);
            SetStatus($"Saved preset '{preset.Name}'. Pick it later and use it on any slot.");
            PlayCue(SoundCue.Save);
        }
        catch (Exception ex)
        {
            SetStatus("Preset save failed: " + ex.Message);
            PlayCue(SoundCue.Error);
        }
    }

    private void UsePreset_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Use preset"))
        {
            return;
        }

        if (SelectedSlot is null)
        {
            SetStatus("Select a payload slot first.");
            return;
        }

        if (SelectedPreset is null)
        {
            SetStatus("Select a saved preset first.");
            return;
        }

        try
        {
            var actions = SelectedPreset.ToPayloadActions().Select(action => action.CloneForEdit()).ToArray();
            var warnings = PayloadCodec.Validate(actions).Concat(AnalyzeActions(actions).Warnings).Distinct().ToArray();
            if (warnings.Length > 0)
            {
                SetStatus("Preset not applied: " + warnings[0]);
                PlayCue(SoundCue.Error);
                return;
            }

            SelectedSlot.SetActions(actions, dirty: true);
            RefreshActionRows();
            RefreshSlotRows(keepSelection: true);
            SetStatus($"Applied preset '{SelectedPreset.Name}' to {SelectedSlot.Name}. Press Save to write it to the keyboard.");
        }
        catch (Exception ex)
        {
            SetStatus("Preset apply failed: " + ex.Message);
            PlayCue(SoundCue.Error);
        }
    }

    private void DeletePreset_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Delete preset"))
        {
            return;
        }

        if (SelectedPreset is null)
        {
            SetStatus("Select a saved preset first.");
            return;
        }

        var name = SelectedPreset.Name;
        presets.RemoveAll(preset => preset.Id == SelectedPreset.Id);
        PayloadPresetStore.Save(presets);
        RefreshPresetRows();
        SetStatus($"Deleted preset '{name}'.");
    }

    private void PresetList_SelectionChanged(object sender, SelectionChangedEventArgs e)
    {
        UpdatePresetUiState();
    }

    private string? AskPresetName(string defaultName)
    {
        var input = new TextBox
        {
            Text = defaultName,
            MinWidth = 340,
            Height = 36,
            Margin = new Thickness(0, 8, 0, 16),
            Padding = new Thickness(10, 4, 10, 4),
            Foreground = Brushes.White,
            Background = new SolidColorBrush(Color.FromRgb(36, 41, 50)),
            BorderBrush = new SolidColorBrush(Color.FromRgb(59, 67, 80))
        };

        string? result = null;
        var dialog = new Window
        {
            Owner = this,
            Title = "Save Current",
            WindowStartupLocation = WindowStartupLocation.CenterOwner,
            ResizeMode = ResizeMode.NoResize,
            SizeToContent = SizeToContent.WidthAndHeight,
            Background = new SolidColorBrush(Color.FromRgb(23, 26, 32)),
            Foreground = Brushes.White,
            WindowStyle = WindowStyle.ToolWindow,
            Content = new Border
            {
                Padding = new Thickness(18),
                BorderBrush = new SolidColorBrush(Color.FromRgb(48, 55, 66)),
                BorderThickness = new Thickness(1),
                Child = new StackPanel
                {
                    Children =
                    {
                        new TextBlock
                        {
                            Text = "Name this saved payload",
                            FontWeight = FontWeights.SemiBold,
                            FontSize = 15,
                            Foreground = Brushes.White
                        },
                        new TextBlock
                        {
                            Text = "It stays in the local library until you apply it to a slot.",
                            Foreground = new SolidColorBrush(Color.FromRgb(154, 165, 180)),
                            Margin = new Thickness(0, 6, 0, 0)
                        },
                        input
                    }
                }
            }
        };

        var buttons = new StackPanel
        {
            Orientation = Orientation.Horizontal,
            HorizontalAlignment = HorizontalAlignment.Right
        };
        var cancel = DialogButton("Cancel", secondary: true);
        var save = DialogButton("Save", secondary: false);
        cancel.Click += (_, _) => dialog.DialogResult = false;
        save.Click += (_, _) =>
        {
            var name = input.Text.Trim();
            if (string.IsNullOrWhiteSpace(name))
            {
                input.BorderBrush = new SolidColorBrush(Color.FromRgb(232, 72, 63));
                return;
            }

            result = name;
            dialog.DialogResult = true;
        };
        buttons.Children.Add(cancel);
        buttons.Children.Add(save);
        ((StackPanel)((Border)dialog.Content).Child).Children.Add(buttons);

        dialog.Loaded += (_, _) =>
        {
            input.Focus();
            input.SelectAll();
        };
        input.KeyDown += (_, e) =>
        {
            if (e.Key == Key.Enter)
            {
                save.RaiseEvent(new RoutedEventArgs(Button.ClickEvent));
                e.Handled = true;
            }
            else if (e.Key == Key.Escape)
            {
                dialog.DialogResult = false;
                e.Handled = true;
            }
        };

        return dialog.ShowDialog() == true ? result : null;
    }

    private static Button DialogButton(string text, bool secondary)
    {
        return new Button
        {
            Content = text,
            Width = 82,
            Height = 36,
            Margin = new Thickness(0, 0, 8, 0),
            Foreground = Brushes.White,
            Background = secondary
                ? new SolidColorBrush(Color.FromRgb(48, 54, 64))
                : new SolidColorBrush(Color.FromRgb(232, 72, 63)),
            BorderBrush = secondary
                ? new SolidColorBrush(Color.FromRgb(48, 54, 64))
                : new SolidColorBrush(Color.FromRgb(232, 72, 63)),
            FontWeight = FontWeights.SemiBold
        };
    }

    private void Record_Click(object sender, RoutedEventArgs e)
    {
        StartRecording();
    }

    private void Stop_Click(object sender, RoutedEventArgs e)
    {
        StopRecording();
    }

    private void CaptureStartHotkey_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Change start hotkey"))
        {
            return;
        }

        hotkeyCaptureTarget = HotkeyCaptureTarget.StartRecording;
        SetStatus("Press the key you want to use as Start Recording.");
    }

    private void CaptureStopHotkey_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Change stop hotkey"))
        {
            return;
        }

        hotkeyCaptureTarget = HotkeyCaptureTarget.StopRecording;
        SetStatus("Press the key you want to use as Stop Recording.");
    }

    private void CaptureEmergencyHotkey_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Change safe hotkey"))
        {
            return;
        }

        hotkeyCaptureTarget = HotkeyCaptureTarget.EmergencyRelease;
        SetStatus("Press the key you want to use as Safe/Emergency Release.");
    }

    private void CaptureRowKey_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Insert key tap"))
        {
            return;
        }

        if (SelectedSlot is null)
        {
            SetStatus("Select a payload slot first.");
            return;
        }

        hotkeyCaptureTarget = HotkeyCaptureTarget.RowKey;
        CaptureRowKeyButton.Content = "Press Key...";
        SetStatus("Press any key — a safe key down + short delay + key up tap will be inserted.");
    }

    private void RebindKey_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Rebind key")) return;
        if (SelectedAction is null) return;
        
        hotkeyCaptureTarget = HotkeyCaptureTarget.EditRowKey;
        RebindKeyButton.Content = "Press new key...";
        SetStatus("Press any key to replace the selected key.");
    }

    private void ToggleKeyState_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Toggle key state")) return;
        if (SelectedAction is null) return;

        var action = SelectedAction.Action;
        if (action.Kind is not (PayloadActionKind.KeyDown or PayloadActionKind.KeyUp)) return;

        var newKind = action.Kind == PayloadActionKind.KeyDown ? PayloadActionKind.KeyUp : PayloadActionKind.KeyDown;
        var newAction = action with { Kind = newKind };
        newAction = newAction with { Raw = PayloadCodec.EncodeAction(newAction) };

        actionRows[SelectedAction.Index] = new ActionRow(SelectedAction.Index, newAction);
        CommitActionRows();
        
        SelectedSummaryText.Text = $"{SelectedAction.Index + 1}. {newAction.DisplayName} {newAction.Detail}";
        SetStatus($"Toggled key state to {newAction.Kind}");
        RebuildFlowBlocks();
    }

    private void CaptureHoldKey_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Insert key hold"))
        {
            return;
        }

        if (SelectedSlot is null)
        {
            SetStatus("Select a slot first.");
            return;
        }

        hotkeyCaptureTarget = HotkeyCaptureTarget.RowHoldKey;
        CaptureRowKeyButton.Content = "Press Key...";
        SetStatus("Press any key — a key down + editable fixed delay + key up hold will be inserted.");
    }

    private void AddAction_Click(object sender, RoutedEventArgs e)
    {
        if (sender is Button button && button.ContextMenu is ContextMenu menu)
        {
            menu.PlacementTarget = button;
            menu.IsOpen = true;
        }
    }

    private void EmergencyRelease_Click(object sender, RoutedEventArgs e)
    {
        EmergencyReleaseKeys();
    }

    private void Clear_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Clear"))
        {
            return;
        }

        actionRows.Clear();
        CommitActionRows();
        SetStatus($"{SelectedSlot?.Name ?? "Payload"} cleared locally. Press Save to write it.");
    }

    private void MoveUp_Click(object sender, RoutedEventArgs e)
    {
        if (GuardNotRecording("Move row"))
        {
            MoveSelected(-1);
        }
    }

    private void MoveDown_Click(object sender, RoutedEventArgs e)
    {
        if (GuardNotRecording("Move row"))
        {
            MoveSelected(1);
        }
    }

    private void Duplicate_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Duplicate row"))
        {
            return;
        }

        if (SelectedAction is null)
        {
            return;
        }

        var index = SelectedAction.Index + 1;
        actionRows.Insert(index, new ActionRow(index, SelectedAction.Action.CloneForEdit()));
        ReindexActions();
        CommitActionRows();
        SetSelectedActionIndex(index);
    }

    private void Delete_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Delete row"))
        {
            return;
        }

        DeleteSelectedRows();
    }

    private void DeleteSelectedRows()
    {
        DeleteSelectedFlowBlocks();
    }

    private void InsertFixed_Click(object sender, RoutedEventArgs e)
    {
        if (GuardNotRecording("Insert fixed delay"))
        {
            InsertAction(NewFixedDelay(100), afterSelection: true);
        }
    }

    private void InsertRandom_Click(object sender, RoutedEventArgs e)
    {
        if (GuardNotRecording("Insert random delay"))
        {
            InsertAction(NewRandomDelay(ReadInt(RandomMinBox, 1000), ReadInt(RandomMaxBox, 8000)), afterSelection: true);
        }
    }

    private void InsertMouseClick_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Insert mouse click"))
        {
            return;
        }

        var button = ReadMouseButton();
        InsertActions(
        [
            NewMouseButton(button, down: true),
            NewFixedDelay(35),
            NewMouseButton(button, down: false)
        ], afterSelection: true);
    }

    private void InsertMouseMove_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Insert mouse move"))
        {
            return;
        }

        InsertActions(PayloadCodec.SplitMouseMove(ReadInt(MouseDxBox, 25), ReadInt(MouseDyBox, 0)), afterSelection: true);
    }

    private void InsertMouseWheel_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Insert mouse wheel"))
        {
            return;
        }

        InsertAction(NewMouseWheel(ReadInt(MouseWheelBox, -1), ReadInt(MousePanBox, 0)), afterSelection: true);
    }

    private void ApplyFixed_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Apply fixed delay"))
        {
            return;
        }

        ReplaceDelayOrInsert(NewFixedDelay(ReadInt(FixedDelayBox, 100)));
    }

    private void ApplyRandom_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Apply random delay"))
        {
            return;
        }

        ReplaceDelayOrInsert(NewRandomDelay(ReadInt(RandomMinBox, 1000), ReadInt(RandomMaxBox, 8000)));
    }

    private void ApplyGlobalRandom_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Apply global random"))
        {
            return;
        }

        var offsetMs = ReadInt(GlobalRandomMaxBox, 60);
        bool changed = false;

        for (int i = 0; i < actionRows.Count; i++)
        {
            var action = actionRows[i].Action;
            
            if (action.Kind == PayloadActionKind.FixedDelay || action.Kind == PayloadActionKind.RandomDelay)
            {
                var baseDelay = action.Kind == PayloadActionKind.FixedDelay 
                    ? (action.Milliseconds ?? 100) 
                    : (action.MinMilliseconds ?? 100);

                PayloadAction newAction;
                if (offsetMs <= 0)
                {
                    // Revert to fixed delay if offset is 0 or negative
                    newAction = NewFixedDelay(baseDelay);
                }
                else
                {
                    var maxDelay = baseDelay + offsetMs;
                    newAction = NewRandomDelay(baseDelay, maxDelay);
                }

                actionRows[i] = new ActionRow(i, newAction);
                changed = true;
            }
        }

        if (changed)
        {
            CommitActionRows();
        }
    }

    private void Convert_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Convert delay"))
        {
            return;
        }

        if (SelectedAction is null)
        {
            return;
        }

        var action = SelectedAction.Action;
        if (action.Kind == PayloadActionKind.FixedDelay)
        {
            ReplaceSelected(NewRandomDelay(action.Milliseconds ?? 0, action.Milliseconds ?? 0));
        }
        else if (action.Kind == PayloadActionKind.RandomDelay)
        {
            ReplaceSelected(NewFixedDelay(action.MinMilliseconds ?? 0));
        }
        else
        {
            SetStatus("Select a fixed or random delay row to convert.");
        }
    }

    private void ApplyMouseButton_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Apply mouse button"))
        {
            return;
        }

        if (SelectedAction is null)
        {
            InsertMouseClick_Click(sender, e);
            return;
        }

        if (SelectedAction.Action.Kind == PayloadActionKind.MouseButtonUp)
        {
            ReplaceSelected(NewMouseButton(ReadMouseButton(), down: false));
        }
        else
        {
            ReplaceSelected(NewMouseButton(ReadMouseButton(), down: true));
        }
    }

    private void ApplyMouseMotion_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Apply mouse motion"))
        {
            return;
        }

        if (SelectedAction?.Action.Kind == PayloadActionKind.MouseMove)
        {
            ReplaceSelected(NewMouseMove(ReadInt(MouseDxBox, 25), ReadInt(MouseDyBox, 0)));
        }
        else if (SelectedAction?.Action.Kind == PayloadActionKind.MouseWheel)
        {
            ReplaceSelected(NewMouseWheel(ReadInt(MouseWheelBox, -1), ReadInt(MousePanBox, 0)));
        }
        else
        {
            InsertMouseMove_Click(sender, e);
        }
    }

    private void ApplyRaw_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Apply raw hex"))
        {
            return;
        }

        if (SelectedSlot is null)
        {
            return;
        }

        try
        {
            SelectedSlot.SetRawBytes(PayloadCodec.ParseHex(RawHexBox.Text), dirty: true);
            RefreshActionRows();
            RefreshSlotRows(keepSelection: true);
            SetStatus($"Applied raw hex to {SelectedSlot.Name}. Press Save to write it.");
        }
        catch (Exception ex)
        {
            SetStatus("Raw hex error: " + ex.Message);
        }
    }

    private void SlotList_SelectionChanged(object sender, SelectionChangedEventArgs e) => RefreshActionRows();

    private void FlowTimeline_SelectionChanged(object sender, SelectionChangedEventArgs e)
    {
        UpdateSelectionEditorVisibility();

        if (FlowTimeline.SelectedItems.Count > 1)
        {
            SelectedSummaryText.Text = $"{FlowTimeline.SelectedItems.Count} blocks selected.";
            return;
        }

        if (SelectedAction is null)
        {
            SelectedSummaryText.Text = "No block selected.";
            return;
        }

        var action = SelectedAction.Action;
        SelectedSummaryText.Text = $"{SelectedAction.Index + 1}. {action.DisplayName} {action.Detail}";

        if (action.Kind == PayloadActionKind.FixedDelay)
        {
            FixedDelayBox.Text = (action.Milliseconds ?? 0).ToString();
        }
        else if (action.Kind == PayloadActionKind.RandomDelay)
        {
            RandomMinBox.Text = (action.MinMilliseconds ?? 0).ToString();
            RandomMaxBox.Text = (action.MaxMilliseconds ?? 0).ToString();
        }
        else if (action.Kind is PayloadActionKind.MouseButtonDown or PayloadActionKind.MouseButtonUp)
        {
            SelectMouseButton(action.MouseButton ?? 1);
        }
        else if (action.Kind == PayloadActionKind.MouseMove)
        {
            MouseDxBox.Text = (action.DeltaX ?? 0).ToString();
            MouseDyBox.Text = (action.DeltaY ?? 0).ToString();
        }
        else if (action.Kind == PayloadActionKind.MouseWheel)
        {
            MouseWheelBox.Text = (action.Wheel ?? 0).ToString();
            MousePanBox.Text = (action.Pan ?? 0).ToString();
        }
    }

    private void UpdateSelectionEditorVisibility()
    {
        SelectedRowCard.Visibility = (FlowTimeline.SelectedItems.Count == 0) ? System.Windows.Visibility.Collapsed : System.Windows.Visibility.Visible;
        EmptySelectionPanel.Visibility = System.Windows.Visibility.Collapsed;
        MultiSelectionPanel.Visibility = System.Windows.Visibility.Collapsed;
        KeyEditorPanel.Visibility = System.Windows.Visibility.Collapsed;
        DelayEditorPanel.Visibility = System.Windows.Visibility.Collapsed;
        MouseEditorPanel.Visibility = System.Windows.Visibility.Collapsed;

        if (FlowTimeline.SelectedItems.Count > 1)
        {
            MultiSelectionPanel.Visibility = System.Windows.Visibility.Visible;
            return;
        }

        if (SelectedAction is null)
        {
            EmptySelectionPanel.Visibility = System.Windows.Visibility.Visible;
            return;
        }

        switch (SelectedAction.Action.Kind)
        {
            case PayloadActionKind.KeyDown:
            case PayloadActionKind.KeyUp:
            case PayloadActionKind.Tap:
                KeyEditorPanel.Visibility = System.Windows.Visibility.Visible;
                break;
            case PayloadActionKind.FixedDelay:
            case PayloadActionKind.RandomDelay:
                DelayEditorPanel.Visibility = System.Windows.Visibility.Visible;
                break;
            case PayloadActionKind.MouseButtonDown:
            case PayloadActionKind.MouseButtonUp:
            case PayloadActionKind.MouseMove:
            case PayloadActionKind.MouseWheel:
                MouseEditorPanel.Visibility = System.Windows.Visibility.Visible;
                break;
            default:
                EmptySelectionPanel.Visibility = System.Windows.Visibility.Visible;
                break;
        }
    }
       private void FlowTimeline_PreviewKeyDown(object sender, KeyEventArgs e)
    {
        if (e.Key == Key.A && Keyboard.Modifiers.HasFlag(ModifierKeys.Control))
        {
            FlowTimeline.SelectAll();
            e.Handled = true;
            return;
        }

        if (e.Key == Key.Delete || e.Key == Key.Back)
        {
            if (!GuardNotRecording("Delete")) { e.Handled = true; return; }
            DeleteSelectedFlowBlocks();
            e.Handled = true;
            return;
        }

        if (e.Key == Key.C && Keyboard.Modifiers.HasFlag(ModifierKeys.Control))
        {
            CopySelectedBlocks();
            e.Handled = true;
            return;
        }

        if (e.Key == Key.V && Keyboard.Modifiers.HasFlag(ModifierKeys.Control))
        {
            PasteBlocks();
            e.Handled = true;
        }
    }

    private void DeleteSelectedFlowBlocks()
    {
        var selectedBlocks = FlowTimeline.SelectedItems.Cast<FlowBlock>()
            .OrderByDescending(b => b.SourceIndex)
            .ToArray();

        if (selectedBlocks.Length == 0) return;

        foreach (var block in selectedBlocks)
        {
            for (var j = block.SourceCount - 1; j >= 0; j--)
            {
                var idx = block.SourceIndex + j;
                if (idx < actionRows.Count) actionRows.RemoveAt(idx);
            }
        }

        ReindexActions();
        CommitActionRows();
        RebuildFlowBlocks();
    }

    private void CopySelectedBlocks()
    {
        var selectedBlocks = FlowTimeline.SelectedItems.Cast<FlowBlock>()
            .OrderBy(b => b.SourceIndex)
            .ToArray();

        if (selectedBlocks.Length == 0) return;

        clipboardActions = new List<PayloadAction>();
        foreach (var block in selectedBlocks)
        {
            for (var j = 0; j < block.SourceCount; j++)
            {
                var idx = block.SourceIndex + j;
                if (idx < actionRows.Count)
                    clipboardActions.Add(actionRows[idx].Action.CloneForEdit());
            }
        }

        SetStatus($"Copied {clipboardActions.Count} actions.");
    }

    private void PasteBlocks()
    {
        if (clipboardActions is null || clipboardActions.Count == 0) return;
        if (!GuardNotRecording("Paste")) return;

        InsertActions(clipboardActions.Select(a => a.CloneForEdit()), afterSelection: true);
        RebuildFlowBlocks();
        SetStatus($"Pasted {clipboardActions.Count} actions.");
    }

    private void FlowViewOption_Changed(object sender, RoutedEventArgs e)
    {
        if (!IsLoaded) return;

        StandardDelayDescription.Visibility = UseStandardDelaysBox.IsChecked == true
            ? System.Windows.Visibility.Visible : System.Windows.Visibility.Collapsed;

        RebuildFlowBlocks();
    }

    private void RebuildFlowBlocks()
    {
        var showKeyDownUp = ShowKeyDownUpBox.IsChecked == true;
        var useStandardDelays = UseStandardDelaysBox.IsChecked == true;
        var standardDelayMs = ReadInt(StandardDelayMsBox, 50);

        flowBlocks.Clear();
        foreach (var block in BuildFlowBlocks(showKeyDownUp, useStandardDelays, standardDelayMs))
        {
            flowBlocks.Add(block);
        }

        if (flowBlocks.Count > 0)
        {
            FlowTimeline.SelectedIndex = 0;
        }
    }

    private void SetSelectedActionIndex(int index)
    {
        if (index < 0 || index >= actionRows.Count)
        {
            FlowTimeline.SelectedIndex = -1;
            return;
        }

        var block = flowBlocks.FirstOrDefault(b => index >= b.SourceIndex && index < b.SourceIndex + b.SourceCount);
        if (block is not null)
        {
            FlowTimeline.SelectedItem = block;
            FlowTimeline.ScrollIntoView(block);
        }
    }



    protected override void OnClosed(EventArgs e)
    {
        recorder.Dispose();
        mouseRecorder.Dispose();
        hidClient.Dispose();
        hs75tHidClient.Dispose();
        activeCapture?.EndCapture();
        activeCapture?.Dispose();
        base.OnClosed(e);
    }

    private async Task ReadPayloadsAsync()
    {
        try
        {
            SetStatus("Reading onboard payload buffer...");
            if (IsHs75tMode)
            {
                hs75tLayer0 = null;
                var loadedPayloads = PayloadStore.Load();
                slots = Enumerable.Range(0, Hs75tPayloadBuffer.TotalSlots)
                    .Select(index => 
                    {
                        var stored = loadedPayloads.FirstOrDefault(p => p.Index == index);
                        return stored != null ? new PayloadSlot(index, stored.RawBytes) : new PayloadSlot(index);
                    })
                    .ToList();
                SetStatus($"HS75T readback unsupported; loaded {loadedPayloads.Count} macro(s) from local storage.");
            }
            else
            {
                slots = (await hidClient.ReadPayloadsAsync()).Select(slot => slot.Clone()).ToList();
            }

            originalSlots = slots.Select(slot => slot.Clone()).ToArray();
            UpdateBindingDurations(slots);
            RefreshSlotRows();
            SlotList.SelectedIndex = 0;
            SetStatus($"Read {slots.Count} payload slots.");
        }
        catch (Exception ex)
        {
            SetStatus("Read failed: " + ex.Message);
        }
    }

    private void Recorder_KeyObserved(object? sender, RecordedKeyEvent e)
    {
        // BeginInvoke (async) instead of Invoke (sync): the hook callback returns immediately
        // and the UI processes the hotkey check when idle. This removes synchronous UI-thread
        // coupling from every system-wide keypress while the tool is open.
        Dispatcher.BeginInvoke(() =>
        {
            if (!e.IsDown)
            {
                return;
            }

            if (hotkeyCaptureTarget is not null)
            {
                ApplyCapturedHotkey(e.HidKeyCode);
                return;
            }

            if (e.HidKeyCode == emergencyReleaseHotkey)
            {
                EmergencyReleaseKeys();
                return;
            }

            if (e.HidKeyCode == stopRecordingHotkey && recorder.IsRecording)
            {
                StopRecording();
                return;
            }

            if (e.HidKeyCode == startRecordingHotkey && !recorder.IsRecording)
            {
                StartRecording();
            }
        });
    }

    private void Recorder_KeyRecorded(object? sender, RecordedKeyEvent e)
    {
        Dispatcher.Invoke(() =>
        {
            if (SelectedSlot is null)
            {
                return;
            }

            AppendRecordedDelay();

            var kind = e.IsDown ? PayloadActionKind.KeyDown : PayloadActionKind.KeyUp;
            var action = new PayloadAction(kind, 0, 3, [], KeyCode: e.HidKeyCode);
            AppendRecordedAction(action with { Raw = PayloadCodec.EncodeAction(action) });
            CommitActionRows();
            SetSelectedActionIndex(actionRows.Count - 1);
            SetStatus($"Recording {SelectedSlot.Name}: {actionRows.Count} rows, {SelectedSlot.ByteCount} bytes.");
        });
    }

    private void MouseRecorder_MouseRecorded(object? sender, RecordedMouseEvent e)
    {
        Dispatcher.Invoke(() =>
        {
            if (SelectedSlot is null || !recordingClock.IsRunning)
            {
                return;
            }

            AppendRecordedDelay();
            switch (e.Kind)
            {
                case RecordedMouseEventKind.ButtonDown:
                    AppendRecordedAction(NewMouseButton(e.Button, down: true));
                    break;
                case RecordedMouseEventKind.ButtonUp:
                    AppendRecordedAction(NewMouseButton(e.Button, down: false));
                    break;
                case RecordedMouseEventKind.Move:
                    foreach (var action in PayloadCodec.SplitMouseMove(e.DeltaX, e.DeltaY))
                    {
                        AppendRecordedAction(action);
                    }
                    break;
                case RecordedMouseEventKind.Wheel:
                    AppendRecordedAction(NewMouseWheel(e.Wheel, e.Pan));
                    break;
            }

            CommitActionRows();
            SetSelectedActionIndex(actionRows.Count - 1);
            SetStatus($"Recording {SelectedSlot.Name}: {actionRows.Count} rows, {SelectedSlot.ByteCount} bytes.");
        });
    }

    private void StartRecording()
    {
        if (IsRecordingActive)
        {
            SetStatus("Already recording.");
            return;
        }

        if (SelectedSlot is null)
        {
            SetStatus("Select a payload slot first.");
            return;
        }

        if (AppendModeBox.IsChecked != true)
        {
            actionRows.Clear();
            CommitActionRows();
        }

        try
        {
            recorder.ResetState();
            mouseRecorder.ResetState();
            RaisePriorityForRecording();
            recordingClock = Stopwatch.StartNew();
            lastRecordedInputAt = TimeSpan.Zero;
            hasRecordedInput = false;
            recorder.Start();
            var recordMouseButtons = RecordMouseBox.IsChecked == true;
            var recordMouseMovement = RecordMouseMovementBox.IsChecked == true;
            if (recordMouseButtons || recordMouseMovement)
            {
                mouseRecorder.Start(recordMouseButtons, recordMouseMovement, ReadInt(MouseRecordScaleBox, 25), 2, ReadInt(MouseRecordFlushBox, 25));
            }

            SetRecordingUiState(true);
            PlayCue(SoundCue.RecordStart);
            SetStatus($"Recording global keyboard{(recordMouseButtons || recordMouseMovement ? "/mouse" : string.Empty)} events. Press {KeyCodeMap.NameFor(stopRecordingHotkey)} to stop or {KeyCodeMap.NameFor(emergencyReleaseHotkey)} for safe release.");
        }
        catch (Exception ex)
        {
            recorder.Stop();
            mouseRecorder.Stop();
            recordingClock.Stop();
            RestorePriorityAfterRecording();
            SetRecordingUiState(false);
            SetStatus("Record failed: " + ex.Message);
            PlayCue(SoundCue.Error);
        }
    }

    private void StopRecording()
    {
        recorder.Stop();
        mouseRecorder.Stop();
        recordingClock.Stop();
        RestorePriorityAfterRecording();
        SetRecordingUiState(false);
        PlayCue(SoundCue.RecordStop);
        SetStatus("Recording stopped.");
    }


    private void EmergencyReleaseKeys()
    {
        recorder.Stop();
        mouseRecorder.Stop();
        recordingClock.Stop();
        RestorePriorityAfterRecording();
        SetRecordingUiState(false);
        PlayCue(SoundCue.Emergency);
        var released = EmergencyKeyReleaser.ReleaseAllKnownKeys();
        SetStatus($"Emergency release sent {released} key-up events. If the keyboard firmware is still holding a key, unplug/replug may still be required.");
    }

    private void ApplyCapturedHotkey(int hidKeyCode)
    {
        var prevTarget = hotkeyCaptureTarget;
        if (prevTarget is HotkeyCaptureTarget.StartRecording or HotkeyCaptureTarget.StopRecording or HotkeyCaptureTarget.EmergencyRelease &&
            !CanAssignRecorderHotkey(prevTarget.Value, hidKeyCode, out var reason))
        {
            hotkeyCaptureTarget = null;
            CaptureRowKeyButton.Content = "Key Tap";
            UpdateHotkeyLabels();
            SetStatus(reason);
            MessageBox.Show(this, reason, "Reserved key", MessageBoxButton.OK, MessageBoxImage.Warning);
            return;
        }

        switch (hotkeyCaptureTarget)
        {
            case HotkeyCaptureTarget.StartRecording:
                startRecordingHotkey = hidKeyCode;
                break;
            case HotkeyCaptureTarget.StopRecording:
                stopRecordingHotkey = hidKeyCode;
                break;
            case HotkeyCaptureTarget.EmergencyRelease:
                emergencyReleaseHotkey = hidKeyCode;
                break;
            case HotkeyCaptureTarget.RowKey:
                var insertIndex = SelectedAction is not null ? SelectedAction.Index + 1 : actionRows.Count;
                var downAction = new PayloadAction(PayloadActionKind.KeyDown, 0, 3, [], KeyCode: hidKeyCode);
                var delayAction = NewFixedDelay(PayloadCodec.ImportedTapHoldMs);
                var upAction   = new PayloadAction(PayloadActionKind.KeyUp,   0, 3, [], KeyCode: hidKeyCode);
                actionRows.Insert(insertIndex,     new ActionRow(insertIndex,     downAction with { Raw = PayloadCodec.EncodeAction(downAction) }));
                actionRows.Insert(insertIndex + 1, new ActionRow(insertIndex + 1, delayAction));
                actionRows.Insert(insertIndex + 2, new ActionRow(insertIndex + 2, upAction   with { Raw = PayloadCodec.EncodeAction(upAction) }));
                ReindexActions();
                CommitActionRows();
                SetSelectedActionIndex(insertIndex);
                break;
            case HotkeyCaptureTarget.EditRowKey:
                if (SelectedAction is not null)
                {
                    var oldAction = SelectedAction.Action;
                    var newAction = oldAction with { KeyCode = hidKeyCode };
                    newAction = newAction with { Raw = PayloadCodec.EncodeAction(newAction) };
                    actionRows[SelectedAction.Index] = new ActionRow(SelectedAction.Index, newAction);
                    CommitActionRows();
                    SelectedSummaryText.Text = $"{SelectedAction.Index + 1}. {newAction.DisplayName} {newAction.Detail}";
                    RebuildFlowBlocks();
                }
                break;
            case HotkeyCaptureTarget.RowHoldKey:
                var holdIndex = SelectedAction is not null ? SelectedAction.Index + 1 : actionRows.Count;
                var holdDownAction = new PayloadAction(PayloadActionKind.KeyDown, 0, 3, [], KeyCode: hidKeyCode);
                var holdDelayAction = NewFixedDelay(Math.Clamp(ReadInt(FixedDelayBox, 250), 1, PayloadCodec.MaxRandomDelayMs));
                var holdUpAction = new PayloadAction(PayloadActionKind.KeyUp, 0, 3, [], KeyCode: hidKeyCode);
                actionRows.Insert(holdIndex,     new ActionRow(holdIndex,     holdDownAction with { Raw = PayloadCodec.EncodeAction(holdDownAction) }));
                actionRows.Insert(holdIndex + 1, new ActionRow(holdIndex + 1, holdDelayAction));
                actionRows.Insert(holdIndex + 2, new ActionRow(holdIndex + 2, holdUpAction   with { Raw = PayloadCodec.EncodeAction(holdUpAction) }));
                ReindexActions();
                CommitActionRows();
                SetSelectedActionIndex(holdIndex);
                break;
        }

        hotkeyCaptureTarget = null;
        CaptureRowKeyButton.Content = "Insert Tap After";
        RebindKeyButton.Content = "Rebind Key";
        
        if (prevTarget == HotkeyCaptureTarget.RowKey)
        {
            SetStatus($"Inserted tap {KeyCodeMap.NameFor(hidKeyCode)} as key down + {PayloadCodec.ImportedTapHoldMs} ms + key up.");
        }
        else if (prevTarget == HotkeyCaptureTarget.EditRowKey)
        {
            SetStatus($"Rebound key to {KeyCodeMap.NameFor(hidKeyCode)}.");
        }
        else if (prevTarget == HotkeyCaptureTarget.RowHoldKey)
        {
            SetStatus($"Inserted hold {KeyCodeMap.NameFor(hidKeyCode)} using the fixed delay value.");
        }
        else
        {
            UpdateHotkeyLabels();
            SetStatus($"Hotkey set to {KeyCodeMap.NameFor(hidKeyCode)}.");
        }
    }

    private void UpdateHotkeyLabels()
    {
        StartHotkeyButton.Content = $"Start key: {KeyCodeMap.NameFor(startRecordingHotkey)}";
        StopHotkeyButton.Content = $"Stop key: {KeyCodeMap.NameFor(stopRecordingHotkey)}";
        EmergencyHotkeyButton.Content = $"Safe key: {KeyCodeMap.NameFor(emergencyReleaseHotkey)}";
    }

    private void BindSlot_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Bind slot"))
        {
            return;
        }

        if (SlotList.SelectedIndex < 0) return;
        var idx = SlotList.SelectedIndex;
        recorder.ResetState();
        mouseRecorder.ResetState();
        bindingCaptureSlotIndex = idx;
        activeCapture?.EndCapture();
        activeCapture?.Dispose();
        activeCapture = new InputCapture();
        activeCapture.CaptureCompleted += OnBindingCaptured;
        activeCapture.BeginCapture();
        
        SlotBindingBadge.Content = "Listening...";
        SlotBindingBadge.Style = (Style)FindResource("DangerButton");
        
        SetStatus($"Press any key or mouse button to bind to Slot {idx + 1} (M{idx + 1})...");
    }

    private void SlotBindingBadge_Click(object sender, RoutedEventArgs e)
    {
        BindSlot_Click(sender, e);
    }

    private void ClearSlotBinding_Click(object sender, RoutedEventArgs e)
    {
        if (!GuardNotRecording("Clear slot binding"))
        {
            return;
        }

        if (SlotList.SelectedIndex < 0) return;
        BindingStore.RemoveBinding(slotBindings, SlotList.SelectedIndex);
        RefreshSlotRows(keepSelection: true);
        SetStatus($"Cleared binding for M{SlotList.SelectedIndex + 1}.");
    }

    private void OnBindingCaptured(object? sender, SlotBinding binding)
    {
        Dispatcher.Invoke(() =>
        {
            activeCapture = null;
            if (bindingCaptureSlotIndex < 0) return;
            if (!CanAssignSlotBinding(binding, bindingCaptureSlotIndex, out var reason))
            {
                SetStatus(reason);
                MessageBox.Show(this, reason, "Binding reserved", MessageBoxButton.OK, MessageBoxImage.Warning);
                bindingCaptureSlotIndex = -1;
                RefreshActionRows(); // Reset badge UI
                return;
            }

            binding.SlotIndex = bindingCaptureSlotIndex;
            ApplyBindingTiming(binding, slots[bindingCaptureSlotIndex]);
            BindingStore.SetBinding(slotBindings, binding);
            RefreshSlotRows(keepSelection: true);
            SetStatus($"M{bindingCaptureSlotIndex + 1} bound to {binding.DisplayName}.");
            bindingCaptureSlotIndex = -1;
        });
    }

    private void LoadEmptySlots(int count)
    {
        slots = Enumerable.Range(0, count).Select(index => new PayloadSlot(index)).ToList();
        RefreshSlotRows();
        SlotList.SelectedIndex = 0;
    }

    private void RefreshSlotRows(bool keepSelection = false)
    {
        var selectedIndex = keepSelection ? SlotList.SelectedIndex : 0;
        slotRows.Clear();
        foreach (var slot in slots)
        {
            var row = new SlotRow(slot);
            var binding = slotBindings.FirstOrDefault(b => b.SlotIndex == slot.Index);
            if (binding is not null) row.BindingLabel = binding.DisplayName;
            slotRows.Add(row);
        }

        if (slotRows.Count > 0)
        {
            SlotList.SelectedIndex = Math.Clamp(selectedIndex, 0, slotRows.Count - 1);
        }
    }

    private void LoadPresets()
    {
        presets = PayloadPresetStore.Load();
        RefreshPresetRows();
    }

    private void RefreshPresetRows(string? selectPresetId = null)
    {
        selectPresetId ??= SelectedPreset?.Id;
        presetRows.Clear();

        foreach (var preset in presets.OrderBy(preset => preset.Name, StringComparer.OrdinalIgnoreCase))
        {
            presetRows.Add(new PresetRow(preset));
        }

        if (presetRows.Count == 0)
        {
            PresetList.SelectedIndex = -1;
            UpdatePresetUiState();
            return;
        }

        var selectedIndex = 0;
        if (!string.IsNullOrWhiteSpace(selectPresetId))
        {
            var match = presetRows
                .Select((row, index) => new { row, index })
                .FirstOrDefault(item => item.row.Preset.Id == selectPresetId);
            if (match is not null)
            {
                selectedIndex = match.index;
            }
        }

        PresetList.SelectedIndex = selectedIndex;
        UpdatePresetUiState();
    }

    private void UpdatePresetUiState()
    {
        var hasPreset = SelectedPreset is not null;
        var hasAnyPresets = presetRows.Count > 0;
        var recording = StopButton.IsEnabled;
        var visibility = hasAnyPresets ? System.Windows.Visibility.Visible : System.Windows.Visibility.Collapsed;
        LibraryPanel.Visibility = visibility;
        LibraryDivider.Visibility = visibility;
        SavePresetButton.Margin = hasAnyPresets ? new Thickness(0) : new Thickness(16, 0, 0, 0);
        PresetList.IsEnabled = !recording;
        SavePresetButton.IsEnabled = !recording;
        UsePresetButton.IsEnabled = hasPreset && !recording;
        DeletePresetButton.IsEnabled = hasPreset && !recording;
    }

    private void RefreshActionRows()
    {
        actionRows.Clear();
        if (SelectedSlot is null)
        {
            RawHexBox.Text = string.Empty;
            ValidationText.Text = string.Empty;
            SlotBindingBadge.Visibility = System.Windows.Visibility.Collapsed;
            return;
        }

        var index = 0;
        foreach (var action in SelectedSlot.Actions)
        {
            actionRows.Add(new ActionRow(index++, action));
        }

        RawHexBox.Text = SelectedSlot.RawHex;
        RefreshValidation();
        UpdatePayloadSummary();
        
        // Update Binding Badge
        SlotBindingBadge.Visibility = System.Windows.Visibility.Visible;
        var selectedSlotRow = SlotList.SelectedItem as SlotRow;
        if (selectedSlotRow is null || string.IsNullOrEmpty(selectedSlotRow.BindingLabel))
        {
            SlotBindingBadge.Content = "+ Add Hotkey";
            SlotBindingBadge.Style = (Style)FindResource("BindingBadgeUnbound");
        }
        else
        {
            SlotBindingBadge.Content = selectedSlotRow.BindingLabel;
            SlotBindingBadge.Style = (Style)FindResource("BindingBadgeBound");
        }

        RebuildFlowBlocks();
    }

    private void CommitActionRows()
    {
        if (SelectedSlot is null)
        {
            return;
        }

        SelectedSlot.SetActions(actionRows.Select(row => row.Action), dirty: true);
        RawHexBox.Text = SelectedSlot.RawHex;
        RefreshValidation();
        UpdatePayloadSummary();
        SlotList.Items.Refresh();
        RebuildFlowBlocks();
    }

    private void RefreshValidation()
    {
        if (SelectedSlot is null)
        {
            ValidationText.Text = string.Empty;
            return;
        }

        var analysis = AnalyzeActions(SelectedSlot.Actions);
        var baseWarnings = IsHs75tMode
            ? Hs75tPayloadEncoder.Validate(SelectedSlot.Actions)
            : PayloadCodec.Validate(SelectedSlot.Actions);

        var warnings = baseWarnings.Concat(analysis.Warnings).Distinct().ToArray();
        ValidationText.Text = warnings.Length == 0
            ? $"OK - {analysis.RowCount} rows, {SelectedSlot.ByteCount} bytes, {analysis.DurationText}, {analysis.UnmatchedCount} unmatched presses"
            : string.Join(Environment.NewLine, warnings);
    }

    private IReadOnlyList<string> GetBlockingSafetyMessages(PayloadSlot? slot)
    {
        if (slot is null)
        {
            return ["No payload slot is selected."];
        }

        var analysis = AnalyzeActions(slot.Actions);
        var baseWarnings = IsHs75tMode
            ? Hs75tPayloadEncoder.Validate(slot.Actions)
            : PayloadCodec.Validate(slot.Actions);

        return baseWarnings.Concat(analysis.Warnings).Distinct().ToArray();
    }

    private bool TryBuildSlotsForSave(out IReadOnlyList<PayloadSlot> slotsToWrite, out string error)
    {
        slotsToWrite = slots.Select(slot => slot.Clone()).ToArray();
        error = string.Empty;
        var selectedIndex = SlotList.SelectedIndex;
        if (SelectedSlot is null || selectedIndex < 0 || selectedIndex >= slotsToWrite.Count)
        {
            error = "No payload slot is selected.";
            return false;
        }

        var playback = GetPlaybackSettings();
        if (playback.Mode == "once")
        {
            return true;
        }

        if (playback.Mode == "repeat")
        {
            // HS75T: the hardware handles repeat natively via the mode byte — no payload expansion.
            if (IsHs75tMode)
            {
                return true;
            }

            var repeatCount = Math.Clamp(playback.RepeatCount, 1, MaxWritableRepeatCount);
            var repeated = Enumerable.Range(0, repeatCount)
                .SelectMany(_ => SelectedSlot.Actions.Select(action => action.CloneForEdit()))
                .ToArray();
            slotsToWrite[selectedIndex].SetActions(repeated, dirty: false);
            var blockers = GetBlockingSafetyMessages(slotsToWrite[selectedIndex]);
            if (blockers.Count > 0)
            {
                error = "Repeated payload is unsafe: " + string.Join(" ", blockers);
                return false;
            }

            return true;
        }

        // "loop" = Stop when key again (toggle). HS75T firmware supports this natively.
        if (playback.Mode == "loop" && IsHs75tMode)
        {
            return true;
        }

        error = playback.Mode switch
        {
            "loop"      => "Stop-when-key-again requires HS75T mode to be active.",
            "whileHeld" => "Run while holding is not supported on this keyboard.",
            _ => $"Unsupported playback mode: {playback.Mode}"
        };
        return false;
    }

    private PayloadPlaybackSettings GetPlaybackSettings()
    {
        if (RepeatMode.IsChecked == true)
        {
            return new PayloadPlaybackSettings { Mode = "repeat", RepeatCount = Math.Clamp(ReadInt(RepeatCountBox, 2), 1, MaxWritableRepeatCount) };
        }

        if (LoopMode.IsChecked == true)
        {
            return new PayloadPlaybackSettings { Mode = "loop", RepeatCount = 0 };
        }

        if (WhileHeldMode.IsChecked == true)
        {
            return new PayloadPlaybackSettings { Mode = "whileHeld", RepeatCount = 0 };
        }

        return new PayloadPlaybackSettings { Mode = "once", RepeatCount = 1 };
    }

    private void ApplyPlaybackSettings(PayloadPlaybackSettings? playback)
    {
        playback ??= new PayloadPlaybackSettings();
        RunOnceMode.IsChecked = playback.Mode == "once";
        RepeatMode.IsChecked = playback.Mode == "repeat";
        LoopMode.IsChecked = playback.Mode == "loop";
        WhileHeldMode.IsChecked = playback.Mode == "whileHeld";
        RepeatCountBox.Text = Math.Clamp(playback.RepeatCount <= 0 ? 2 : playback.RepeatCount, 1, MaxWritableRepeatCount).ToString();
    }

    private void UpdatePayloadSummary()
    {
        if (SelectedSlot is null)
        {
            SummaryRowsBadge.Visibility = System.Windows.Visibility.Collapsed;
            SummaryBytesBadge.Visibility = System.Windows.Visibility.Collapsed;
            SummaryDurationBadge.Visibility = System.Windows.Visibility.Collapsed;
            SummaryEventsBadge.Visibility = System.Windows.Visibility.Collapsed;
            return;
        }

        var analysis = AnalyzeActions(SelectedSlot.Actions);
        SummaryRowsText.Text = $"{analysis.RowCount} rows";
        SummaryBytesText.Text = $"{SelectedSlot.ByteCount} bytes";
        SummaryDurationText.Text = analysis.DurationText;
        SummaryEventsText.Text = $"{analysis.KeyEventCount} keys, {analysis.DelayCount} delays";

        SummaryRowsBadge.Visibility = System.Windows.Visibility.Visible;
        SummaryBytesBadge.Visibility = System.Windows.Visibility.Visible;
        SummaryDurationBadge.Visibility = System.Windows.Visibility.Visible;
        SummaryEventsBadge.Visibility = System.Windows.Visibility.Visible;
    }

    private void MoveSelected(int direction)
    {
        if (SelectedAction is null)
        {
            return;
        }

        var oldIndex = SelectedAction.Index;
        var newIndex = oldIndex + direction;
        if (newIndex < 0 || newIndex >= actionRows.Count)
        {
            return;
        }

        var row = actionRows[oldIndex];
        actionRows.RemoveAt(oldIndex);
        actionRows.Insert(newIndex, row);
        ReindexActions();
        CommitActionRows();
        SetSelectedActionIndex(newIndex);
    }

    private void ReorderAction(int oldIndex, int targetIndex)
    {
        if (oldIndex < 0 || oldIndex >= actionRows.Count)
        {
            return;
        }

        var insertIndex = Math.Clamp(targetIndex, 0, actionRows.Count);
        if (insertIndex > oldIndex)
        {
            insertIndex--;
        }

        if (oldIndex == insertIndex)
        {
            SetStatus("Row order unchanged.");
            return;
        }

        var row = actionRows[oldIndex];
        actionRows.RemoveAt(oldIndex);
        insertIndex = Math.Clamp(insertIndex, 0, actionRows.Count);
        actionRows.Insert(insertIndex, row);
        ReindexActions();
        CommitActionRows();
        SetSelectedActionIndex(insertIndex);
        SetStatus($"Moved row {oldIndex + 1} to {insertIndex + 1}. Press Save to write it.");
    }

    private void InsertAction(PayloadAction action, bool afterSelection)
    {
        var index = afterSelection && SelectedAction is not null ? SelectedAction.Index + 1 : actionRows.Count;
        actionRows.Insert(index, new ActionRow(index, action));
        ReindexActions();
        CommitActionRows();
        SetSelectedActionIndex(index);
    }

    private void InsertActions(IEnumerable<PayloadAction> actions, bool afterSelection)
    {
        var index = afterSelection && SelectedAction is not null ? SelectedAction.Index + 1 : actionRows.Count;
        foreach (var action in actions)
        {
            actionRows.Insert(index, new ActionRow(index, action));
            index++;
        }

        ReindexActions();
        CommitActionRows();
        SetSelectedActionIndex(Math.Clamp(index - 1, 0, Math.Max(actionRows.Count - 1, 0)));
    }

    private void AppendRecordedDelay()
    {
        var now = recordingClock.IsRunning ? recordingClock.Elapsed : TimeSpan.Zero;
        var elapsed = hasRecordedInput ? now - lastRecordedInputAt : TimeSpan.Zero;
        lastRecordedInputAt = now;
        hasRecordedInput = true;
        if (RealDelayBox.IsChecked == true && elapsed.TotalMilliseconds >= ReadInt(MinRecordedDelayBox, 10))
        {
            actionRows.Add(new ActionRow(actionRows.Count, NewFixedDelay((int)Math.Round(elapsed.TotalMilliseconds))));
        }
    }

    private void AppendRecordedAction(PayloadAction action)
    {
        if (action.Kind == PayloadActionKind.MouseMove &&
            actionRows.LastOrDefault()?.Action is { Kind: PayloadActionKind.MouseMove } previous)
        {
            var combinedX = (previous.DeltaX ?? 0) + (action.DeltaX ?? 0);
            var combinedY = (previous.DeltaY ?? 0) + (action.DeltaY ?? 0);
            if (Math.Abs(combinedX) <= PayloadCodec.MaxMouseDelta && Math.Abs(combinedY) <= PayloadCodec.MaxMouseDelta)
            {
                actionRows[^1] = new ActionRow(actionRows.Count - 1, NewMouseMove(combinedX, combinedY));
                return;
            }
        }

        actionRows.Add(new ActionRow(actionRows.Count, action));
    }

    private void ReplaceDelayOrInsert(PayloadAction action)
    {
        if (SelectedAction?.Action.IsDelay == true)
        {
            ReplaceSelected(action);
        }
        else
        {
            InsertAction(action, afterSelection: true);
        }
    }

    private void ReplaceSelected(PayloadAction action)
    {
        if (SelectedAction is null)
        {
            return;
        }

        var index = SelectedAction.Index;
        actionRows[index] = new ActionRow(index, action);
        CommitActionRows();
        SetSelectedActionIndex(index);
    }

    private void ReindexActions()
    {
        for (var i = 0; i < actionRows.Count; i++)
        {
            actionRows[i] = actionRows[i] with { Index = i };
        }
    }

    private void SetStatus(string text) => StatusText.Text = text;

    private bool GuardNotRecording(string actionName)
    {
        if (!IsRecordingActive)
        {
            return true;
        }

        SetStatus($"{actionName} is disabled while recording. Stop recording first.");
        return false;
    }

    private void SetRecordingUiState(bool recording)
    {
        ConnectButton.IsEnabled = !recording;
        ReadButton.IsEnabled = !recording;
        SaveButton.IsEnabled = !recording;
        RestoreButton.IsEnabled = !recording;
        ImportButton.IsEnabled = !recording;
        ExportButton.IsEnabled = !recording;
        SlotList.IsEnabled = !recording;
        PresetList.IsEnabled = !recording;
        SavePresetButton.IsEnabled = !recording;
        UsePresetButton.IsEnabled = !recording && SelectedPreset is not null;
        DeletePresetButton.IsEnabled = !recording && SelectedPreset is not null;

        RecordButton.IsEnabled = !recording;
        StopButton.IsEnabled = recording;
        AppendModeBox.IsEnabled = !recording;
        RealDelayBox.IsEnabled = !recording;
        RecordMouseBox.IsEnabled = !recording;
        RecordMouseMovementBox.IsEnabled = !recording;
        MouseRecordScaleBox.IsEnabled = !recording;
        MouseRecordFlushBox.IsEnabled = !recording;
        MinRecordedDelayBox.IsEnabled = !recording;
        ClearButton.IsEnabled = !recording;
        StartHotkeyButton.IsEnabled = !recording;
        StopHotkeyButton.IsEnabled = !recording;
        EmergencyHotkeyButton.IsEnabled = !recording;
        EmergencyReleaseButton.IsEnabled = true;

        EditActionsPanel.IsEnabled = !recording;
        FlowTimeline.IsEnabled = !recording;
        RightEditorPanel.IsEnabled = !recording;
    }

    private void RaisePriorityForRecording()
    {
        try
        {
            var process = Process.GetCurrentProcess();
            previousPriorityClass ??= process.PriorityClass;
            process.PriorityClass = ProcessPriorityClass.High;
        }
        catch
        {
            // Recording still works if Windows refuses priority changes.
        }
    }

    private void RestorePriorityAfterRecording()
    {
        try
        {
            if (previousPriorityClass is ProcessPriorityClass priorityClass)
            {
                Process.GetCurrentProcess().PriorityClass = priorityClass;
            }
        }
        catch
        {
            // Priority restoration failure should not break recording cleanup.
        }
        finally
        {
            previousPriorityClass = null;
        }
    }

    private bool IsPointInsideThisWindow(int screenX, int screenY)
    {
        try
        {
            var point = PointFromScreen(new Point(screenX, screenY));
            return point.X >= 0 && point.Y >= 0 && point.X <= ActualWidth && point.Y <= ActualHeight;
        }
        catch
        {
            return false;
        }
    }

    /// <summary>
    /// Returns true when a screen-space click lands inside the recording-controls card
    /// (the panel that contains Record, Stop, Clear, checkboxes, Emergency Release, etc.).
    /// Clicks inside this panel are suppressed by <see cref="MouseRecorder.ShouldIgnoreButtonAtPoint"/>
    /// so that clicking the Stop button (or any other control in the card) is never
    /// recorded as a macro action.
    /// </summary>
    private bool IsPointInsideRecordingCard(int screenX, int screenY)
    {
        try
        {
            var topLeft = RecordingCardBorder.PointToScreen(new Point(0, 0));
            var bottomRight = RecordingCardBorder.PointToScreen(
                new Point(RecordingCardBorder.ActualWidth, RecordingCardBorder.ActualHeight));
            return screenX >= topLeft.X && screenX <= bottomRight.X
                && screenY >= topLeft.Y && screenY <= bottomRight.Y;
        }
        catch
        {
            return false;
        }
    }

    private bool CanAssignRecorderHotkey(HotkeyCaptureTarget target, int hidKeyCode, out string reason)
    {
        var duplicateRecorderHotkey = target switch
        {
            HotkeyCaptureTarget.StartRecording => hidKeyCode == stopRecordingHotkey || hidKeyCode == emergencyReleaseHotkey,
            HotkeyCaptureTarget.StopRecording => hidKeyCode == startRecordingHotkey || hidKeyCode == emergencyReleaseHotkey,
            HotkeyCaptureTarget.EmergencyRelease => hidKeyCode == startRecordingHotkey || hidKeyCode == stopRecordingHotkey,
            _ => false
        };

        if (duplicateRecorderHotkey)
        {
            reason = $"{KeyCodeMap.NameFor(hidKeyCode)} is already used by another recorder hotkey.";
            return false;
        }

        var boundSlot = slotBindings.FirstOrDefault(binding => binding.Type == BindingType.Keyboard && binding.Code == hidKeyCode);
        if (boundSlot is not null)
        {
            reason = $"{KeyCodeMap.NameFor(hidKeyCode)} is already bound to M{boundSlot.SlotIndex + 1}.";
            return false;
        }

        reason = string.Empty;
        return true;
    }

    private bool CanAssignSlotBinding(SlotBinding binding, int targetSlotIndex, out string reason)
    {
        if (binding.Type == BindingType.Keyboard &&
            (binding.Code == startRecordingHotkey || binding.Code == stopRecordingHotkey || binding.Code == emergencyReleaseHotkey))
        {
            reason = $"{binding.DisplayName} is reserved for recording controls.";
            return false;
        }

        var existing = slotBindings.FirstOrDefault(item =>
            item.SlotIndex != targetSlotIndex &&
            item.Type == binding.Type &&
            item.Code == binding.Code);
        if (existing is not null)
        {
            reason = $"{binding.DisplayName} is already bound to M{existing.SlotIndex + 1}. Clear that binding first.";
            return false;
        }

        reason = string.Empty;
        return true;
    }

    private void UpdateBindingDurations(IReadOnlyList<PayloadSlot> sourceSlots)
    {
        var changed = false;
        foreach (var binding in slotBindings)
        {
            if (binding.SlotIndex < 0 || binding.SlotIndex >= sourceSlots.Count)
            {
                continue;
            }

            changed |= ApplyBindingTiming(binding, sourceSlots[binding.SlotIndex]);
        }

        if (changed)
        {
            BindingStore.Save(slotBindings);
        }
    }

    private static bool ApplyBindingTiming(SlotBinding binding, PayloadSlot slot)
    {
        var (minMs, maxMs) = EstimateDurationRange(slot.Actions);
        var cooldownMs = Math.Clamp(maxMs + 250, 250, 60000);
        if (binding.EstimatedMinDurationMs == minMs &&
            binding.EstimatedMaxDurationMs == maxMs &&
            binding.CooldownMilliseconds == cooldownMs)
        {
            return false;
        }

        binding.EstimatedMinDurationMs = minMs;
        binding.EstimatedMaxDurationMs = maxMs;
        binding.CooldownMilliseconds = cooldownMs;
        return true;
    }

    private static (int MinMs, int MaxMs) EstimateDurationRange(IEnumerable<PayloadAction> actions)
    {
        var minTime = 0;
        var maxTime = 0;
        foreach (var action in actions)
        {
            switch (action.Kind)
            {
                case PayloadActionKind.FixedDelay:
                    var ms = action.Milliseconds ?? 0;
                    minTime += ms;
                    maxTime += ms;
                    break;
                case PayloadActionKind.RandomDelay:
                    minTime += action.MinMilliseconds ?? 0;
                    maxTime += action.MaxMilliseconds ?? action.MinMilliseconds ?? 0;
                    break;
            }
        }

        return (minTime, maxTime);
    }



    private static int ReadInt(TextBox box, int fallback)
    {
        return int.TryParse(box.Text, out var value) ? value : fallback;
    }

    private int ReadMouseButton()
    {
        if (MouseButtonBox.SelectedItem is ComboBoxItem item && int.TryParse(item.Tag?.ToString(), out var button))
        {
            return button;
        }

        return 1;
    }

    private void SelectMouseButton(int button)
    {
        foreach (var item in MouseButtonBox.Items.OfType<ComboBoxItem>())
        {
            if (int.TryParse(item.Tag?.ToString(), out var value) && value == button)
            {
                MouseButtonBox.SelectedItem = item;
                return;
            }
        }
    }

    private static PayloadAction NewFixedDelay(int milliseconds)
    {
        var raw = PayloadCodec.EncodeFixedDelay(milliseconds);
        return new PayloadAction(PayloadActionKind.FixedDelay, 0, raw.Length, raw, Milliseconds: milliseconds);
    }

    private static PayloadAction NewRandomDelay(int minMilliseconds, int maxMilliseconds)
    {
        var raw = PayloadCodec.EncodeRandomDelay(minMilliseconds, maxMilliseconds);
        return new PayloadAction(PayloadActionKind.RandomDelay, 0, raw.Length, raw, MinMilliseconds: minMilliseconds, MaxMilliseconds: maxMilliseconds);
    }

    private static PayloadAction NewMouseButton(int button, bool down)
    {
        var raw = PayloadCodec.EncodeMouseButton(button, down);
        return new PayloadAction(down ? PayloadActionKind.MouseButtonDown : PayloadActionKind.MouseButtonUp, 0, raw.Length, raw, MouseButton: button);
    }

    private static PayloadAction NewMouseMove(int dx, int dy)
    {
        var raw = PayloadCodec.EncodeMouseMove(dx, dy);
        return new PayloadAction(PayloadActionKind.MouseMove, 0, raw.Length, raw, DeltaX: dx, DeltaY: dy);
    }

    private static PayloadAction NewMouseWheel(int wheel, int pan)
    {
        var raw = PayloadCodec.EncodeMouseWheel(wheel, pan);
        return new PayloadAction(PayloadActionKind.MouseWheel, 0, raw.Length, raw, Wheel: wheel, Pan: pan);
    }

    private static void PlayCue(SoundCue cue)
    {
        Task.Run(() =>
        {
            try
            {
                switch (cue)
                {
                    case SoundCue.RecordStart:
                        Console.Beep(880, 70);
                        Console.Beep(1175, 90);
                        break;
                    case SoundCue.RecordStop:
                        Console.Beep(1175, 70);
                        Console.Beep(740, 90);
                        break;
                    case SoundCue.Save:
                        Console.Beep(988, 65);
                        Console.Beep(1319, 90);
                        break;
                    case SoundCue.Error:
                        Console.Beep(220, 150);
                        break;
                    case SoundCue.Emergency:
                        Console.Beep(330, 90);
                        Console.Beep(220, 140);
                        break;
                }
            }
            catch
            {
                // Console.Beep can fail on systems without a console beep device.
            }
        });
    }

    private sealed record KeyChoice(int Code, string Name);

    private enum HotkeyCaptureTarget
    {
        StartRecording,
        StopRecording,
        EmergencyRelease,
        RowKey,
        RowHoldKey,
        EditRowKey
    }

    private enum SoundCue
    {
        RecordStart,
        RecordStop,
        Save,
        Error,
        Emergency
    }

    private sealed record SlotRow(PayloadSlot Slot)
    {
        public string BindingLabel { get; set; } = string.Empty;
        public override string ToString() =>
            string.IsNullOrEmpty(BindingLabel)
                ? $"{Slot.Name}{(Slot.IsDirty ? " *" : "")} ({Slot.ByteCount} bytes)"
                : $"{Slot.Name}{(Slot.IsDirty ? " *" : "")} [{BindingLabel}] ({Slot.ByteCount} bytes)";
    }

    private sealed record PresetRow(PayloadPreset Preset)
    {
        public string DisplayName => $"{Preset.Name} ({Preset.Actions.Count} rows)";
        public override string ToString() => DisplayName;
    }

    void IDropTarget.DragOver(IDropInfo dropInfo)
    {
        if (dropInfo.Data is FlowBlock && dropInfo.TargetItem is FlowBlock)
        {
            dropInfo.DropTargetAdorner = DropTargetAdorners.Insert;
            dropInfo.Effects = DragDropEffects.Move;
        }
    }

    void IDropTarget.Drop(IDropInfo dropInfo)
    {
        if (dropInfo.Data is FlowBlock sourceItem)
        {
            var targetIndex = dropInfo.InsertIndex;
            var sourceIndex = flowBlocks.IndexOf(sourceItem);

            if (sourceIndex < targetIndex)
            {
                targetIndex--;
            }

            var action = actionRows[sourceIndex];
            actionRows.RemoveAt(sourceIndex);
            actionRows.Insert(targetIndex, action);

            ReindexActions();
            CommitActionRows();
            RebuildFlowBlocks();
            SetSelectedActionIndex(targetIndex);
        }
    }

    private sealed record ActionRow(int Index, PayloadAction Action)
    {
        public string IndexText => (Index + 1).ToString();
        public string Name => Action.DisplayName;
        public string Detail => Action.Detail;
        public string RawHex => PayloadCodec.BytesToHex(Action.Raw);
        public string Category => Action.Kind switch
        {
            PayloadActionKind.Tap or PayloadActionKind.KeyDown or PayloadActionKind.KeyUp => "Key",
            PayloadActionKind.FixedDelay => "Delay",
            PayloadActionKind.RandomDelay => "Random",
            PayloadActionKind.MouseButtonDown or PayloadActionKind.MouseButtonUp or PayloadActionKind.MouseMove or PayloadActionKind.MouseWheel => "Mouse",
            _ => "Raw"
        };

        public string TypeBadgeBackground => Category switch
        {
            "Key" => "#4A6B8C",
            "Delay" => "#A37B3E",
            "Random" => "#8162A5",
            "Mouse" => "#3B7E74",
            _ => "#5A5F68"
        };

        public string TypeBadgeForeground => "#FFFFFF";

        public string TimelineBackground => Action.Kind switch
        {
            PayloadActionKind.FixedDelay => "#5D461B",
            PayloadActionKind.RandomDelay => "#5B35A4",
            PayloadActionKind.MouseMove or PayloadActionKind.MouseWheel => "#1F5F58",
            _ => "Transparent"
        };

        public string TimelineText => Action.Kind switch
        {
            PayloadActionKind.FixedDelay => $"+{Action.Milliseconds} ms",
            PayloadActionKind.RandomDelay => $"+{Action.MinMilliseconds}-{Action.MaxMilliseconds} ms",
            PayloadActionKind.MouseMove => $"move {Action.DeltaX},{Action.DeltaY}",
            PayloadActionKind.MouseWheel => $"wheel {Action.Wheel}, pan {Action.Pan}",
            _ => string.Empty
        };
    }

    private enum FlowBlockKind
    {
        Keycap,
        Delay,
        Mouse,
        Merged,
        Unknown
    }

    private sealed record FlowBlock(
        int SourceIndex,
        int SourceCount,
        FlowBlockKind BlockKind,
        string Label,
        string BadgeBackground,
        string BadgeForeground,
        bool ShowUpArrow,
        bool ShowDownArrow,
        PayloadAction PrimaryAction)
    {
        public string ShowUpArrowVisibility => ShowUpArrow ? "Visible" : "Collapsed";
        public string ShowDownArrowVisibility => ShowDownArrow ? "Visible" : "Collapsed";
    }

    public record SequenceBadge(string Text, string Background, string Foreground);

    private sealed record PayloadAnalysis(
        int RowCount,
        int KeyEventCount,
        int DelayCount,
        string DurationText,
        string SequenceText,
        IReadOnlyList<SequenceBadge> SequenceBadges,
        string HoldText,
        int UnmatchedCount,
        IReadOnlyList<string> Warnings);

    private List<FlowBlock> BuildFlowBlocks(bool showKeyDownUp, bool useStandardDelays, int standardDelayMs)
    {
        var blocks = new List<FlowBlock>();
        var actions = actionRows.ToArray();
        var i = 0;

        while (i < actions.Length)
        {
            var action = actions[i].Action;

            // Merged mode: KeyDown + Delay + KeyUp for same key
            if (!showKeyDownUp &&
                i + 2 < actions.Length &&
                action.Kind == PayloadActionKind.KeyDown &&
                actions[i + 1].Action.IsDelay &&
                actions[i + 2].Action.Kind == PayloadActionKind.KeyUp &&
                action.KeyCode == actions[i + 2].Action.KeyCode)
            {
                var keyName = KeyCodeMap.NameFor(action.KeyCode.GetValueOrDefault());
                blocks.Add(new FlowBlock(i, 3, FlowBlockKind.Merged, keyName, "#6B1D2B", "#FFFFFF", false, false, action));
                i += 3;
                continue;
            }

            // Merged mode: MouseButtonDown + Delay + MouseButtonUp for same button
            if (!showKeyDownUp &&
                i + 2 < actions.Length &&
                action.Kind == PayloadActionKind.MouseButtonDown &&
                actions[i + 1].Action.IsDelay &&
                actions[i + 2].Action.Kind == PayloadActionKind.MouseButtonUp &&
                action.MouseButton == actions[i + 2].Action.MouseButton)
            {
                var buttonName = PayloadAction.MouseButtonName(action.MouseButton.GetValueOrDefault());
                blocks.Add(new FlowBlock(i, 3, FlowBlockKind.Merged, buttonName, "#1F5F58", "#FFFFFF", false, false, action));
                i += 3;
                continue;
            }

            // Delay
            if (action.IsDelay)
            {
                if (!useStandardDelays)
                {
                    var delayLabel = action.Kind == PayloadActionKind.FixedDelay
                        ? FormatDelayLabel(action.Milliseconds ?? 0)
                        : $"~{action.MinMilliseconds}-{action.MaxMilliseconds} ms";
                    blocks.Add(new FlowBlock(i, 1, FlowBlockKind.Delay, delayLabel, "Transparent", "#9AA5B4", false, false, action));
                }
                i++;
                continue;
            }

            // Key events
            if (action.Kind is PayloadActionKind.KeyDown or PayloadActionKind.KeyUp or PayloadActionKind.Tap
                or PayloadActionKind.ExtendedKeyDown or PayloadActionKind.ExtendedKeyUp or PayloadActionKind.ExtendedTap)
            {
                var keyName = action.Kind is PayloadActionKind.ExtendedTap or PayloadActionKind.ExtendedKeyDown or PayloadActionKind.ExtendedKeyUp
                    ? $"KC {action.KeyCode}"
                    : KeyCodeMap.NameFor(action.KeyCode.GetValueOrDefault());
                var isDown = action.Kind is PayloadActionKind.KeyDown or PayloadActionKind.ExtendedKeyDown;
                var isUp = action.Kind is PayloadActionKind.KeyUp or PayloadActionKind.ExtendedKeyUp;
                blocks.Add(new FlowBlock(i, 1, FlowBlockKind.Keycap, keyName, "#6B1D2B", "#FFFFFF",
                    showKeyDownUp && isUp, showKeyDownUp && isDown, action));
                i++;
                continue;
            }

            // Mouse events
            if (action.IsMouse)
            {
                var mouseLabel = action.Kind switch
                {
                    PayloadActionKind.MouseButtonDown => PayloadAction.MouseButtonName(action.MouseButton ?? 1),
                    PayloadActionKind.MouseButtonUp => PayloadAction.MouseButtonName(action.MouseButton ?? 1),
                    PayloadActionKind.MouseMove => $"Move {action.DeltaX},{action.DeltaY}",
                    PayloadActionKind.MouseWheel => $"Wheel {action.Wheel}",
                    _ => "Mouse"
                };
                var isMouseDown = action.Kind == PayloadActionKind.MouseButtonDown;
                var isMouseUp = action.Kind == PayloadActionKind.MouseButtonUp;
                blocks.Add(new FlowBlock(i, 1, FlowBlockKind.Mouse, mouseLabel, "#1F5F58", "#FFFFFF",
                    showKeyDownUp && isMouseUp, showKeyDownUp && isMouseDown, action));
                i++;
                continue;
            }

            // Unknown / Raw
            blocks.Add(new FlowBlock(i, 1, FlowBlockKind.Unknown, $"0x{action.UnknownOpcode:X2}", "#5A5F68", "#FFFFFF", false, false, action));
            i++;
        }

        return blocks;
    }

    private static string FormatDelayLabel(int ms)
    {
        if (ms >= 1000)
        {
            var seconds = ms / 1000.0;
            return $"{seconds:0.#} s";
        }
        return $"{ms} ms";
    }

    private static PayloadAnalysis AnalyzeActions(IEnumerable<PayloadAction> actions)
    {
        var rows = actions.ToArray();
        var minTime = 0;
        var maxTime = 0;
        var keyEvents = 0;
        var delays = 0;
        var sequence = new List<string>();
        var badges = new List<SequenceBadge>();
        var holds = new List<string>();
        var warnings = new List<string>();
        var down = new Dictionary<int, (int Min, int Max)>();
        var mouseDown = new Dictionary<int, (int Min, int Max)>();

        foreach (var action in rows)
        {
            switch (action.Kind)
            {
                case PayloadActionKind.KeyDown:
                    keyEvents++;
                    if (action.KeyCode is int downKey)
                    {
                        var keyName = KeyCodeMap.NameFor(downKey);
                        sequence.Add($"{keyName} down");
                        badges.Add(new SequenceBadge(keyName + " ↓", "#2C4661", "#E2E8F0"));
                        if (down.ContainsKey(downKey))
                        {
                            warnings.Add($"{keyName} is pressed down twice before an up event.");
                        }

                        down[downKey] = (minTime, maxTime);
                    }
                    break;

                case PayloadActionKind.KeyUp:
                    keyEvents++;
                    if (action.KeyCode is int upKey)
                    {
                        var keyName = KeyCodeMap.NameFor(upKey);
                        sequence.Add($"{keyName} up");
                        badges.Add(new SequenceBadge(keyName + " ↑", "#1F3145", "#9AA5B4"));
                        if (down.Remove(upKey, out var start))
                        {
                            holds.Add($"{keyName} held {FormatRange(minTime - start.Min, maxTime - start.Max)}");
                        }
                        else
                        {
                            warnings.Add($"{keyName} has an up event without a matching down event.");
                        }
                    }
                    break;

                case PayloadActionKind.FixedDelay:
                    delays++;
                    var ms = action.Milliseconds ?? 0;
                    minTime += ms;
                    maxTime += ms;
                    sequence.Add($"{ms}ms");
                    badges.Add(new SequenceBadge($"{ms}ms", "#4A3B2C", "#FCD34D"));
                    break;

                case PayloadActionKind.RandomDelay:
                    delays++;
                    var minMs = action.MinMilliseconds ?? 0;
                    var maxMs = action.MaxMilliseconds ?? minMs;
                    minTime += minMs;
                    maxTime += maxMs;
                    sequence.Add($"random {minMs}-{maxMs}ms");
                    badges.Add(new SequenceBadge($"~ {minMs}-{maxMs}ms", "#4A3B2C", "#FCD34D"));
                    break;

                case PayloadActionKind.MouseButtonDown:
                    keyEvents++;
                    var downButton = action.MouseButton ?? 1;
                    var nameDown = PayloadAction.MouseButtonName(downButton);
                    sequence.Add("mouse " + nameDown + " down");
                    badges.Add(new SequenceBadge(nameDown + " ↓", "#243E36", "#A7F3D0"));
                    if (mouseDown.ContainsKey(downButton))
                    {
                        warnings.Add($"Mouse {nameDown} is pressed down twice before an up event.");
                    }

                    mouseDown[downButton] = (minTime, maxTime);
                    break;

                case PayloadActionKind.MouseButtonUp:
                    keyEvents++;
                    var upButton = action.MouseButton ?? 1;
                    var nameUp = PayloadAction.MouseButtonName(upButton);
                    sequence.Add("mouse " + nameUp + " up");
                    badges.Add(new SequenceBadge(nameUp + " ↑", "#1A2C26", "#6EE7B7"));
                    if (mouseDown.Remove(upButton, out var mouseStart))
                    {
                        holds.Add($"Mouse {nameUp} held {FormatRange(minTime - mouseStart.Min, maxTime - mouseStart.Max)}");
                    }
                    else
                    {
                        warnings.Add($"Mouse {nameUp} has an up event without a matching down event.");
                    }
                    break;

                case PayloadActionKind.MouseMove:
                    keyEvents++;
                    sequence.Add($"move {action.DeltaX},{action.DeltaY}");
                    badges.Add(new SequenceBadge($"move {action.DeltaX},{action.DeltaY}", "#333A45", "#CBD5E1"));
                    break;

                case PayloadActionKind.MouseWheel:
                    keyEvents++;
                    sequence.Add($"wheel {action.Wheel}, pan {action.Pan}");
                    badges.Add(new SequenceBadge($"wheel {action.Wheel}", "#333A45", "#CBD5E1"));
                    break;
            }
        }

        foreach (var item in down)
        {
            warnings.Add($"{KeyCodeMap.NameFor(item.Key)} is still down at the end of the payload.");
        }

        foreach (var item in mouseDown)
        {
            warnings.Add($"Mouse {PayloadAction.MouseButtonName(item.Key)} is still down at the end of the payload.");
        }

        var sequenceText = sequence.Count == 0
            ? "Sequence: empty"
            : "Sequence: " + string.Join(" -> ", sequence.Take(28)) + (sequence.Count > 28 ? " -> ..." : string.Empty);
        var holdText = holds.Count == 0
            ? "Holds: none yet"
            : "Holds: " + string.Join("; ", holds.Take(12)) + (holds.Count > 12 ? "; ..." : string.Empty);

        return new PayloadAnalysis(
            rows.Length,
            keyEvents,
            delays,
            FormatRange(minTime, maxTime),
            sequenceText,
            badges,
            holdText,
            warnings.Count,
            warnings);
    }

    private static string FormatRange(int minMs, int maxMs)
    {
        return minMs == maxMs ? $"{minMs} ms total" : $"{minMs}-{maxMs} ms total";
    }

    private sealed class DragAdorner : Adorner
    {
        private readonly System.Windows.Shapes.Rectangle _child;
        private double _leftOffset;
        private double _topOffset;

        public DragAdorner(UIElement adornedElement, UIElement visualElement, double opacity) : base(adornedElement)
        {
            var brush = new VisualBrush(visualElement);
            _child = new System.Windows.Shapes.Rectangle
            {
                Width = visualElement.RenderSize.Width,
                Height = visualElement.RenderSize.Height,
                Fill = brush,
                Opacity = opacity,
                IsHitTestVisible = false
            };
        }

        public void UpdatePosition(double left, double top)
        {
            _leftOffset = left;
            _topOffset = top;
            var layer = Parent as AdornerLayer;
            layer?.Update(AdornedElement);
        }

        protected override int VisualChildrenCount => 1;

        protected override Visual GetVisualChild(int index) => _child;

        protected override Size MeasureOverride(Size constraint)
        {
            _child.Measure(constraint);
            return _child.DesiredSize;
        }

        protected override Size ArrangeOverride(Size finalSize)
        {
            _child.Arrange(new Rect(new Point(_leftOffset, _topOffset), finalSize));
            return finalSize;
        }

        public override GeneralTransform GetDesiredTransform(GeneralTransform transform)
        {
            var result = new GeneralTransformGroup();
            result.Children.Add(base.GetDesiredTransform(transform));
            result.Children.Add(new TranslateTransform(_leftOffset, _topOffset));
            return result;
        }
    }
}


