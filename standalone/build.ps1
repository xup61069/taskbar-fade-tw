# Build the single-file TaskbarFade.exe (statically linked, system DLLs only).
# Prefers Windhawk's bundled clang++, falls back to clang++/g++ from PATH.
# NOTE: keep this file ASCII-only so Windows PowerShell 5.1 parses it correctly.
$ErrorActionPreference = "Stop"

$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$src = Join-Path $here "TaskbarFade.cpp"
$out = Join-Path $here "TaskbarFade.exe"

$clangCandidates = @(
    "C:\Program Files\Windhawk\Compiler\bin\clang++.exe",
    "$env:LOCALAPPDATA\Programs\Windhawk\Compiler\bin\clang++.exe"
)
$clang = $null
foreach ($candidate in $clangCandidates) {
    if (Test-Path $candidate) { $clang = $candidate; break }
}
if (-not $clang) {
    $cmd = Get-Command clang++ -ErrorAction SilentlyContinue
    if ($cmd) { $clang = $cmd.Source }
}

$baseFlags = @(
    "-std=c++23",
    "-DUNICODE", "-D_UNICODE",
    "-DWINVER=0x0A00", "-D_WIN32_WINNT=0x0A00", "-D_WIN32_IE=0x0A00",
    "-DNTDDI_VERSION=0x0A000008", "-D__USE_MINGW_ANSI_STDIO=0",
    "-O2", "-mwindows", $src, "-o", $out
)

# Compile the icon resource if a resource compiler is available.
$resFile = $null
$rcFile = Join-Path $here "TaskbarFade.rc"
$windres = Get-Command windres -ErrorAction SilentlyContinue
if (-not $windres) { $windres = Get-Command llvm-windres -ErrorAction SilentlyContinue }
$rcExe = $null
if (-not $windres) {
    $rcExe = Get-ChildItem "C:\Program Files (x86)\Windows Kits\10\bin\*\x64\rc.exe" -ErrorAction SilentlyContinue |
        Sort-Object FullName -Descending | Select-Object -First 1
}
if ($windres) {
    $resFile = Join-Path $here "TaskbarFade.res.o"
    & $windres.Source -O coff $rcFile $resFile
    if ($LASTEXITCODE -ne 0) { throw "Resource compile failed (exit code $LASTEXITCODE)" }
    Write-Host "Resource: $resFile (windres)"
} elseif ($rcExe) {
    $resFile = Join-Path $here "TaskbarFade.res"
    & $rcExe.FullName /nologo /fo $resFile $rcFile
    if ($LASTEXITCODE -ne 0) { throw "Resource compile failed (exit code $LASTEXITCODE)" }
    Write-Host "Resource: $resFile (rc.exe)"
} else {
    Write-Warning "No resource compiler (windres/rc.exe) found; building without embedded icon."
}

if ($clang) {
    Write-Host "Using compiler: $clang"
    $linkArgs = @("-target", "x86_64-w64-mingw32") + $baseFlags + @("-static", "-stdlib=libc++")
    if ($resFile) { $linkArgs += $resFile }
    & $clang @linkArgs -luser32 -lgdi32 -lshell32
    if ($LASTEXITCODE -ne 0) { throw "Build failed (exit code $LASTEXITCODE)" }
} else {
    $gpp = Get-Command g++ -ErrorAction SilentlyContinue
    if (-not $gpp) {
        throw "clang++ / g++ not found. Install MinGW-w64 or Windhawk (bundled compiler) and retry."
    }
    Write-Host "Using compiler: $($gpp.Source)"
    $linkArgs = $baseFlags + @("-static")
    if ($resFile) { $linkArgs += $resFile }
    & $gpp @linkArgs -luser32 -lgdi32 -lshell32
    if ($LASTEXITCODE -ne 0) { throw "Build failed (exit code $LASTEXITCODE)" }
}

Write-Host "Done: $out"
Write-Host "Run TaskbarFade.exe from any folder; it registers autostart and lives in the tray."
