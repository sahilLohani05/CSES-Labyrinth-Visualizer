$ErrorActionPreference = "Stop"
$projectRoot = Split-Path -Parent $PSScriptRoot
Set-Location $projectRoot

$executable = Join-Path $projectRoot "build\bin\LabyrinthVisualizer.exe"
if (-not (Test-Path $executable)) {
    throw "The executable does not exist. Run .\scripts\build_windows.ps1 first."
}

& $executable
if ($LASTEXITCODE -ne 0) {
    throw "Visualizer exited with code $LASTEXITCODE."
}
