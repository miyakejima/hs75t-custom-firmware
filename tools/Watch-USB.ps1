# ============================================================
#  Watch-USB.ps1  -  New USB device detector
#  Run BEFORE doing the wire trick.
#  Prints every new device that appears, including failed ones.
# ============================================================

$ErrorActionPreference = 'SilentlyContinue'

function Get-Snapshot {
    Get-PnpDevice -ErrorAction SilentlyContinue |
        Select-Object InstanceId, FriendlyName, Class, Status
}

Write-Host ""
Write-Host "  ============================================" -ForegroundColor Cyan
Write-Host "   USB DEVICE MONITOR  -  waiting for device  " -ForegroundColor Cyan
Write-Host "  ============================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "  Taking baseline snapshot..." -ForegroundColor Gray

$baseline    = Get-Snapshot
$baselineIds = $baseline | ForEach-Object { $_.InstanceId }

Write-Host "  Baseline: $($baseline.Count) devices." -ForegroundColor Gray
Write-Host ""
Write-Host "  ** Do the wire trick and plug in the keyboard NOW. **" -ForegroundColor Yellow
Write-Host "  ** Press Ctrl+C to quit when done.                 **" -ForegroundColor Yellow
Write-Host ""

while ($true) {
    $current   = Get-Snapshot
    $currentIds = $current | ForEach-Object { $_.InstanceId }

    $appeared = $currentIds | Where-Object { $baselineIds -notcontains $_ }

    foreach ($id in $appeared) {
        $ts  = Get-Date -Format "HH:mm:ss.fff"
        $dev = $current | Where-Object { $_.InstanceId -eq $id } | Select-Object -First 1

        Write-Host "  [$ts]  !! NEW DEVICE !!" -ForegroundColor Green
        Write-Host "  InstanceId  : $id"                    -ForegroundColor White
        Write-Host "  Name        : $($dev.FriendlyName)"   -ForegroundColor White
        Write-Host "  Class       : $($dev.Class)"          -ForegroundColor White
        Write-Host "  Status      : $($dev.Status)"         -ForegroundColor White

        if ($id -match 'VID_([0-9A-Fa-f]{4})&PID_([0-9A-Fa-f]{4})') {
            Write-Host "  VID         : 0x$($Matches[1].ToUpper())" -ForegroundColor Cyan
            Write-Host "  PID         : 0x$($Matches[2].ToUpper())" -ForegroundColor Cyan
        } else {
            Write-Host "  VID/PID     : (not readable - device failed to enumerate)" -ForegroundColor DarkYellow
        }

        Write-Host ""
    }

    $baselineIds = $currentIds
    Start-Sleep -Milliseconds 300
}
