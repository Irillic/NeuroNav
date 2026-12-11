# Check of capture after the code-review fix (settings text read once and reused in the notes):
# one 45-frame recording from camera B with the new build, then the notes file's settings block is shown.
# Folder: D:\m2_tests\build_check\<date_time>_camB\ with capture's files, report.txt, error.txt, conditions.txt.
$ErrorActionPreference = 'Stop'
$repo = 'C:\Users\ashish.baruah\WORK\Tracking'
$exe = "$repo\app\capture\build\capture.exe"
$pfs = "$repo\experiments\basler-pylon-live\configs\camB_working.pfs"
$serial = '40556966'

$light = Read-Host 'What is the lighting now? Type it in your own words'
if (-not $light) { throw 'Lighting is required (D-30)' }
$folder = "D:\m2_tests\build_check\$(Get-Date -Format 'yyyy-MM-dd_HHmmss')_camB"
New-Item -ItemType Directory $folder | Out-Null   # stops if the folder exists: nothing is overwritten
$p = Start-Process $exe -ArgumentList "--serial $serial --settings `"$pfs`" --frames 45 --record `"$folder`" --lighting `"$light`"" `
    -NoNewWindow -Wait -PassThru -RedirectStandardOutput "$folder\report.txt" -RedirectStandardError "$folder\error.txt"

$bat = Get-CimInstance Win32_Battery
$os = Get-CimInstance Win32_OperatingSystem
@(
    "time: $(Get-Date -Format o)",
    "battery status: $($bat.BatteryStatus) (2 = on mains), charge $($bat.EstimatedChargeRemaining) %",
    (powercfg /getactivescheme),
    ("available memory: {0:N2} GiB" -f ($os.FreePhysicalMemory / 1MB)),
    "Chrome processes: $(@(Get-Process chrome -ErrorAction SilentlyContinue).Count)",
    "lighting: $light",
    "capture exit code: $($p.ExitCode)"
) | Out-File -Encoding utf8 "$folder\conditions.txt"

Get-Content "$folder\report.txt" | Select-Object -First 1
Get-Content "$folder\report.txt" -Tail 3
Get-Content "$folder\error.txt"
if ($p.ExitCode -eq 0) {
    Write-Host "Done, exit code 0. Tell Claude: $folder" -ForegroundColor Green
} else {
    Write-Host "capture ended with exit code $($p.ExitCode). Tell Claude: $folder" -ForegroundColor Red
}
