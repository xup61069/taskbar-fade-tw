# Measure resident CPU cost without changing the user's autostart registration.
# Usage: powershell -File tools/benchmark.ps1 -ExePath standalone/TaskbarFade.exe -Label v3
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [string]$ExePath,
    [string]$Label = "TaskbarFade",
    [ValidateRange(5, 300)]
    [int]$Seconds = 20,
    [ValidateRange(0, 30)]
    [int]$SettleSeconds = 3
)

$ErrorActionPreference = "Stop"
$resolved = (Resolve-Path -LiteralPath $ExePath).Path
$existing = Get-CimInstance Win32_Process -ErrorAction SilentlyContinue |
    Where-Object {
        $_.Name -like 'TaskbarFade*.exe' -or
        ($_.Name -eq 'windhawk.exe' -and $_.CommandLine -match '-tool-mod\s+"[^"]*taskbar-fade-fork"')
    }
if ($existing) {
    throw "Another TaskbarFade standalone instance or Windhawk tool mod is running. Stop it before benchmarking."
}

$process = $null
try {
    $process = Start-Process -FilePath $resolved -ArgumentList "--no-autostart" -PassThru
    Start-Sleep -Seconds $SettleSeconds
    $process.Refresh()
    if ($process.HasExited) {
        throw "The executable exited during warm-up (exit code $($process.ExitCode))."
    }

    # Use fresh Process objects for both samples; TotalProcessorTime on the original
    # Start-Process object is not reliably refreshed by PowerShell 5.1.
    $before = Get-Process -Id $process.Id
    $cpuBefore = $before.TotalProcessorTime.TotalSeconds
    $workingSet = $before.WorkingSet64
    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    Start-Sleep -Seconds $Seconds
    $process.Refresh()
    $sw.Stop()
    if ($process.HasExited) {
        throw "The executable exited during measurement (exit code $($process.ExitCode))."
    }
    $after = Get-Process -Id $process.Id
    $cpuDelta = $after.TotalProcessorTime.TotalSeconds - $cpuBefore
    $elapsed = $sw.Elapsed.TotalSeconds

    [pscustomobject]@{
        Label = $Label
        Seconds = [math]::Round($elapsed, 3)
        CpuSeconds = [math]::Round($cpuDelta, 6)
        CpuMsPerSecond = [math]::Round(1000.0 * $cpuDelta / $elapsed, 3)
        CpuPercentOneCore = [math]::Round(100.0 * $cpuDelta / $elapsed, 4)
        WorkingSetMiB = [math]::Round($workingSet / 1MB, 2)
        Executable = $resolved
    }
} finally {
    if ($process -and -not $process.HasExited) {
        & $resolved --quit | Out-Null
        if (-not $process.WaitForExit(5000)) {
            $process.Kill()
            $process.WaitForExit()
            Write-Warning "The instance did not exit within five seconds and was terminated."
        }
    }
    if ($process) {
        $process.Dispose()
    }
}
