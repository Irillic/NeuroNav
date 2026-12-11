# M2-PC-4: both cameras saving to drive D at 45 fps (D-55), fan on (HAZ-006).
# Camera B starts 5 s after camera A (Known pitfalls: started together, A failed to open).
# Default 3870 frames each (86 s), so both cameras record together for about 81 s.
# Folder: D:\m2_tests\pc4\<date_time>_both_<frames>\ with capture's files per camera,
# report_<serial>.txt, error_<serial>.txt and conditions.txt.
param(
    [ValidateSet(3600, 3870)][int]$Frames = 3870
)
$ErrorActionPreference = 'Stop'

$repo = 'C:\Users\ashish.baruah\WORK\Tracking'
$exe  = "$repo\app\capture\build\capture.exe"
$cfg  = "$repo\experiments\basler-pylon-live\configs"
$cams = [ordered]@{ '40314045' = "$cfg\camA_working.pfs"; '40556966' = "$cfg\camB_working.pfs" }

# 1. Chrome (M2-PC-10 asks for no heavy programs)
$chromeBefore = @(Get-Process chrome -ErrorAction SilentlyContinue).Count
if ($chromeBefore -gt 0) {
    $answer = Read-Host "Chrome is running ($chromeBefore processes). Close it fully and press Enter to check again, or type run to record anyway"
    $chromeBefore = @(Get-Process chrome -ErrorAction SilentlyContinue).Count
    if ($chromeBefore -gt 0 -and $answer -ne 'run') { throw "Chrome is still running ($chromeBefore processes). Close it (Task Manager if needed) and start this again" }
}

# 2. Both cameras present and free (capture without arguments only lists them)
$listing = @(& $exe)
if ($LASTEXITCODE -ne 0) { $listing; throw "Listing the cameras failed (exit code $LASTEXITCODE)" }
foreach ($s in $cams.Keys) {
    $at = [array]::IndexOf(@($listing | ForEach-Object { $_.Trim() }), "serial $s")
    $access = if ($at -ge 0) { $listing[($at + 1)..($at + 5)] | Where-Object { $_ -match '^\s*access: ' } | Select-Object -First 1 } else { $null }
    if (-not $access -or $access.Trim() -ne 'access: free') { $listing; throw "Camera $s not found or not free ($access). Close pylon Viewer, check both plugs, start this again" }
}
$usb = foreach ($s in $cams.Keys) {
    $d = @(Get-PnpDevice -PresentOnly | Where-Object { $_.InstanceId -match "VID_2676&PID_[0-9A-F]+\\$s$" })
    if ($d.Count -ne 1) { throw "Camera ${s}: expected one USB device, found $($d.Count)" }
    "$s on " + (Get-PnpDeviceProperty -InstanceId $d[0].InstanceId -KeyName DEVPKEY_Device_LocationInfo).Data
}
$usb

# 3. Conditions from the user
$light = Read-Host 'Lighting now'
$mount = Read-Host 'Camera mount and camera spacing now'
if (-not $light -or -not $mount) { throw 'Lighting and mount are required' }
if ((Read-Host 'Is the fan on and blowing across both cameras? Type yes') -ne 'yes') { throw 'Turn the fan on first (HAZ-006), then start this again' }

# 4. The recordings: A, then B 5 s later
$folder = "D:\m2_tests\pc4\$(Get-Date -Format 'yyyy-MM-dd_HHmm')_both_$Frames"
New-Item -ItemType Directory $folder | Out-Null   # stops if the folder exists: nothing is overwritten
Write-Host "Recording $Frames frames per camera into $folder (about $([math]::Ceiling($Frames / 45) + 10) s). Keep clear of the cameras." -ForegroundColor Yellow
$runs = @(); $started = @()
foreach ($s in $cams.Keys) {
    $p = Start-Process $exe -ArgumentList "--serial $s --settings `"$($cams[$s])`" --frames $Frames --record `"$folder`" --lighting `"$light`"" `
        -NoNewWindow -PassThru -RedirectStandardOutput "$folder\report_$s.txt" -RedirectStandardError "$folder\error_$s.txt"
    $null = $p.Handle   # keeps the exit code readable after the process ends
    $runs += $p
    $started += "$s started $(Get-Date -Format o)"
    if ($runs.Count -eq 1) { Start-Sleep -Seconds 5 }
}
$runs | ForEach-Object { $_.WaitForExit() }

# 5. Conditions next to the reports
$bat = Get-CimInstance Win32_Battery
$os  = Get-CimInstance Win32_OperatingSystem
@(
    "time: $(Get-Date -Format o)",
    "battery status: $($bat.BatteryStatus) (2 = on mains), charge $($bat.EstimatedChargeRemaining) %",
    (powercfg /getactivescheme),
    ("available memory: {0:N2} GiB" -f ($os.FreePhysicalMemory / 1MB)),
    "Chrome processes: $chromeBefore before the run, $(@(Get-Process chrome -ErrorAction SilentlyContinue).Count) after",
    ("drive D free: {0:N1} GiB" -f ((Get-PSDrive D).Free / 1GB)),
    "frames per camera: $Frames",
    "lighting: $light",
    "camera mount: $mount",
    "fan: on (user)",
    "USB: $($usb -join '; ')"
) + $started + @(
    "exit codes: 40314045 $($runs[0].ExitCode), 40556966 $($runs[1].ExitCode)"
) | Out-File -Encoding utf8 "$folder\conditions.txt"

Get-Content "$folder\conditions.txt"
foreach ($s in $cams.Keys) {
    Write-Host "--- $s" -ForegroundColor Cyan
    Get-Content "$folder\report_$s.txt" -Tail 12
    Get-Content "$folder\error_$s.txt"
}
if ($runs[0].ExitCode -eq 0 -and $runs[1].ExitCode -eq 0) {
    Write-Host "Both exit codes 0. Tell Claude the run is done: $folder" -ForegroundColor Green
} else {
    Write-Host "A camera did not finish cleanly. Tell Claude: $folder" -ForegroundColor Red
}
