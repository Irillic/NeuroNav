# M2-PC-8 stills and M2-PC-9 jitter runs on one camera, one distance per run (D-54, D-50).
# -Camera A: 40314045, Evetar 12 mm at F1.6. -Camera B: 40556966, 16 mm lens, fixed aperture about F1.9 (D-58).
# Per run: 4 stills x 2 settings (45 frames each, sheet moved a little between stills),
# then 2 jitter runs (450 frames each, one per setting, sheet clamped, nothing moves).
# Recordings: D:\m2_tests\pc8_pc9\<date>_cam<A|B>_<distance>mm_<time>\<still_...|jitter_...>\
# Each folder: capture's three files, report.txt, error.txt, conditions.txt.
param(
    [Parameter(Mandatory = $true)][ValidateSet('A', 'B')][string]$Camera,
    [Parameter(Mandatory = $true)][ValidateSet('600', '700', '800')][string]$DistanceMm,
    [switch]$StillsOnly,   # the 8 stills only, no jitter runs
    [switch]$FocusCheck    # one 45-frame recording at 20 ms / 0 dB, sheet clamped, for measuring edge sharpness
)
$ErrorActionPreference = 'Stop'
if ($DistanceMm -eq '700' -and -not $FocusCheck) { throw '700 mm is only for -FocusCheck; the stills use 600 and 800 mm (D-54)' }

$repo = 'C:\Users\ashish.baruah\WORK\Tracking'
$exe = "$repo\app\capture\build\capture.exe"
$cfg = "$repo\experiments\basler-pylon-live\configs"
$markersExe = "$repo\app\markers\build\markers.exe"
$opencvBin = 'C:\Users\ashish.baruah\tools\opencv\build\x64\vc16\bin'
$edgeScript = Join-Path $PSScriptRoot 'edge_width.py'
foreach ($needed in $exe, $markersExe, $opencvBin, $edgeScript) { if (-not (Test-Path $needed)) { throw "Missing: $needed" } }
$env:PATH = "$opencvBin;$env:PATH"   # for markers, this window only
$serial = @{ 'A' = '40314045'; 'B' = '40556966' }[$Camera]
$settings = [ordered]@{
    '20ms_0dB' = "$cfg\cam${Camera}_working.pfs"      # 20,148 us, 0 dB
    '5ms_12dB' = "$cfg\cam${Camera}_5ms_12dB.pfs"     # 5,000 us, 12 dB
}
foreach ($pfs in $settings.Values) { if (-not (Test-Path $pfs)) { throw "Settings file missing: $pfs" } }
$root = "D:\m2_tests\pc8_pc9\$(Get-Date -Format 'yyyy-MM-dd')_cam${Camera}_${DistanceMm}mm_$(Get-Date -Format 'HHmm')"   # a new folder for every run

function Get-RunConditions {
    $bat = Get-CimInstance Win32_Battery
    $os = Get-CimInstance Win32_OperatingSystem
    "time: $(Get-Date -Format o)"
    "battery status: $($bat.BatteryStatus) (2 = on mains), charge $($bat.EstimatedChargeRemaining) %"
    powercfg /getactivescheme
    "available memory: {0:N2} GiB" -f ($os.FreePhysicalMemory / 1MB)
    "Chrome processes: $(@(Get-Process chrome -ErrorAction SilentlyContinue).Count)"
    "drive D free: {0:N1} GiB" -f ((Get-PSDrive D).Free / 1GB)
}

function Invoke-Recording([string]$folder, [string]$pfs, [int]$frames) {
    New-Item -ItemType Directory $folder | Out-Null   # stops if the folder exists: nothing is overwritten
    $p = Start-Process $exe -ArgumentList "--serial $serial --settings `"$pfs`" --frames $frames --record `"$folder`" --lighting `"$light`"" `
        -NoNewWindow -Wait -PassThru -RedirectStandardOutput "$folder\report.txt" -RedirectStandardError "$folder\error.txt"
    @(Get-RunConditions) + @(
        "settings file: $pfs",
        "planned distance: $DistanceMm mm; measured, lens front to tag sheet: $measured mm",
        "camera: $Camera ($serial); lens: $lens, focused at $focus mm (user)",
        "camera mount: $mount",
        "tag sheet: scale bar $sheetBar mm (printed as 100), black square $sheetSquare mm (printed as 20)",
        "lighting: $light",
        "USB: $usb",
        "capture exit code: $($p.ExitCode)"
    ) | Out-File -Encoding utf8 "$folder\conditions.txt"
    if ($p.ExitCode -ne 0) {
        Get-Content "$folder\report.txt" -Tail 6
        Get-Content "$folder\error.txt"
        throw "capture stopped with exit code $($p.ExitCode) in $folder. Stop here and tell Claude."
    }
    Write-Host "  saved $frames frames in $folder" -ForegroundColor Green
}

# A live picture (capture --view, nothing saved) until Esc, at most 3 minutes (HAZ-006), as often as asked
function Show-Preview([string]$pfs, [string]$task) {
    do {
        Write-Host "A live picture opens. $task Then click the picture window and press Esc." -ForegroundColor Yellow
        $log = Join-Path $env:TEMP "preview_$serial.txt"
        $p = Start-Process $exe -ArgumentList "--serial $serial --settings `"$pfs`" --frames 8100 --view" `
            -NoNewWindow -Wait -PassThru -RedirectStandardOutput $log -RedirectStandardError "$log.err"
        if ($p.ExitCode -ne 0) {
            Get-Content $log -Tail 6; Get-Content "$log.err"
            throw "The live picture stopped with exit code $($p.ExitCode). Stop here and tell Claude."
        }
        $again = Read-Host 'Press Enter to record now and keep clear, or type v to open the live picture again'
    } while ($again -eq 'v')
}

# markers on a recording straight away; results next to it, as in Claude's analysis (markers_w53_subpix.*)
function Test-Recording([string]$folder, [switch]$Focus, [switch]$NoStop) {
    $p = Start-Process $markersExe -ArgumentList "--raw `"$folder\$serial.raw`" --ids 0,1,2,3 --refine subpix --picture `"$folder\markers_w53_subpix.png`" --csv `"$folder\markers_w53_subpix.csv`"" `
        -NoNewWindow -Wait -PassThru -RedirectStandardOutput "$folder\markers_w53_subpix.txt" -RedirectStandardError "$folder\markers_w53_subpix.err.txt"
    @(Get-RunConditions) + @("markers exit code: $($p.ExitCode)") | Out-File -Encoding utf8 "$folder\markers_w53_subpix_conditions.txt"
    $t = Get-Content "$folder\markers_w53_subpix.txt"
    $passed = ($t | Select-String 'frames with every expected tag').Line
    $sizes = ($t | Select-String 'ID \d: found' | ForEach-Object { if ($_.Line -match 'edge ([\d.]+) px') { $Matches[1] } else { 'missed' } }) -join ' / '
    Write-Host "  markers:$($passed -replace '^\s*frames with every expected tag found once and no wrong ID:', ' all four tags in') frames; tag sizes (IDs 0/1/2/3) $sizes px"
    if ($Focus -and $p.ExitCode -eq 0) { python -I $edgeScript "$folder\$serial.raw" "$folder\markers_w53_subpix.csv" }
    if ($p.ExitCode -eq 2) { Get-Content "$folder\markers_w53_subpix.err.txt"; throw "markers stopped with an error on $folder. Stop here and tell Claude." }
    if ($p.ExitCode -ne 0 -and -not $NoStop) {
        throw "Not every tag was found in every frame of $folder. Stop here and tell Claude; do not repeat the recording on your own."
    }
}

# Checks before anything is recorded
$cams = @(Get-PnpDevice -PresentOnly | Where-Object { $_.InstanceId -match "VID_2676&PID_[0-9A-F]+\\$serial$" })
if ($cams.Count -ne 1 -or $cams[0].Status -ne 'OK' -or $cams[0].FriendlyName -ne 'USB Composite Device') {
    throw "Camera $Camera ($serial) must show as 'USB Composite Device', OK: push the plug in at both ends"
}
$usb = "camera $Camera on {0}" -f (Get-PnpDeviceProperty -InstanceId $cams[0].InstanceId -KeyName DEVPKEY_Device_LocationInfo).Data
Write-Host $usb
# capture without arguments only lists the cameras; it does not open them
$listing = @(& $exe)
if ($LASTEXITCODE -ne 0) { $listing; throw "Listing the cameras failed (exit code $LASTEXITCODE)" }
$at = [array]::IndexOf(@($listing | ForEach-Object { $_.Trim() }), "serial $serial")
$access = if ($at -ge 0) { $listing[($at + 1)..($at + 5)] | Where-Object { $_ -match '^\s*access: ' } | Select-Object -First 1 } else { $null }
if (-not $access -or $access.Trim() -ne 'access: free') {
    $listing
    throw "Camera $Camera is not free ($access). Close pylon Viewer and any other program using the camera, then run this again."
}
Write-Host "Camera $Camera, distance $DistanceMm mm. Camera mounted with every joint tightened and the cable's weight off the camera; pylon Viewer and Chrome closed."
if ($Camera -eq 'A') {
    if ((Read-Host "Is camera A's lens aperture set to F1.6 (D-54)? Type yes or no") -ne 'yes') { throw 'Set the aperture to F1.6 and refocus at 700 mm first' }
    $lens = 'Evetar 12 mm, F1.6 (user confirmed)'
} else {
    $lens = 'Evetar 16 mm IR-cut, fixed F1.8 (Basler 2000035184; D-58)'
}
$mount = Read-Host 'Which camera mount is in use now? Type it in your own words'
if (-not $mount) { throw 'Say which mount is in use' }
$focus = Read-Host 'At what distance is the lens focused now, in mm? (D-54 asks for 700)'
if ($focus -notmatch '^\d+(\.\d+)?$') { throw 'Give the focus distance as a number of mm' }

$light = Read-Host 'What is the lighting now? Type it in your own words'
if (-not $light) { throw 'Lighting is required (D-30)' }
$measured = Read-Host "Measured distance from the front of the lens to the tag sheet, in mm (planned $DistanceMm)"
if ($measured -notmatch '^\d+(\.\d+)?$') { throw 'Give the measured distance as a number of mm' }
$sheetBar = Read-Host 'Tag sheet in use: measure its scale bar with the calipers now and type the reading in mm'
$sheetSquare = Read-Host 'Tag sheet in use: measure one black tag square with the calipers now and type the reading in mm'
if ($sheetBar -notmatch '^\d+(\.\d+)?$' -or $sheetSquare -notmatch '^\d+(\.\d+)?$') { throw 'Give both sheet measurements as numbers of mm' }

if ($FocusCheck) {
    $folder = "D:\m2_tests\pc8_pc9\$(Get-Date -Format 'yyyy-MM-dd')_cam${Camera}_focus\focus_${DistanceMm}mm_$(Get-Date -Format 'HHmmss')"
    Show-Preview $settings['20ms_0dB'] "Focus check at $DistanceMm mm: place the sheet square to camera $Camera (facing it, not turned) with the four tags near the middle of the picture, and clamp it."
    Invoke-Recording $folder $settings['20ms_0dB'] 45
    Test-Recording $folder -Focus
    return
}

# M2-PC-8: 4 stills per setting
foreach ($name in $settings.Keys) {
    for ($i = 1; $i -le 4; $i++) {
        Show-Preview $settings[$name] "Still $i of 4, setting ${name}. MOVE THE SHEET: re-pin it 2-3 cm away from its last spot and tilted by about 5-15 degrees (D-50); 4 pins, lying flat; all four tags inside the picture with a margin; do not touch the camera."
        Invoke-Recording "$root\still_${name}_$i" $settings[$name] 45
        Test-Recording "$root\still_${name}_$i"
    }
}

if ($StillsOnly) {
    Write-Host "Done: 8 stills in $root (no jitter runs: -StillsOnly)" -ForegroundColor Green
    return
}

# M2-PC-9: one 450-frame run per setting, sheet and camera not moving
Read-Host 'Jitter runs: leave the sheet pinned flat (4 pins) where it is, all four tags in view; do not touch the desk, the wall or the arm. Press Enter and step back (about 25 s)' | Out-Null
foreach ($name in $settings.Keys) {
    Invoke-Recording "$root\jitter_$name" $settings[$name] 450
}
Write-Host 'Checking the two jitter runs with markers (about a minute; you can move again)'
foreach ($name in $settings.Keys) {
    Test-Recording "$root\jitter_$name" -NoStop
}
Write-Host "Done: 8 stills and 2 jitter runs in $root" -ForegroundColor Green
